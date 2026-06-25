#!/bin/bash
# Semgrep runner for WSL Ubuntu-22.04
# Usage: wsl -d Ubuntu-22.04 -- bash /mnt/d/Project/ARM9/SKT_iRO/FW/semgrep/arbiter/run_semgrep.sh

export PATH="$HOME/.local/bin:$PATH"
PROJECT_DIR="/mnt/d/Project/ARM9/SKT_iRO/FW/semgrep/arbiter"

cd "$PROJECT_DIR" || { echo "ERROR: Cannot access $PROJECT_DIR"; exit 1; }

semgrep scan \
  --config=auto \
  --config=p/security-audit \
  --config=p/owasp-top-ten \
  --config=p/cwe-top-25 \
  --config=p/secrets \
  --timeout=120 \
  --timeout-threshold=1 \
  --max-target-bytes 0 \
  --debug \
  --config=../kisa \
  --exclude=arbiter.json \
  --exclude='*.o' \
  --json > arbiter.json
