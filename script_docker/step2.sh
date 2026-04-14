#!/bin/bash
# 将 la-container alias 写入 ~/.bashrc，使用脚本所在目录的绝对路径
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DOCKERFILES_DIR="${SCRIPT_DIR}/la-seL4-CAmkES-L4v-dockerfiles"

# 避免重复写入
if grep -q "la-container" ~/.bashrc; then
    echo "alias la-container 已存在于 ~/.bashrc，跳过写入"
else
    echo "alias la-container='make -C ${DOCKERFILES_DIR} user_sel4-loongarch HOST_DIR=\$(pwd)'" >> ~/.bashrc
    echo "alias 已写入 ~/.bashrc"
fi

echo "请执行: source ~/.bashrc  或重新打开终端使 alias 生效"
