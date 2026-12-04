#!/usr/bin/env sh

# Cosmic Setup Script for Linux (x86_64) and macOS (arm64)
# SPDX-License-Identifier: zlib

set -euo pipefail

ok() {
    printf '[ ok ] %s\n' "$*"
}

warn() {
    printf '[warn] %s\n' "$*" >&2
}

bad() {
    printf '[fail] %s\n' "$*" >&2
}

if [ -f ".cdone" ]; then
    bad "The setup flag is already set, please remove it:"
    bad "       rm -f .cdone"
    exit 1
fi

HOST_OS=$(uname -s)
HOST_ARCH=$(uname -m)

ok "Host OS:          $HOST_OS"
ok "CPU Architecture: $HOST_ARCH"
ok "User Shell:       $(which $SHELL)"

if [ $HOST_OS == "Darwin" ]; then
    MEM=$(sysctl -n hw.memsize)
    ok "System Memory:    $MEM bytes"
fi

if [ $HOST_OS == "Linux" ]; then
    MEM=$(awk '/MemTotal/ {print $2 * 1024}' /proc/meminfo)
    ok "System Memory:    $MEM bytes"
fi

ok "Git Version:       $(git --version)"
echo

CC=clang
CXX=clang++
CMAKE=cmake
MAKE=gmake

for tool in "$CC" "$CXX" "$CMAKE" "$MAKE"; do
    command -v "$tool" >/dev/null 2>&1 || {
        bad 'Required tool not found: %s\n' "$tool" >&2
        exit 1
    }
    ok "Found required tool $tool"
    continue
done

rm -rf build
rm -rf vendor
rm -rf generated

mkdir -pv vendor
mkdir -pv build

touch .cdone
exit 0