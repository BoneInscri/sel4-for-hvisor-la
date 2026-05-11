/*
 * Copyright 2024, seL4 Project
 *
 * SPDX-License-Identifier: GPL-2.0-only
 */

#pragma once

#include <types.h>
#include <api/failures.h>

// HyperAMP 3通道共享内存布局 (LoongArch, 页大小 16KB = 0x4000)
//
// CH0: 0xC0000000 ~ 0xC01FFFFF (2MB)  TX(16KB) + RX(16KB) + Data(2MB-32KB)
// CH1: 0xC0200000 ~ 0xC02FFFFF (1MB)  TX(16KB) + RX(16KB) + Data(1MB-32KB)
// CH2: 0xC0300000 ~ 0xC03FFFFF (1MB)  TX(16KB) + RX(16KB) + Data(1MB-32KB)
// 总占用: 0xC0000000 ~ 0xC0400000 = 4MB
//
// for 3A5000/3A6000

// CH0
#define SHM_TX_QUEUE_PADDR      0xC0000000UL
#define SHM_RX_QUEUE_PADDR      0xC0004000UL
#define SHM_DATA_PADDR          0xC0008000UL

// CH1
#define SHM_CH1_TX_QUEUE_PADDR  0xC0200000UL
#define SHM_CH1_RX_QUEUE_PADDR  0xC0204000UL
#define SHM_CH1_DATA_PADDR      0xC0208000UL

// CH2
#define SHM_CH2_TX_QUEUE_PADDR  0xC0300000UL
#define SHM_CH2_RX_QUEUE_PADDR  0xC0304000UL
#define SHM_CH2_DATA_PADDR      0xC0308000UL

// 队列和数据区大小
#define SHM_TX_QUEUE_SIZE       (4 * 4096)                          // 16KB TX Queue
#define SHM_RX_QUEUE_SIZE       (4 * 4096)                          // 16KB RX Queue
#define SHM_DATA_SIZE           (2 * 1024 * 1024 - 2 * 4 * 4096)   // CH0 数据区 2MB-32KB
#define SHM_CH1_DATA_SIZE       (1 * 1024 * 1024 - 2 * 4 * 4096)   // CH1 数据区 1MB-32KB
#define SHM_CH2_DATA_SIZE       (1 * 1024 * 1024 - 2 * 4 * 4096)   // CH2 数据区 1MB-32KB

// 虚拟地址定义 (CH0，兼容旧代码)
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