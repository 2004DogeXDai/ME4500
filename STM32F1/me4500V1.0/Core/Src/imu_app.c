#include "imu_app.h"
#include "wit_c_sdk.h"
#include "IOI2C.h"
#include "delay.h"
#include "uart_output.h"
#include <stdio.h>

/**
 * IMU应用模块实现 - 基于wit_c_sdk
 * 通过I2C与JY901S IMU传感器通信
 */

static IMU_DataTypeDef s_imu_data = {0};
static uint8_t s_data_update_flag = 0;
static float s_angle_offset[3] = {0.0f, 0.0f, 0.0f};
static uint8_t s_angle_offset_init = 0;

/**
 * wit_c_sdk回调函数：当接收到新数据时调用
 */
static void imu_data_update_callback(uint32_t uiReg, uint32_t uiRegNum)
{
    uint32_t i;
    
    for(i = 0; i < uiRegNum; i++)
    {
        switch(uiReg)
        {
            case AZ:  /* 加速度Z轴 */
                s_data_update_flag |= ACC_UPDATE;
                break;
            case GZ:  /* 角速度Z轴 */
                s_data_update_flag |= GYRO_UPDATE;
                break;
            case HZ:  /* 磁场Z轴 */
                s_data_update_flag |= MAG_UPDATE;
                break;
            case Yaw:  /* 偏航角 */
                s_data_update_flag |= ANGLE_UPDATE;
                break;
            case MS:  /* 毫秒 */
                s_data_update_flag |= TIME_UPDATE;
                break;
            default:
                break;
        }
        uiReg++;
    }
}

int imu_app_init(void)
{
    int i, iRetry;
    
    printf("IMU App: Initializing...\r\n");
    
    /* 初始化延时模块 */
    delay_init();
    
    /* 初始化I2C */
    IOI2C_Init();
    
    /* 初始化wit_c_sdk */
    WitInit(WIT_PROTOCOL_I2C, 0x50);  /* I2C协议，地址0x50 */
    WitI2cFuncRegister(IICwriteBytes, IICreadBytes);  /* 注册I2C读写函数 */
    WitRegisterCallBack(imu_data_update_callback);    /* 注册数据更新回调 */
    WitDelayMsRegister(delay_ms);                      /* 注册延时函数 */
    
    printf("IMU App: Scanning sensor address...\r\n");
    
    /* 自动扫描IMU传感器地址 */
    for(i = 0; i < 0x7F; i++)
    {
        WitInit(WIT_PROTOCOL_I2C, i);
        iRetry = 2;
        do
        {
            s_data_update_flag = 0;
            WitReadReg(AX, 3);  /* 读取加速度数据 */
            delay_ms(5);
            if(s_data_update_flag != 0)
            {
                printf("IMU App: Sensor found at address 0x%02X\r\n", i);
                printf("IMU App: Initialization successful\r\n");
                
                /* 初始化数据 */
                s_angle_offset_init = 0;
                s_data_update_flag = 0;
                
                return 0;
            }
            iRetry--;
        }while(iRetry);
    }
    
    printf("IMU App: Sensor not found! Please check I2C connection.\r\n");
    return -1;
}

void imu_app_deinit(void)
{
    WitDeInit();
    printf("IMU App: Deinitialized\r\n");
}

int imu_read_data(void)
{
    int i;
    float fAcc[3], fGyro[3], fAngle[3];
    
    /* 读取加速度、角速度和欧拉角数据 */
    if(WitReadReg(AX, 12) != WIT_HAL_OK)
        return -1;
    
    delay_ms(10);
    
    /* 检查数据更新 */
    if(s_data_update_flag == 0)
        return -1;
    
    /* 转换加速度（单位：g）*/
    for(i = 0; i < 3; i++)
    {
        fAcc[i] = sReg[AX + i] / 32768.0f * 16.0f;
    }
    
    /* 转换角速度（单位：°/s）*/
    for(i = 0; i < 3; i++)
    {
        fGyro[i] = sReg[GX + i] / 32768.0f * 2000.0f;
    }
    
    /* 转换欧拉角（单位：°）*/
    for(i = 0; i < 3; i++)
    {
        fAngle[i] = sReg[Roll + i] / 32768.0f * 180.0f;
    }
    
    /* 初始化欧拉角偏移 */
    if(!s_angle_offset_init)
    {
        for(i = 0; i < 3; i++)
        {
            s_angle_offset[i] = fAngle[i];
        }
        s_angle_offset_init = 1;
    }
    
    /* 存储数据到结构体 */
    for(i = 0; i < 3; i++)
    {
        s_imu_data.acc[i] = fAcc[i];
        s_imu_data.gyro[i] = fGyro[i];
        s_imu_data.angle[i] = fAngle[i] - s_angle_offset[i];  /* 减去偏移 */
        s_imu_data.mag[i] = sReg[HX + i];
    }
    
    s_imu_data.temp = sReg[TEMP];
    s_imu_data.update_flag = s_data_update_flag;
    
    return 0;
}

IMU_DataTypeDef* imu_get_data(void)
{
    return &s_imu_data;
}

uint8_t imu_check_update(void)
{
    return s_data_update_flag;
}

void imu_clear_update_flag(void)
{
    s_data_update_flag = 0;
}

int imu_set_output_rate(uint32_t rate)
{
    if(WitSetOutputRate(rate) != WIT_HAL_OK)
        return -1;
    
    delay_ms(20);
    
    return 0;
}

int imu_start_acc_calibration(void)
{
    printf("IMU App: Starting acceleration calibration...\r\n");
    printf("IMU App: Please place the sensor horizontally\r\n");
    
    if(WitStartAccCali() != WIT_HAL_OK)
    {
        printf("IMU App: Acceleration calibration start failed\r\n");
        return -1;
    }
    
    return 0;
}

int imu_stop_acc_calibration(void)
{
    printf("IMU App: Stopping acceleration calibration...\r\n");
    
    if(WitStopAccCali() != WIT_HAL_OK)
    {
        printf("IMU App: Acceleration calibration stop failed\r\n");
        return -1;
    }
    
    printf("IMU App: Acceleration calibration completed\r\n");
    
    return 0;
}
