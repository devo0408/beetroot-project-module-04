//
// Created by Denys Vovk on 01.01.2027.
//

#include "logger/i2c_bus.h"

static I2C_HandleTypeDef *hi2c;

void I2C_Bus_Init(I2C_HandleTypeDef *hi2c_init)
{
    hi2c = hi2c_init;
}
