// Jenkins Shared Library - DevSecOps 파이프라인
// 사용법:
//   @Library('devsecops') _
//   devsecopsPipeline(
//       projectName:     'arbiter',
//       toolchainDir:    '/opt/ttl-uclibc-aau',
//       toolchainPrefix: 'arm-buildroot-linux-uclibcgnueabi-',
//       sysrootPath:     '/opt/ttl-uclibc-aau/arm-buildroot-linux-uclibcgnueabi/sysroot',
//       buildCmd:        'make TOOLCHAIN_PATH=${TOOLCHAIN_DIR} -j$(nproc)',
//       binaryPath:      'bin/arbiter',
//       dtrackProject:   'arbiter',
//       dtrackVersion:   '1.0'
//   )
//
// Git URL / Credentials / Branch 는 Jenkins Job의
// "Pipeline script from SCM" 설정에서 관리 (checkout scm 사용)

def call(Map config) {
    // 기본값 병합
    def cfg = [
        reportDir: 'security-reports',
        toolchainDir: '/opt/ttl-uclibc-aau',
        toolchainPrefix: 'arm-buildroot-linux-uclibcgnueabi-',
        sysrootPath: '',  // 비어있으면 자동: ${toolchainDir}/${prefix에서 끝 - 제거}/sysroot
        buildCmd: 'make TOOLCHAIN_PATH=${TOOLCHAIN_DIR} -j$(nproc)',
        binaryPath: 'bin/arbiter',
        dtrackVersion: '1.0',
        kisaRulePath: 'ci/devsecops-shared/semgrep-rules/kisa-49-draft-semgrep.yaml'
    ] + config

    // 필수 파라미터 검증
    if (!cfg.projectName) {
        error "devsecopsPipeline: 필수 파라미터 누락 - projectName"
    }

    // sysrootPath 자동 추정
    if (!cfg.sysrootPath) {
        def prefixDir = cfg.toolchainPrefix.replaceAll('-$', '')
        cfg.sysrootPath = "${cfg.toolchainDir}/${prefixDir}/sysroot"
    }

    pipeline {
        agent any

        environment {
            REPORT_DIR       = "${cfg.reportDir}"
            TOOLCHAIN_DIR    = "${cfg.toolchainDir}"
            TOOLCHAIN_PREFIX = "${cfg.toolchainPrefix}"
            SYSROOT_PATH     = "${cfg.sysrootPath}"
            BUILD_CMD        = "${cfg.buildCmd}"
            BINARY_PATH      = "${cfg.binaryPath}"
            KISA_RULE_PATH   = "${cfg.kisaRulePath}"
            DTRACK_PROJECT   = "${cfg.dtrackProject ?: cfg.projectName}"
            DTRACK_VERSION   = "${cfg.dtrackVersion}"
        }

        stages {
            stage('Checkout') {
                steps {
                    // Jenkins Job 설정(Pipeline script from SCM)의 Git 정보 재사용
                    // 이미 Jenkinsfile 실행 시점에 기본 체크아웃 완료됨.
                    // Submodule 업데이트만 추가로 수행
                    sh '''
                        git submodule update --init --recursive || true
                        ls -la ci/devsecops-shared/ || echo "Submodule 체크아웃 실패"
                    '''
                }
            }

            stage('Prepare') {
                steps {
                    sh """
                        mkdir -p ${REPORT_DIR}

                        # .semgrepignore 생성 (--exclude 옵션보다 확실히 디렉토리 재귀 제외됨)
                        cat > .semgrepignore <<'IGNORE_EOF'
# 빌드 산출물
bin/
depend/
*.o
*.d

# CI/CD 관련 (submodule 포함)
ci/

# 리포트
${REPORT_DIR}/

# 패키지
node_modules/
.git/
IGNORE_EOF
                        echo "=== .semgrepignore 생성 완료 ==="
                        cat .semgrepignore
                    """
                }
            }

            stage('SAST - Semgrep') {
                steps {
                    sh """
                        docker run --rm \\
                            -v \${WORKSPACE}:/src \\
                            -w /src \\
                            semgrep/semgrep:latest \\
                            semgrep scan \\
                                --config=auto \\
                                --config=p/security-audit \\
                                --config=p/owasp-top-ten \\
                                --config=p/cwe-top-25 \\
                                --config=p/secrets \\
                                --config=/src/${KISA_RULE_PATH} \\
                                --timeout=120 \\
                                --timeout-threshold=1 \\
                                --max-target-bytes 0 \\
                                --exclude='*.o' \\
                                --exclude='*.d' \\
                                --exclude='bin/*' \\
                                --exclude='depend/*' \\
                                --json \\
                                -o ${REPORT_DIR}/semgrep-report.json \\
                                . || true

                    """
                    sh """
                        docker run --rm \\
                            -v \${WORKSPACE}:/src \\
                            -w /src \\
                            semgrep/semgrep:latest \\
                            semgrep scan \\
                                --config=auto \\
                                --config=p/security-audit \\
                                --config=p/owasp-top-ten \\
                                --config=p/cwe-top-25 \\
                                --config=p/secrets \\
                                --config=/src/${KISA_RULE_PATH} \\
                                --timeout=120 \\
                                --timeout-threshold=1 \\
                                --max-target-bytes 0 \\
                                --exclude='*.o' \\
                                --exclude='*.d' \\
                                --exclude='bin/*' \\
                                --exclude='depend/*' \\
                                --sarif \\
                                -o ${REPORT_DIR}/semgrep.sarif \\
                                . || true

                        python3 << 'PYEOF'
import json
import os

sarif_path = "${REPORT_DIR}/semgrep.sarif"

if not os.path.exists(sarif_path):
    print(f"Semgrep SARIF not found, skip filtering: {sarif_path}")
    raise SystemExit(0)

with open(sarif_path, "r", encoding="utf-8") as f:
    sarif = json.load(f)

removed = 0
for run in sarif.get("runs", []):
    results = run.get("results", [])
    filtered = [r for r in results if not r.get("suppressions")]
    removed += len(results) - len(filtered)
    run["results"] = filtered

with open(sarif_path, "w", encoding="utf-8") as f:
    json.dump(sarif, f, ensure_ascii=False, separators=(",", ":"))

print(f"Filtered suppressed Semgrep SARIF results: {removed}")
PYEOF
                    """
                }
            }

            stage('Build - Cross Compile') {
                steps {
                    sh '''
                        echo "=== 크로스컴파일 빌드 시작 ==="
                        export PATH=${TOOLCHAIN_DIR}/bin:$PATH
                        export TOOLCHAIN_PATH=${TOOLCHAIN_DIR}

                        GCC=${TOOLCHAIN_DIR}/bin/${TOOLCHAIN_PREFIX}gcc
                        if [ -x "$GCC" ]; then
                            echo "Compiler: $GCC"
                            $GCC --version
                        else
                            echo "⚠️ 컴파일러를 찾을 수 없음: $GCC"
                        fi

                        echo "Build command: ${BUILD_CMD}"
                        eval "${BUILD_CMD}" || true

                        ls -la bin/ || true
                        echo "=== 빌드 완료 ==="
                    '''
                }
            }

            stage('SBOM - ARM Binary') {
                steps {
                    sh '''
                        echo "=== ARM 바이너리 SBOM 생성 시작 ==="

                        BINARY=${BINARY_PATH}
                        SYSROOT=${SYSROOT_PATH}
                        READELF=${TOOLCHAIN_DIR}/bin/${TOOLCHAIN_PREFIX}readelf
                        SBOM_OUT=${REPORT_DIR}/sbom-spdx.json

                        if [ ! -x "$READELF" ]; then
                            echo "⚠️ readelf를 찾을 수 없음: $READELF"
                            echo "⚠️ 시스템 readelf 로 대체 시도"
                            READELF=$(which readelf)
                        fi

                        if [ ! -f "$BINARY" ]; then
                            echo "바이너리 없음: $BINARY - 빈 SBOM 생성"
                            echo '{"spdxVersion":"SPDX-2.3","dataLicense":"CC0-1.0","SPDXID":"SPDXRef-DOCUMENT","name":"empty","documentNamespace":"https://jenkins.local/sbom/empty","creationInfo":{"created":"'"$(date -u +%Y-%m-%dT%H:%M:%SZ)"'","creators":["Tool: jenkins-readelf-sbom"]},"packages":[]}' > $SBOM_OUT
                            exit 0
                        fi

                        NEEDED_LIBS=$($READELF -d $BINARY | grep NEEDED | awk -F'[][]' '{print $2}')
                        echo "링크된 라이브러리:"
                        echo "$NEEDED_LIBS"

                        TIMESTAMP=$(date -u +%Y-%m-%dT%H:%M:%SZ)

                        cat > $SBOM_OUT << EOF
{
  "spdxVersion": "SPDX-2.3",
  "dataLicense": "CC0-1.0",
  "SPDXID": "SPDXRef-DOCUMENT",
  "name": "${DTRACK_PROJECT}",
  "documentNamespace": "https://jenkins.local/sbom/${DTRACK_PROJECT}-$(date +%s)",
  "creationInfo": {
    "created": "$TIMESTAMP",
    "creators": ["Tool: jenkins-readelf-sbom"],
    "licenseListVersion": "3.28"
  },
  "packages": [
EOF

                        FIRST=1
                        for lib in $NEEDED_LIBS; do
                            LIB_PATH=$(find $SYSROOT -name "$lib" 2>/dev/null | head -1)
                            LIB_NAME=$(echo "$lib" | sed 's/\\.so.*$//' | sed 's/^lib//')

                            VERSION="unknown"
                            if [ -n "$LIB_PATH" ]; then
                                REAL_PATH=$(readlink -f "$LIB_PATH" 2>/dev/null || echo "$LIB_PATH")
                                FNAME_VER=$(basename "$REAL_PATH" | grep -oE "[0-9]+\\.[0-9]+\\.[0-9]+" | head -1)

                                STR_VER=""
                                case "$LIB_NAME" in
                                    curl)
                                        STR_VER=$(strings "$LIB_PATH" 2>/dev/null | grep -oE "libcurl/[0-9]+\\.[0-9]+\\.[0-9]+" | head -1 | cut -d'/' -f2)
                                        ;;
                                    sqlite3)
                                        STR_VER=$(strings "$LIB_PATH" 2>/dev/null | grep -oE "^3\\.[0-9]+\\.[0-9]+" | head -1)
                                        ;;
                                    jansson)
                                        STR_VER=$(strings "$LIB_PATH" 2>/dev/null | grep -oE "jansson [0-9]+\\.[0-9]+" | head -1 | awk '{print $2}')
                                        ;;
                                    c)
                                        STR_VER=$(strings "$LIB_PATH" 2>/dev/null | grep -oE "uClibc [0-9]+\\.[0-9]+\\.[0-9]+" | head -1 | awk '{print $2}')
                                        LIB_NAME="uclibc-ng"
                                        ;;
                                esac

                                if [ -n "$STR_VER" ]; then
                                    VERSION="$STR_VER"
                                elif [ -n "$FNAME_VER" ]; then
                                    VERSION="$FNAME_VER"
                                fi
                            fi

                            CPE=""
                            case "$LIB_NAME" in
                                curl)       CPE="cpe:2.3:a:haxx:curl:$VERSION:*:*:*:*:*:*:*" ;;
                                sqlite3)    CPE="cpe:2.3:a:sqlite:sqlite:$VERSION:*:*:*:*:*:*:*"; LIB_NAME="sqlite" ;;
                                jansson)    CPE="cpe:2.3:a:digip:jansson:$VERSION:*:*:*:*:*:*:*" ;;
                                uclibc-ng|uclibc) CPE="cpe:2.3:a:uclibc-ng:uclibc-ng:$VERSION:*:*:*:*:*:*:*" ;;
                                openssl)    CPE="cpe:2.3:a:openssl:openssl:$VERSION:*:*:*:*:*:*:*" ;;
                                z)          CPE="cpe:2.3:a:zlib:zlib:$VERSION:*:*:*:*:*:*:*"; LIB_NAME="zlib" ;;
                                ssh2)       CPE="cpe:2.3:a:libssh2:libssh2:$VERSION:*:*:*:*:*:*:*" ;;
                            esac

                            PURL="pkg:generic/$LIB_NAME@$VERSION"
                            SPDX_ID="SPDXRef-Package-$(echo "$LIB_NAME" | tr -d '.-')"

                            [ $FIRST -eq 0 ] && echo "," >> $SBOM_OUT
                            FIRST=0

                            cat >> $SBOM_OUT << EOF
    {
      "SPDXID": "$SPDX_ID",
      "name": "$LIB_NAME",
      "versionInfo": "$VERSION",
      "downloadLocation": "NOASSERTION",
      "filesAnalyzed": false,
      "externalRefs": [
        { "referenceCategory": "PACKAGE-MANAGER", "referenceType": "purl", "referenceLocator": "$PURL" }
EOF
                            if [ -n "$CPE" ]; then
                                cat >> $SBOM_OUT << EOF
        , { "referenceCategory": "SECURITY", "referenceType": "cpe23Type", "referenceLocator": "$CPE" }
EOF
                            fi
                            cat >> $SBOM_OUT << EOF
      ]
    }
EOF
                            echo "  [$LIB_NAME] version=$VERSION cpe=$CPE"
                        done

                        cat >> $SBOM_OUT << 'EOF'

  ]
}
EOF
                        echo "=== SPDX 생성 완료 ==="

                        echo "=== CycloneDX 생성 시작 ==="
                        python3 << PYEOF
import json, uuid
from datetime import datetime, timezone

with open("${REPORT_DIR}/sbom-spdx.json") as f:
    spdx = json.load(f)

cdx = {
    "bomFormat": "CycloneDX",
    "specVersion": "1.5",
    "serialNumber": f"urn:uuid:{uuid.uuid4()}",
    "version": 1,
    "metadata": {
        "timestamp": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "tools": [{"vendor": "Jenkins", "name": "readelf-sbom", "version": "1.0"}],
        "component": {
            "type": "application",
            "name": spdx.get("name", "${DTRACK_PROJECT}"),
            "version": "${DTRACK_VERSION}"
        }
    },
    "components": []
}

for pkg in spdx.get("packages", []):
    purl = None
    cpe = None
    for ref in pkg.get("externalRefs", []):
        if ref.get("referenceType") == "purl":
            purl = ref.get("referenceLocator")
        elif ref.get("referenceType") == "cpe23Type":
            cpe = ref.get("referenceLocator")
    comp = {
        "type": "library",
        "name": pkg.get("name"),
        "version": pkg.get("versionInfo", "unknown"),
        "bom-ref": pkg.get("SPDXID")
    }
    if purl: comp["purl"] = purl
    if cpe: comp["cpe"] = cpe
    cdx["components"].append(comp)

with open("${REPORT_DIR}/sbom-cyclonedx.json", "w") as f:
    json.dump(cdx, f, indent=2)
print(f"CycloneDX 생성 완료: {len(cdx['components'])}개 컴포넌트")
PYEOF
                        echo "=== CycloneDX 완료 ==="
                    '''
                }
            }

            stage('SCA - Grype') {
                steps {
                    sh """
                        docker run --rm \\
                            -v \${WORKSPACE}:/src \\
                            anchore/grype:latest \\
                            sbom:/src/${REPORT_DIR}/sbom-spdx.json \\
                            --add-cpes-if-none \\
                            -o json > ${REPORT_DIR}/sca-report.json || true
                    """
                    sh """
                        docker run --rm \\
                            -v \${WORKSPACE}:/src \\
                            anchore/grype:latest \\
                            sbom:/src/${REPORT_DIR}/sbom-spdx.json \\
                            --add-cpes-if-none \\
                            -o sarif > ${REPORT_DIR}/grype.sarif || true
                    """
                }
            }

            stage('Upload to Dependency-Track') {
                steps {
                    dependencyTrackPublisher(
                        artifact: "${REPORT_DIR}/sbom-cyclonedx.json",
                        projectName: "${DTRACK_PROJECT}",
                        projectVersion: "${DTRACK_VERSION}",
                        synchronous: true
                    )
                }
            }

            stage('Generate HTML Report') {
                steps {
                    script {
                        generateHtmlReport(REPORT_DIR)
                    }
                }
            }
        }

        post {
            always {
                script {
                    filterSuppressedSemgrepSarif(env.REPORT_DIR)
                }
                archiveArtifacts artifacts: "${REPORT_DIR}/**", allowEmptyArchive: true
                recordIssues(
                    enabledForFailure: true,
                    aggregatingResults: true,
                    sourceCodeEncoding: 'UTF-8',
                    tools: [
                        sarif(id: 'semgrep', name: 'SAST (Semgrep)', pattern: "${REPORT_DIR}/semgrep.sarif")
                    ]
                )
                publishHTML(target: [
                    allowMissing: true,
                    alwaysLinkToLastBuild: true,
                    keepAll: true,
                    reportDir: "${REPORT_DIR}",
                    reportFiles: 'index.html',
                    reportName: 'Security Scan Report'
                ])
            }
            success { echo '보안 스캔 통과' }
            failure { echo '보안 스캔 실패' }
        }
    }
}

def filterSuppressedSemgrepSarif(String reportDir) {
    def sarifPath = "${reportDir}/semgrep.sarif"

    if (!fileExists(sarifPath)) {
        echo "Semgrep SARIF not found, skip filtering: ${sarifPath}"
        return
    }

    def sarif = readJSON file: sarifPath
    int removed = 0

    sarif.runs?.each { run ->
        def results = run.results ?: []
        def filtered = results.findAll { r -> !r.suppressions }
        removed += results.size() - filtered.size()
        run.results = filtered
    }

    writeJSON file: sarifPath, json: sarif, pretty: 0
    echo "Filtered suppressed Semgrep SARIF results before archive: ${removed}"
}

// HTML 리포트 생성 헬퍼
def generateHtmlReport(String reportDir) {
    def semgrepJson = readJSON file: "${reportDir}/semgrep-report.json"
    def sbomJson    = readJSON file: "${reportDir}/sbom-spdx.json"
    def scaJson     = readJSON file: "${reportDir}/sca-report.json"

    def sastTotal   = semgrepJson.results?.size() ?: 0
    def sastError   = semgrepJson.results?.findAll { it.extra?.severity == 'ERROR' }?.size() ?: 0
    def sastWarning = semgrepJson.results?.findAll { it.extra?.severity == 'WARNING' }?.size() ?: 0
    def sastInfo    = semgrepJson.results?.findAll { it.extra?.severity == 'INFO' }?.size() ?: 0
    def kisaCount   = semgrepJson.results?.findAll { it.check_id?.contains('kisa') }?.size() ?: 0

    def sbomPackages = sbomJson.packages?.size() ?: 0

    def scaTotal    = scaJson.matches?.size() ?: 0
    def scaCritical = scaJson.matches?.findAll { it.vulnerability?.severity == 'Critical' }?.size() ?: 0
    def scaHigh     = scaJson.matches?.findAll { it.vulnerability?.severity == 'High' }?.size() ?: 0
    def scaMedium   = scaJson.matches?.findAll { it.vulnerability?.severity == 'Medium' }?.size() ?: 0
    def scaLow      = scaJson.matches?.findAll { it.vulnerability?.severity == 'Low' }?.size() ?: 0

    def sastRows = ''
    semgrepJson.results?.take(200)?.each { r ->
        def sev = r.extra?.severity ?: '-'
        def sevClass = sev == 'ERROR' ? 'sev-error' : (sev == 'WARNING' ? 'sev-warning' : 'sev-info')
        def isKisa = r.check_id?.contains('kisa') ? '<span class="badge sev-kisa">KISA</span> ' : ''
        sastRows += """
            <tr>
                <td><span class="badge ${sevClass}">${sev}</span></td>
                <td>${isKisa}${r.check_id ?: '-'}</td>
                <td>${r.path ?: '-'}</td>
                <td>${r.start?.line ?: '-'}</td>
                <td>${(r.extra?.message ?: '-').replace('<', '&lt;').replace('>', '&gt;').take(200)}</td>
            </tr>
        """
    }
    if (sastRows == '') {
        sastRows = '<tr><td colspan="5" style="text-align:center;color:#888;">발견된 취약점 없음</td></tr>'
    }

    def scaRows = ''
    scaJson.matches?.take(100)?.each { m ->
        def sev = m.vulnerability?.severity ?: '-'
        def sevClass = sev == 'Critical' ? 'sev-critical' : (sev == 'High' ? 'sev-error' : (sev == 'Medium' ? 'sev-warning' : 'sev-info'))
        def fixVer = '-'
        def versions = m.vulnerability?.fix?.versions
        if (versions) {
            def parts = []
            versions.each { v -> parts.add(v.toString()) }
            fixVer = parts ? parts.join(', ') : '-'
        }
        scaRows += """
            <tr>
                <td><span class="badge ${sevClass}">${sev}</span></td>
                <td>${m.vulnerability?.id ?: '-'}</td>
                <td>${m.artifact?.name ?: '-'}</td>
                <td>${m.artifact?.version ?: '-'}</td>
                <td>${fixVer}</td>
            </tr>
        """
    }
    if (scaRows == '') {
        scaRows = '<tr><td colspan="5" style="text-align:center;color:#888;">발견된 취약점 없음</td></tr>'
    }

    def sbomRows = ''
    sbomJson.packages?.take(200)?.each { p ->
        def purl = p.externalRefs?.find { it.referenceType == 'purl' }?.referenceLocator ?: '-'
        sbomRows += """
            <tr>
                <td>${p.name ?: '-'}</td>
                <td>${p.versionInfo ?: '-'}</td>
                <td style="font-family:monospace;font-size:12px;">${purl}</td>
            </tr>
        """
    }
    if (sbomRows == '') {
        sbomRows = '<tr><td colspan="3" style="text-align:center;color:#888;">패키지 없음</td></tr>'
    }

    def html = """<!DOCTYPE html>
<html lang="ko">
<head>
<meta charset="UTF-8"><title>DevSecOps 보안 스캔 리포트</title>
<style>
body{font-family:-apple-system,"Segoe UI",sans-serif;margin:20px;background:#f5f5f5;color:#333}
h1{color:#2c3e50;border-bottom:3px solid #3498db;padding-bottom:10px}
h2{color:#2c3e50;margin-top:30px;padding:10px;background:#fff;border-left:5px solid #3498db}
.summary{display:flex;gap:15px;flex-wrap:wrap;margin:20px 0}
.card{background:#fff;padding:20px;border-radius:8px;box-shadow:0 2px 4px rgba(0,0,0,.1);flex:1;min-width:200px}
.card-title{font-size:14px;color:#888;text-transform:uppercase}
.card-value{font-size:32px;font-weight:bold;margin-top:5px}
.card-sub{font-size:12px;color:#666;margin-top:5px}
.card.pass .card-value{color:#27ae60}.card.fail .card-value{color:#e74c3c}.card.info .card-value{color:#3498db}
table{width:100%;border-collapse:collapse;background:#fff;box-shadow:0 2px 4px rgba(0,0,0,.1);border-radius:8px;overflow:hidden}
th,td{padding:10px 12px;text-align:left;border-bottom:1px solid #eee;font-size:13px}
th{background:#34495e;color:#fff}tr:hover{background:#f9f9f9}
.badge{padding:3px 10px;border-radius:12px;color:#fff;font-size:11px;font-weight:bold}
.sev-critical{background:#c0392b}.sev-error{background:#e74c3c}.sev-warning{background:#f39c12}
.sev-info{background:#3498db}.sev-kisa{background:#8e44ad}
.meta{color:#888;font-size:13px;margin-bottom:20px}
</style>
</head>
<body>
<h1>🛡 DevSecOps 보안 스캔 리포트</h1>
<div class="meta">프로젝트: ${env.JOB_NAME} | 빌드: #${env.BUILD_NUMBER} | 스캔 일시: ${new Date().format('yyyy-MM-dd HH:mm:ss')}</div>
<h2>📊 종합 요약</h2>
<div class="summary">
<div class="card ${sastError > 0 ? 'fail' : 'pass'}">
<div class="card-title">SAST (정적분석)</div><div class="card-value">${sastTotal}</div>
<div class="card-sub">ERROR: ${sastError} / WARNING: ${sastWarning} / INFO: ${sastInfo}<br/>KISA 룰 위반: ${kisaCount}건</div>
</div>
<div class="card info"><div class="card-title">SBOM 패키지</div><div class="card-value">${sbomPackages}</div><div class="card-sub">SPDX 형식</div></div>
<div class="card ${(scaCritical + scaHigh) > 0 ? 'fail' : 'pass'}">
<div class="card-title">SCA (취약점)</div><div class="card-value">${scaTotal}</div>
<div class="card-sub">Critical: ${scaCritical} / High: ${scaHigh} / Medium: ${scaMedium} / Low: ${scaLow}</div>
</div>
</div>
<h2>🔍 SAST 정적분석 결과 (Semgrep)</h2>
<table><thead><tr><th style="width:90px;">Severity</th><th>Rule ID</th><th>File</th><th style="width:60px;">Line</th><th>Message</th></tr></thead><tbody>${sastRows}</tbody></table>
<h2>🐞 SCA 취약점 분석 결과 (Grype)</h2>
<table><thead><tr><th style="width:90px;">Severity</th><th>CVE ID</th><th>Package</th><th>Version</th><th>Fixed In</th></tr></thead><tbody>${scaRows}</tbody></table>
<h2>📦 SBOM 패키지 목록</h2>
<table><thead><tr><th>Package Name</th><th style="width:120px;">Version</th><th>PURL</th></tr></thead><tbody>${sbomRows}</tbody></table>
</body></html>"""
    writeFile file: "${reportDir}/index.html", text: html
    echo "HTML 리포트 생성 완료: ${reportDir}/index.html"
}
