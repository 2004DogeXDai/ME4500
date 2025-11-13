#include "delay.h"

/**
 * 延时模块实现 - 基于HAL库SysTick
 */

static volatile uint32_t s_uiTickCount = 0;  // 毫秒计数器
static uint8_t s_ucDelayInitFlag = 0;

/**
 * SysTick中断处理函数
 * 每1ms调用一次
 */
void SysTick_Handler(void)
{
    s_uiTickCount++;
    HAL_IncTick();  // 调用HAL库的Tick增量函数
}

void delay_init(void)
{
    /* HAL_Init()已经配置了SysTick（1ms中断）
     * 这里只需要标记初始化完成
     */
    s_uiTickCount = 0;
    s_ucDelayInitFlag = 1;
}

void delay_ms(uint16_t ms)
{
    if(!s_ucDelayInitFlag)
        return;
    
    uint32_t startTick = s_uiTickCount;
    uint32_t elapsed = 0;
    
    while(elapsed < ms)
    {
        elapsed = s_uiTickCount - startTick;
        /* 防止溢出 */
        if(s_uiTickCount < startTick)
        {
            elapsed = (0xFFFFFFFF - startTick) + s_uiTickCount + 1;
        }
    }
}

void delay_us(uint16_t us)
{
    /* 基于SysTick的微秒延时（不精确，仅用于粗延时） */
    uint32_t startTick = HAL_GetTick();
    
    if(us > 1000)
    {
        delay_ms(us / 1000);
        us = us % 1000;
    }
    
    /* 近似延时 */
    uint32_t cycles = us * (SystemCoreClock / 1000000);
    while(cycles--);
}

uint32_t GetTickCount(void)
{
    return s_uiTickCount;
}
