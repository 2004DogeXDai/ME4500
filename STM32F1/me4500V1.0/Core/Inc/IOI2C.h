#ifndef __IOI2C_H
#define __IOI2C_H
#include "main.h"
#include <stdint.h>

/**
 * I2C读写函数，基于STM32 HAL库实现
 * 使用I2C2（PB10=SCL, PB11=SDA）
 */

// I2C设备地址定义（7位地址格式）
#define IMU_I2C_ADDR    0x50  // IMU传感器地址

/**
 * @brief I2C初始化（已通过MX_I2C2_Init在main.c中调用）
 */
void IOI2C_Init(void);

/**
 * @brief I2C读取多个字节
 * @param dev: 设备地址（7位格式）
 * @param reg: 寄存器地址
 * @param data: 存储读取数据的缓冲区
 * @param length: 要读取的字节数
 * @return: 1表示成功，0表示失败
 */
int32_t IICreadBytes(uint8_t dev, uint8_t reg, uint8_t *data, uint32_t length);

/**
 * @brief I2C写入多个字节
 * @param dev: 设备地址（7位格式）
 * @param reg: 寄存器地址
 * @param data: 要写入的数据缓冲区
 * @param length: 要写入的字节数
 * @return: 1表示成功，0表示失败
 */
int32_t IICwriteBytes(uint8_t dev, uint8_t reg, uint8_t* data, uint32_t length);

#endif  /* __IOI2C_H */
