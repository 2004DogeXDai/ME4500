#ifndef __IMU_APP_H
#define __IMU_APP_H
#include "main.h"
#include <stdint.h>

/**
 * IMU应用模块 - 集成wit_c_sdk IMU传感器读取
 * 使用I2C2与JY901S传感器通信
 */

/* 数据更新标志 */
#define ACC_UPDATE      0x01
#define GYRO_UPDATE     0x02
#define ANGLE_UPDATE    0x04
#define MAG_UPDATE      0x08
#define TIME_UPDATE     0x10

/* IMU数据结构 */
typedef struct {
    float acc[3];           /* 加速度 [x, y, z] */
    float gyro[3];          /* 角速度 [x, y, z] */
    float angle[3];         /* 欧拉角 [roll, pitch, yaw] */
    int16_t mag[3];         /* 磁场 [x, y, z] */
    uint16_t temp;          /* 温度 */
    uint8_t update_flag;    /* 数据更新标志 */
} IMU_DataTypeDef;

/**
 * @brief IMU应用初始化
 * @return: 0表示成功，-1表示失败
 */
int imu_app_init(void);

/**
 * @brief IMU应用去初始化
 */
void imu_app_deinit(void);

/**
 * @brief 读取IMU数据
 * @return: 0表示成功，-1表示失败
 */
int imu_read_data(void);

/**
 * @brief 获取IMU原始数据结构
 * @return: 指向IMU数据结构的指针
 */
IMU_DataTypeDef* imu_get_data(void);

/**
 * @brief 检查是否有新的IMU数据更新
 * @return: 更新标志位（ACC_UPDATE | GYRO_UPDATE | ANGLE_UPDATE等）
 */
uint8_t imu_check_update(void);

/**
 * @brief 清除IMU数据更新标志
 */
void imu_clear_update_flag(void);

/**
 * @brief 设置IMU输出速率
 * @param rate: 输出速率（10Hz, 50Hz, 100Hz等）
 * @return: 0表示成功，-1表示失败
 */
int imu_set_output_rate(uint32_t rate);

/**
 * @brief 启动加速度计校准
 * @return: 0表示成功，-1表示失败
 */
int imu_start_acc_calibration(void);

/**
 * @brief 停止加速度计校准
 * @return: 0表示成功，-1表示失败
 */
int imu_stop_acc_calibration(void);

#endif  /* __IMU_APP_H */
