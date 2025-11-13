#include "uart_output.h"
#include "usart.h"
#include <stdio.h>

/**
 * UART输出模块实现 - 基于HAL库的USART1
 * USART1: PA9(TX), PA10(RX), 115200波特率
 */

extern UART_HandleTypeDef huart1;

void uart_output_init(void)
{
    /* USART1已在MX_USART1_UART_Init中初始化 */
}

int uart_putchar(int ch)
{
    HAL_StatusTypeDef status;
    uint8_t data = (uint8_t)ch;
    
    status = HAL_UART_Transmit(&huart1, &data, 1, 1000);
    if(status != HAL_OK)
        return -1;
    
    return ch;
}

void uart_send_buffer(const uint8_t *data, uint32_t len)
{
    if(data == NULL || len == 0)
        return;
    
    HAL_UART_Transmit(&huart1, (uint8_t *)data, len, 5000);
}

void uart_send_string(const char *str)
{
    if(str == NULL)
        return;
    
    uint32_t len = 0;
    while(str[len] != '\0')
        len++;
    
    uart_send_buffer((const uint8_t *)str, len);
}

void uart_send_imu_data(float *acc, float *gyro, float *angle)
{
    char buffer[200];
    int len;
    
    if(acc == NULL || gyro == NULL || angle == NULL)
        return;
    
    /* 格式：acc_x acc_y acc_z gyro_x gyro_y gyro_z roll pitch yaw */
    len = snprintf(buffer, sizeof(buffer),
                   "ACC:%.2f %.2f %.2f  GYRO:%.2f %.2f %.2f  ANGLE:%.2f %.2f %.2f\r\n",
                   acc[0], acc[1], acc[2],
                   gyro[0], gyro[1], gyro[2],
                   angle[0], angle[1], angle[2]);
    
    if(len > 0 && len < (int)sizeof(buffer))
    {
        uart_send_buffer((const uint8_t *)buffer, len);
    }
}

/**
 * printf重定向到UART1
 * 需要在工程中包含stdio.h
 */
int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 1000);
    return ch;
}

/* 标准库printf支持 */
int _write(int file, char *ptr, int len)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)ptr, len, 5000);
    return len;
}
