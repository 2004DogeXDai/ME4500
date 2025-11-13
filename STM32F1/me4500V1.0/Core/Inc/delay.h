#ifndef __DELAY_H
#define __DELAY_H
#include "main.h"
#include <stdint.h>

/**
 * 延时模块 - 基于HAL库的SysTick
 */

/**
 * @brief 初始化SysTick定时器（1ms中断）
 */
void delay_init(void);

/**
 * @brief 毫秒延时
 * @param ms: 延时毫秒数
 */
void delay_ms(uint16_t ms);

/**
 * @brief 微秒延时（基于SysTick）
 * @param us: 延时微秒数
 */
void delay_us(uint16_t us);

/**
 * @brief 获取系统运行时间（毫秒）
 * @return: 系统运行时间，单位毫秒
 */
uint32_t GetTickCount(void);

#endif  /* __DELAY_H */
