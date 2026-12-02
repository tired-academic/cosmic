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