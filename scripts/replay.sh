#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
case "${1:-}" in
  small) sh scripts/check-small.sh ;;
  nine-a) sh nine/run_nine.sh ;;
  nine-b) bash panel/reproduction/replay-nine.sh ;;
  all)
    sh scripts/check-small.sh
    sh nine/run_nine.sh
    bash panel/reproduction/replay-nine.sh
    ;;
  *) printf 'Usage: bash scripts/replay.sh {small|nine-a|nine-b|all}\n' >&2; exit 2 ;;
esac
