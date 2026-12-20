#!/usr/bin/env bash
set -euo pipefail

cmake --preset macos-release
cmake --build --preset macos-release --parallel
