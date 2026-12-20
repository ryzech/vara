#!/usr/bin/env bash
set -euo pipefail

base="https://sdk.lunarg.com/sdk/download/latest/mac"
version="$(curl -fsSL "$base/config.json" | jq -r '.version')"

curl -fL "$base/vulkan-sdk.zip" -o /tmp/vulkan-sdk.zip
unzip -q /tmp/vulkan-sdk.zip -d /tmp

app="/tmp/vulkansdk-macOS-$version.app"
"$app/Contents/MacOS/vulkansdk-macOS-$version" \
    --accept-licenses --default-answer --confirm-command install \
    com.lunarg.vulkan.core com.lunarg.vulkan.volk com.lunarg.vulkan.vma

rm -rf "$app" /tmp/vulkan-sdk.zip
