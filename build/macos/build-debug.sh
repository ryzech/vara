#!/usr/bin/env bash
set -euo pipefail

cmake --preset macos-debug
cmake --build --preset macos-debug --parallel
