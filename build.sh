#!/bin/sh
#
# Build seL4 for 3A5000, convert the image to .bin, and disassemble to .S
#

set -eu

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
BUILD_DIR="${SCRIPT_DIR}/build_3A5000"
IMAGE_DIR="${BUILD_DIR}/images"

# --- Build ---
if [ ! -f "${BUILD_DIR}/build.ninja" ]; then
    echo "[*] Initializing CMake build..."
    mkdir -p "${BUILD_DIR}"
    cd "${BUILD_DIR}"
    "${SCRIPT_DIR}/init-build.sh" -DPLATFORM=3A5000 "$@"
    cd "${SCRIPT_DIR}"
fi

echo "[*] Building with ninja..."
ninja -C "${BUILD_DIR}"

# --- Convert images to .bin and disassemble to .S ---
echo "[*] Processing images..."

# Detect loongarch64 cross toolchain binaries
find_tool() {
    for candidate in \
        "loongarch64-linux-gnu-$1" \
        "loongarch64-unknown-linux-gnu-$1" \
        "$1"
    do
        if command -v "$candidate" >/dev/null 2>&1; then
            echo "$candidate"
            return 0
        fi
    done
    echo "ERROR: $1 not found" >&2
    return 1
}

OBJCOPY=$(find_tool objcopy) || exit 1
OBJDUMP=$(find_tool objdump) || exit 1

echo "[*] objcopy: $OBJCOPY"
echo "[*] objdump: $OBJDUMP"

for elf in "${IMAGE_DIR}"/*; do
    # Only process plain ELF files (skip .bin and .S)
    case "$elf" in *.bin | *.S) continue ;; esac
    [ -f "$elf" ] || continue

    # .bin
    bin="${elf}.bin"
    echo "    $elf -> $bin"
    "$OBJCOPY" -O binary "$elf" "$bin"

    # .S  (disassembly)
    dis="${elf}.S"
    echo "    $elf -> $dis"
    "$OBJDUMP" -d "$elf" > "$dis"
done

echo "[*] Done. Images in: ${IMAGE_DIR}"
