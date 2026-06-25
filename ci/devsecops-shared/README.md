# DevSecOps Shared

SKT 보안 구축용 통합 저장소. 다음 2가지 역할을 합니다:

1. **KISA Semgrep 룰셋** - 프로젝트에서 Git Submodule로 사용
2. **Jenkins Shared Library** - 프로젝트 Jenkinsfile이 공통 파이프라인 로직 호출

## 🚀 빠른 시작 (신규 프로젝트 적용)

### 방법 A: 자동화 스크립트 (가장 간단)
```bash
# 프로젝트 루트에서 실행
curl -s http://192.168.0.79/26_SK_SECURE_TEST/26_DEVSECOPS_SHARED/raw/master/setup.sh | bash
```
또는 [setup.sh](setup.sh) 다운로드 후 실행.

### 방법 B: AI 프롬프트 (Claude/ChatGPT 등)
[AI_PROMPT.md](AI_PROMPT.md) 의 프롬프트를 복사해서 AI에게 전달하면 자동으로 설정.

### 방법 C: 수동 (아래 2번 섹션 참고)

## 저장소 구조

```
devsecops-shared/
├── semgrep-rules/
│   └── kisa-49-draft-semgrep.yaml    # KISA 49개 항목 Semgrep 룰 (53개)
├── templates/
│   └── tasks.json                    # VS Code Task 템플릿 (로컬 Semgrep 실행용)
├── vars/
│   └── devsecopsPipeline.groovy      # Jenkins Shared Library 진입점
├── setup.sh                          # 신규 프로젝트 자동 설정 스크립트
└── AI_PROMPT.md                      # AI 프롬프트 템플릿
```

## 1. Jenkins Shared Library 설정 (1회만)

Jenkins 관리 → **Configure System** → **Global Pipeline Libraries**:

| 항목 | 값 |
|------|------|
| Name | `devsecops` |
| Default version | `master` |
| Retrieval method | Modern SCM → Git |
| Project Repository | `http://192.168.0.79/<owner>/devsecops-shared` |
| Credentials | (Yona 인증 정보) |

## 2. 프로젝트별 적용

### 2-1. Submodule 추가
```bash
cd your-project
mkdir -p ci
cd ci
git submodule add http://192.168.0.79/<owner>/devsecops-shared devsecops-shared
cd ..
git commit -m "Add devsecops-shared submodule"
```

### 2-2. Jenkinsfile 작성
`ci/Jenkinsfile`:
```groovy
@Library('devsecops') _

devsecopsPipeline(
    projectName:   'arbiter',
    toolchainDir:  '/opt/ttl-uclibc-aau',
    binaryPath:    'bin/arbiter',
    dtrackProject: 'arbiter',
    dtrackVersion: '1.0'
)
```

> **Git URL / Credentials / Branch 는 Jenkins Job 설정에서 관리**합니다.
> Jenkinsfile에는 프로젝트별 고유 식별자와 경로만 기록.

### 2-3. VS Code 로컬 Semgrep 실행 (tasks.json)

submodule 안의 템플릿을 프로젝트에 배치:
```bash
mkdir -p .vscode
cp ci/devsecops-shared/templates/tasks.json .vscode/tasks.json
```

VS Code 에서 `Ctrl+Shift+B` → **Semgrep: Scan All (KISA)** 로 Jenkins 파이프라인과 동일한 CLI 가 실행되고, 결과는 터미널 + **문제(PROBLEMS) 탭** 에 자동 집계.

> 이전에 안내하던 `semgrep.semgrep` VS Code 확장은 `git ls-files` 기반 동작으로 워크스페이스 인식 이슈가 있어 **사용하지 않는다.** 로컬 Semgrep 실행은 tasks.json 방식으로 일원화.
>
> WSL 사용 중이면 WSL Ubuntu 에 `semgrep` CLI 설치 필요:
> `python3 -m pip install --user semgrep`

### 2-4. Jenkins Job 설정
- Definition: `Pipeline script from SCM`
- Script Path: `ci/Jenkinsfile`
- Additional Behaviours:
  - ✅ Recursively update submodules
  - ✅ Use credentials from default remote

## 3. devsecopsPipeline 파라미터

| 파라미터 | 필수 | 기본값 | 설명 |
|---------|:----:|--------|------|
| `projectName` | ✅ | - | 프로젝트 식별자 |
| `toolchainDir` | | `/opt/ttl-uclibc-aau` | 크로스 툴체인 루트 경로 |
| `toolchainPrefix` | | `arm-buildroot-linux-uclibcgnueabi-` | 컴파일러/readelf prefix |
| `sysrootPath` | | `${toolchainDir}/${prefix에서-제거}/sysroot` | sysroot 경로 (라이브러리 탐색용) |
| `buildCmd` | | `make TOOLCHAIN_PATH=${TOOLCHAIN_DIR} -j$(nproc)` | 빌드 명령어 |
| `binaryPath` | | `bin/arbiter` | 빌드 산출물 경로 |
| `reportDir` | | `security-reports` | 리포트 출력 디렉토리 |
| `kisaRulePath` | | `ci/devsecops-shared/semgrep-rules/kisa-49-draft-semgrep.yaml` | Semgrep 룰 경로 |
| `dtrackProject` | | `projectName` 값 | Dependency-Track 프로젝트명 |
| `dtrackVersion` | | `1.0` | Dependency-Track 프로젝트 버전 |

> Git URL / Credentials / Branch 는 파라미터에 없음.
> Jenkins Job의 **Pipeline script from SCM** 설정에서 관리됩니다.

### 툴체인별 설정 예시

| 프로젝트 유형 | toolchainDir | toolchainPrefix |
|-------------|-------------|-----------------|
| AAU (uClibc) | `/opt/ttl-uclibc-aau` | `arm-buildroot-linux-uclibcgnueabi-` |
| KASS/Cruise (Xilinx) | `/opt/sdk-kass-2023.1` | `aarch64-xilinx-linux-` |
| TI DM814x | `/opt/ti-ezsdk_dm814x-evm_5_05_02_00` | `arm-none-linux-gnueabi-` |
| Linaro | `/opt/linaro-toolchain` | `arm-linux-gnueabihf-` |

툴체인 prefix 확인 명령:
```bash
ls /opt/<toolchain>/bin/*-gcc
```

## 4. 파이프라인 스테이지

`devsecopsPipeline` 호출 시 다음 스테이지가 자동 실행됩니다:

1. **Checkout** — 프로젝트 + submodule 체크아웃
2. **Prepare** — 리포트 디렉토리 생성
3. **SAST - Semgrep** — auto + security-audit + owasp-top-ten + cwe-top-25 + secrets + KISA 룰
4. **Build - Cross Compile** — ARM uClibc 크로스컴파일
5. **SBOM - ARM Binary** — readelf 기반 SPDX + CycloneDX 생성 (CPE 포함)
6. **SCA - Grype** — NVD 기반 CVE 매칭
7. **Upload to Dependency-Track** — CycloneDX SBOM 업로드
8. **Generate HTML Report** — 종합 리포트 생성
9. **Post** — 아카이브 + Warnings Plugin + HTML Publisher

## 5. 룰 / 파이프라인 업데이트

### 중앙 저장소에서 변경
```bash
cd devsecops-shared
# semgrep-rules/ 또는 vars/ 수정
git commit -am "Update: ..."
git push
```

### 각 프로젝트에서 반영
```bash
cd your-project/ci/devsecops-shared
git pull origin master
cd ../..
git add ci/devsecops-shared
git commit -m "Update devsecops-shared to latest"
git push
```

> Jenkins Shared Library는 자동으로 최신 `master` 사용.
> Submodule은 수동 업데이트 필요 (감사 재현성 목적).

## 6. 커버리지

KISA 2021.11.30 개정 49개 항목 중 **45개 대응** (53개 룰):

| 분류 | KISA 항목 | 대응 룰 |
|------|:-------:|:-----:|
| 입력데이터 검증 및 표현 | 17 | 17 |
| 보안기능 | 16 | 12 |
| 시간 및 상태 | 2 | 2 |
| 에러처리 | 3 | 3 |
| 코드오류 | 5 | 5 |
| 캡슐화 | 4 | 4 |
| API 오용 | 2 | 2 |
| **합계** | **49** | **45** |

### 미대응 4개 (수동 코드리뷰 필요)
- 적절한 인증 없는 중요기능 허용 (SR2-1)
- 부적절한 인가 (SR2-2)
- 무결성 검사 없는 코드 다운로드 (SR2-15)
- 반복된 인증시도 제한 기능 부재 (SR2-16)
