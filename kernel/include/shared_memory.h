/*
 * Copyright 2024, seL4 Project
 *
 * SPDX-License-Identifier: GPL-2.0-only
 */

#pragma once

#include <types.h>
#include <api/failures.h>

// 共享内存物理地址定义 16KB 队列
// 与 Linux 端布局匹配 (统一使用 16KB 对齐)
// for 3A5000/3A6000
// 物理地址定义 (与 kernel 配置匹配)
#define SHM_TX_QUEUE_PADDR  0xC0000000UL
#define SHM_RX_QUEUE_PADDR  0xC0004000UL
#define SHM_DATA_PADDR      0xC0008000UL

// HyperAMP 布局 (与 Linux 端和内核配置匹配)
#define SHM_TX_QUEUE_SIZE       (4 * 4096)        // 16KB TX Queue
#define SHM_RX_QUEUE_SIZE       (4 * 4096)        // 16KB RX Queue
#define SHM_DATA_SIZE           (4 * 1024 * 1024)  // 4MB Data Region

// 虚拟地址定义
#define SHM_TX_QUEUE_VADDR  (SHM_TX_QUEUE_PADDR + PPTR_BASE_OFFSET)
#define SHM_RX_QUEUE_VADDR  (SHM_RX_QUEUE_PADDR + PPTR_BASE_OFFSET)
#define SHM_DATA_VADDR      (SHM_DATA_PADDR + PPTR_BASE_OFFSET)
// 初始化共享内存 (内核启动时调用)
void init_shared_memory_kernel(void);

// 获取共享内存状态 (供内核其他模块调用)
void get_shared_memory_status(void);

// 简单的消息收发测试 (供内核模块调用)
void test_shared_memory_communication(void);

// 轮询检查共享内存消息 (定期调用)
void poll_shared_memory_messages(void);

// 内核级HyperAMP消息服务器主循环
void hyperamp_server_main_loop(int max_messages);