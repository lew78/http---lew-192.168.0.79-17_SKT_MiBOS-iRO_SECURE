# DevSecOps 설정 AI 프롬프트 모음

이 파일은 팀원들이 AI(Claude, ChatGPT 등)에게 던져서 DevSecOps 환경을 쉽게 적용할 수 있는 프롬프트 템플릿입니다.

---

## 🚀 프롬프트 #1: 신규 프로젝트 DevSecOps 적용 (가장 많이 사용)

현재 프로젝트에 DevSecOps 환경을 처음 적용할 때 사용. **AI 채팅창에 그대로 복사**해서 붙여넣으세요.

````
우리 회사 DevSecOps 환경을 이 프로젝트에 적용해주세요.

### 참고 저장소
- Jenkins Shared Library + KISA Semgrep 룰: http://192.168.0.79/26_SK_SECURE_TEST/26_DEVSECOPS_SHARED
- 이 저장소를 submodule로 추가하고 Jenkins Shared Library로 사용합니다.

### 수행할 작업
1. 프로젝트 루트에 `ci/` 디렉토리 생성
2. `ci/devsecops-shared` 에 위 저장소를 Git submodule로 추가
3. `ci/Jenkinsfile` 작성 (아래 템플릿 사용)
4. `.vscode/tasks.json` 배치 (submodule 의 `ci/devsecops-shared/templates/tasks.json` 을 그대로 복사)
5. `.gitignore`에 `security-reports/` 추가
6. WSL Ubuntu 에 `semgrep` CLI 설치 확인 안내 (`python3 -m pip install --user semgrep`)

### Jenkinsfile 템플릿 (ci/Jenkinsfile)
```groovy
@Library('devsecops') _

devsecopsPipeline(
    projectName:     '<프로젝트명>',
    toolchainDir:    '<툴체인 경로, 예: /opt/ttl-uclibc-aau>',
    toolchainPrefix: '<컴파일러 prefix, 예: arm-buildroot-linux-uclibcgnueabi->',
    sysrootPath:     '<sysroot 경로, 예: /opt/ttl-uclibc-aau/arm-buildroot-linux-uclibcgnueabi/sysroot>',
    buildCmd:        'make TOOLCHAIN_PATH=${TOOLCHAIN_DIR} -j$(nproc)',
    binaryPath:      'bin/<실행파일명>',
    dtrackProject:   '<프로젝트명>',
    dtrackVersion:   '1.0'
)
```

### 툴체인별 예시

| 프로젝트 유형 | toolchainDir | toolchainPrefix |
|-------------|-------------|-----------------|
| AAU (uClibc) | `/opt/ttl-uclibc-aau` | `arm-buildroot-linux-uclibcgnueabi-` |
| KASS | `/opt/sdk-kass-2023.1` | `aarch64-xilinx-linux-` |
| Cruise (Xilinx) | `/opt/sdk-cruise-2023.1` | `aarch64-xilinx-linux-` |
| TI DM814x | `/opt/ti-ezsdk_dm814x-evm_5_05_02_00` | `arm-none-linux-gnueabi-` |
| Linaro | `/opt/linaro-toolchain` | `arm-linux-gnueabihf-` |

툴체인 prefix 확인:
```bash
ls /opt/<your-toolchain>/bin/*-gcc
# 예: /opt/ttl-uclibc-aau/bin/arm-buildroot-linux-uclibcgnueabi-gcc
#     → prefix: arm-buildroot-linux-uclibcgnueabi-
```

### VS Code tasks.json (.vscode/tasks.json)

submodule 안의 템플릿을 그대로 복사.

```bash
mkdir -p .vscode
cp ci/devsecops-shared/templates/tasks.json .vscode/tasks.json
```

이 파일은 `semgrep` CLI 를 VS Code Task 로 실행해 결과를 **문제(PROBLEMS) 탭** 에 집계한다.
기본 빌드 Task: `Ctrl+Shift+B` → `Semgrep: Scan All (KISA)`.

> Semgrep VS Code 확장(`semgrep.semgrep`) 은 **사용하지 않는다.** `git ls-files`
> 기반 동작으로 워크스페이스 인식 이슈가 있어 tasks.json 방식으로 일원화.

### 내 프로젝트 정보
- 프로젝트명: <예: arbiter>
- 크로스 툴체인: <기본값 /opt/ttl-uclibc-aau>
- 빌드 산출물 경로: <예: bin/arbiter>

위 정보 기반으로 실제 파일을 만들어주고, 마지막에 git commit 명령어까지 알려주세요.
````

---

## 🔧 프롬프트 #2: 자동화 스크립트로 한 번에 설정

대화형 스크립트가 더 편하면:

```bash
# 프로젝트 루트에서 실행
curl -s http://192.168.0.79/26_SK_SECURE_TEST/26_DEVSECOPS_SHARED/raw/master/setup.sh | bash
```

또는 로컬에 스크립트 다운로드 후 실행:
```bash
wget http://192.168.0.79/26_SK_SECURE_TEST/26_DEVSECOPS_SHARED/raw/master/setup.sh
chmod +x setup.sh
./setup.sh
```

스크립트가 대화형으로 프로젝트 정보를 물어보고 자동 설정합니다.

---

## 🔄 프롬프트 #3: KISA 룰 / 파이프라인 업데이트

중앙 저장소가 업데이트되었을 때 내 프로젝트에 반영:

```
내 프로젝트의 ci/devsecops-shared submodule을 최신 버전으로 업데이트하고,
변경사항을 확인한 후 커밋까지 해주세요.
```

또는 수동으로:
```bash
cd ci/devsecops-shared
git pull origin master
cd ../..
git add ci/devsecops-shared
git commit -m "Update devsecops-shared to latest"
git push
```

---

## 🆕 프롬프트 #4: 신규 라이브러리 CPE 매핑 추가

프로젝트에 새 외부 라이브러리(openssl, zlib 등)를 추가한 경우 SBOM에서 인식시키기:

````
우리 ARM 프로젝트 바이너리에 <라이브러리명>이 새로 링크되었습니다.
SBOM에서 이 라이브러리의 버전 추출 + CPE 매핑이 되도록
26_DEVSECOPS_SHARED 저장소의 vars/devsecopsPipeline.groovy를 수정해주세요.

### 추가할 라이브러리 정보
- 라이브러리명: libXXX (예: libopenssl)
- CPE 벤더: <벤더명> (예: openssl)
- CPE 제품명: <제품명> (예: openssl)
- 버전 추출 방법: <strings 명령어로 확인한 패턴>

구체적으로 `case "$LIB_NAME" in` 블록에 케이스 추가해주세요.
````

---

## 📋 프롬프트 #5: Jenkins Job 생성 자동화

Jenkins CLI를 사용한 Job 자동 생성 (고급):

````
Jenkins에 신규 Pipeline Job을 자동 생성해주세요.

### Job 정보
- Job 이름: <예: SK_AAU_FW>
- Yona 저장소: http://192.168.0.79/<path>
- Credentials ID: <기존 Yona Credentials>
- Script Path: ci/Jenkinsfile

### 필요한 설정
- Pipeline script from SCM
- Git + 위 저장소
- Recursively update submodules 활성화
- Poll SCM 5분 간격

Jenkins CLI 명령어 또는 config.xml 템플릿을 알려주세요.
````

---

## 🏗 구조 이해 (참고)

```
프로젝트 저장소
├── .vscode/tasks.json           ← Semgrep CLI 실행용 VS Code Task
├── ci/
│   ├── Jenkinsfile              ← 10줄짜리 래퍼 (devsecopsPipeline 호출)
│   └── devsecops-shared/        ← submodule
│       ├── semgrep-rules/       ← KISA 룰
│       ├── templates/           ← tasks.json 템플릿
│       └── vars/                ← Jenkins Shared Library (서버에 등록)
└── (소스코드)
```

### 작동 흐름
1. 개발자가 코드 작성 → VS Code 에서 `Ctrl+Shift+B` 로 Semgrep 실행 (tasks.json)
2. Git push → Jenkins가 자동 빌드 시작
3. Jenkins가 `ci/Jenkinsfile` 실행 → `@Library('devsecops')` 로 공통 파이프라인 로드
4. SAST → Build → SBOM → SCA → Dependency-Track 업로드
5. 결과는 Jenkins 빌드 페이지 + Dependency-Track 웹 UI에서 확인
