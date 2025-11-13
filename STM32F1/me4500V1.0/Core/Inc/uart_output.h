#ifndef __UART_OUTPUT_H
#define __UART_OUTPUT_H
#include "main.h"
#include <stdint.h>
#include <stdio.h>

/**
 * UART输出模块 - 基于USART1（115200波特率）
 * 支持printf重定向和传感器数据传输
 */

/**
 * @brief 初始化UART输出（USART1已在MX_USART1_UART_Init中初始化）
 */
void uart_output_init(void);

/**
 * @brief 通过UART发送一个字符
 * @param ch: 要发送的字符
 * @return: 发送的字符
 */
int uart_putchar(int ch);

/**
 * @brief 通过UART发送数据缓冲区
 * @param data: 数据指针
 * @param len: 数据长度
 */
void uart_send_buffer(const uint8_t *data, uint32_t len);

/**
 * @brief 通过UART发送字符串
 * @param str: 字符串指针
 */
void uart_send_string(const char *str);

/**
 * @brief 通过UART发送IMU数据（格式化输出）
 * @param acc: 加速度数组 [x, y, z]
 * @param gyro: 角速度数组 [x, y, z]
 * @param angle: 欧拉角数组 [roll, pitch, yaw]
 */
void uart_send_imu_data(float *acc, float *gyro, float *angle);

#endif  /* __UART_OUTPUT_H */
