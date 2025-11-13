#include "IOI2C.h"
#include "i2c.h"

/**
 * I2C 驱动层实现 - 基于HAL库的I2C2接口
 * I2C2使用：PB10(SCL), PB11(SDA)
 */

extern I2C_HandleTypeDef hi2c2;  // 在i2c.c中定义

#define I2C_TIMEOUT  1000    // I2C超时时间（毫秒）

void IOI2C_Init(void)
{
    /* I2C2已在MX_I2C2_Init中初始化 */
}

int32_t IICreadBytes(uint8_t dev, uint8_t reg, uint8_t *data, uint32_t length)
{
    HAL_StatusTypeDef status;
    
    if(data == NULL || length == 0)
        return 0;
    
    /* 转换为8位地址格式（左移1位） */
    uint8_t addr_8bit = (dev << 1) & 0xFE;
    
    /* 第一步：发送设备地址和寄存器地址 */
    uint8_t reg_addr = reg;
    status = HAL_I2C_Master_Transmit(&hi2c2, addr_8bit, &reg_addr, 1, I2C_TIMEOUT);
    if(status != HAL_OK)
        return 0;
    
    /* 第二步：读取数据 */
    status = HAL_I2C_Master_Receive(&hi2c2, addr_8bit | 0x01, data, length, I2C_TIMEOUT);
    if(status != HAL_OK)
        return 0;
    
    return 1;
}

int32_t IICwriteBytes(uint8_t dev, uint8_t reg, uint8_t* data, uint32_t length)
{
    HAL_StatusTypeDef status;
    uint8_t tx_buffer[256];
    uint32_t i;
    
    if(data == NULL || length == 0 || length > 255)
        return 0;
    
    /* 转换为8位地址格式（左移1位） */
    uint8_t addr_8bit = (dev << 1) & 0xFE;
    
    /* 构建发送缓冲区：[寄存器地址] + [数据] */
    tx_buffer[0] = reg;
    for(i = 0; i < length; i++)
    {
        tx_buffer[i + 1] = data[i];
    }
    
    /* 发送寄存器地址和数据 */
    status = HAL_I2C_Master_Transmit(&hi2c2, addr_8bit, tx_buffer, length + 1, I2C_TIMEOUT);
    if(status != HAL_OK)
        return 0;
    
    return 1;
}
