#!/bin/bash
# DevSecOps 환경 자동 설정 스크립트
# 사용법: 프로젝트 루트에서 curl -s http://<yona>/.../setup.sh | bash
# 또는: bash setup.sh

set -e

SHARED_REPO="${SHARED_REPO:-http://192.168.0.79/26_SK_SECURE_TEST/26_DEVSECOPS_SHARED}"

echo "========================================"
echo "  DevSecOps 환경 설정 시작"
echo "========================================"
echo ""

# 1. Git 저장소 여부 확인
if [ ! -d .git ]; then
    echo "❌ Git 저장소가 아닙니다. 프로젝트 루트에서 실행하세요."
    exit 1
fi

# 2. 필요한 정보 수집
echo "[1/5] 프로젝트 정보 입력"
echo ""
read -p "프로젝트명 (예: arbiter): " PROJECT_NAME

# 2-1. 툴체인 경로
echo ""
echo "── 툴체인 설정 ──"
if [ -d /opt ]; then
    echo "사용 가능한 /opt 하위 툴체인 후보:"
    ls -d /opt/*/ 2>/dev/null | grep -iE "(sdk|toolchain|uclibc|buildroot|sourcery|linaro|ezsdk|tm[0-9]sdk|cross)" | head -15 | sed 's/^/  /'
    echo ""
fi
read -p "툴체인 루트 경로 [/opt/ttl-uclibc-aau]: " TOOLCHAIN_DIR
TOOLCHAIN_DIR=${TOOLCHAIN_DIR:-/opt/ttl-uclibc-aau}

# 2-2. 툴체인 prefix 자동 탐지
TOOLCHAIN_PREFIX=""
if [ -d "${TOOLCHAIN_DIR}/bin" ]; then
    GCC_PATH=$(find "${TOOLCHAIN_DIR}/bin" -maxdepth 1 -name "*-gcc" -type f 2>/dev/null | head -1)
    [ -z "$GCC_PATH" ] && GCC_PATH=$(find "${TOOLCHAIN_DIR}/bin" -maxdepth 1 -name "*-gcc" -type l 2>/dev/null | head -1)
    if [ -n "$GCC_PATH" ]; then
        TOOLCHAIN_PREFIX=$(basename "$GCC_PATH" | sed 's/gcc$//')
        echo "  ✅ 자동 감지된 prefix: $TOOLCHAIN_PREFIX"
    fi
fi
read -p "툴체인 prefix [${TOOLCHAIN_PREFIX:-arm-buildroot-linux-uclibcgnueabi-}]: " CUSTOM_PREFIX
TOOLCHAIN_PREFIX=${CUSTOM_PREFIX:-${TOOLCHAIN_PREFIX:-arm-buildroot-linux-uclibcgnueabi-}}

# 2-3. sysroot 자동 탐지
SYSROOT_GUESS="${TOOLCHAIN_DIR}/${TOOLCHAIN_PREFIX%-}/sysroot"
if [ ! -d "$SYSROOT_GUESS" ]; then
    # 대체 경로 탐색
    ALT_SYSROOT=$(find "${TOOLCHAIN_DIR}" -maxdepth 3 -type d -name "sysroot" 2>/dev/null | head -1)
    [ -n "$ALT_SYSROOT" ] && SYSROOT_GUESS=$ALT_SYSROOT
fi
read -p "sysroot 경로 [${SYSROOT_GUESS}]: " SYSROOT_PATH
SYSROOT_PATH=${SYSROOT_PATH:-$SYSROOT_GUESS}

# 2-4. 빌드 명령어
echo ""
echo "── 빌드 설정 ──"
read -p "빌드 명령어 [make TOOLCHAIN_PATH=\${TOOLCHAIN_DIR} -j\$(nproc)]: " BUILD_CMD
BUILD_CMD=${BUILD_CMD:-make TOOLCHAIN_PATH=\${TOOLCHAIN_DIR} -j\$(nproc)}

# 2-5. 바이너리 경로
read -p "빌드 산출물 경로 [bin/${PROJECT_NAME}]: " BINARY_PATH
BINARY_PATH=${BINARY_PATH:-bin/${PROJECT_NAME}}

# 2-6. Dependency-Track 버전
echo ""
echo "── Dependency-Track 설정 ──"
read -p "Dependency-Track 프로젝트 버전 [1.0]: " DTRACK_VERSION
DTRACK_VERSION=${DTRACK_VERSION:-1.0}
echo ""

# 3. Submodule 추가
echo "[2/5] Submodule 추가: ci/devsecops-shared"
mkdir -p ci
if [ -d ci/devsecops-shared ]; then
    echo "  ⚠️  이미 존재함. 건너뜀"
else
    git submodule add "${SHARED_REPO}" ci/devsecops-shared
fi
echo ""

# 4. ci/Jenkinsfile 생성
echo "[3/5] ci/Jenkinsfile 생성"
cat > ci/Jenkinsfile <<EOF
// DevSecOps 파이프라인 래퍼
// 파이프라인 로직: devsecops-shared/vars/devsecopsPipeline.groovy
// Git URL / Credentials / Branch 는 Jenkins Job 설정에서 관리

@Library('devsecops') _

devsecopsPipeline(
    projectName:     '${PROJECT_NAME}',
    toolchainDir:    '${TOOLCHAIN_DIR}',
    toolchainPrefix: '${TOOLCHAIN_PREFIX}',
    sysrootPath:     '${SYSROOT_PATH}',
    buildCmd:        '${BUILD_CMD}',
    binaryPath:      '${BINARY_PATH}',
    dtrackProject:   '${PROJECT_NAME}',
    dtrackVersion:   '${DTRACK_VERSION}'
)
EOF
echo "  ✅ ci/Jenkinsfile 생성됨"
echo ""

# 5. .vscode/tasks.json 배치 (Semgrep CLI 를 VS Code Task 로 실행)
echo "[4/5] VS Code Task 설정 (.vscode/tasks.json)"
mkdir -p .vscode
TASKS_TEMPLATE="ci/devsecops-shared/templates/tasks.json"
if [ ! -f "$TASKS_TEMPLATE" ]; then
    echo "  ❌ 템플릿이 없음: $TASKS_TEMPLATE"
    echo "     submodule 이 비정상일 수 있음. 'git submodule update --init --recursive' 후 재실행."
    exit 1
fi
if [ -f .vscode/tasks.json ]; then
    echo "  ⚠️  이미 존재함. 기존 파일 백업 후 덮어씀 (.vscode/tasks.json.bak)"
    cp .vscode/tasks.json .vscode/tasks.json.bak
fi
cp "$TASKS_TEMPLATE" .vscode/tasks.json
echo "  ✅ .vscode/tasks.json 생성됨 (Ctrl+Shift+B 로 Semgrep 전체 스캔 실행)"
echo ""

# 6. .gitignore 업데이트
echo "[5/5] .gitignore 업데이트"
if ! grep -q "security-reports" .gitignore 2>/dev/null; then
    cat >> .gitignore <<'EOF'

# DevSecOps 빌드 산출물
security-reports/
EOF
    echo "  ✅ .gitignore에 security-reports/ 추가"
else
    echo "  ⚠️  이미 추가됨. 건너뜀"
fi
echo ""

# 7. Semgrep CLI 확인
echo "========================================"
echo "  Semgrep CLI 확인"
echo "========================================"
if command -v semgrep &> /dev/null; then
    echo "  ✅ $(semgrep --version 2>/dev/null | head -1)"
else
    echo "  ❌ semgrep CLI 가 PATH 에 없음"
    echo "     WSL 터미널에서:  python3 -m pip install --user semgrep"
    echo "     PATH 추가:        echo 'export PATH=\"\$HOME/.local/bin:\$PATH\"' >> ~/.bashrc && source ~/.bashrc"
fi
echo ""

# 8. 완료 메시지 및 다음 단계 안내
cat <<EOF
========================================
  ✅ DevSecOps 환경 설정 완료!
========================================

생성된 파일:
  - ci/Jenkinsfile
  - ci/devsecops-shared/ (submodule)
  - .vscode/tasks.json
  - .gitignore (수정)

다음 단계:

1. 변경사항 커밋 + push:

   git add .gitmodules ci/ .vscode/tasks.json .gitignore
   git commit -m "DevSecOps 환경 초기 설정 (projectName: ${PROJECT_NAME})"
   git push

   ※ 로컬에서 Semgrep 돌리는 방법: VS Code 에서 Ctrl+Shift+B 또는
      Ctrl+Shift+P → "Tasks: Run Task" → Semgrep 관련 Task 선택.

2. Jenkins Job 생성:
   - Jenkins에서 새 Pipeline Job 생성
   - Definition: Pipeline script from SCM
   - SCM: Git
   - Repository URL: (이 프로젝트 Yona 저장소 URL)
   - Credentials: (Yona 인증)
   - Script Path: ci/Jenkinsfile
   - Additional Behaviours:
     ✅ Recursively update submodules
     ✅ Use credentials from default remote

3. 빌드 실행 → Dependency-Track에 프로젝트 '${PROJECT_NAME}' 자동 생성 확인

즐거운 보안 개발하세요! 🛡
EOF
