#!/bin/bash
# 克隆 dockerfiles 仓库到 script_docker 目录下
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

cd "${SCRIPT_DIR}"

if [ -d "la-seL4-CAmkES-L4v-dockerfiles" ]; then
    echo "la-seL4-CAmkES-L4v-dockerfiles 已存在，跳过克隆"
else
    git clone https://github.com/tyyteam/la-seL4-CAmkES-L4v-dockerfiles.git
fi
