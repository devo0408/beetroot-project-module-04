//
// Created by Denys Vovk on 31.12.2026.
//

#include "app.h"

#define I2C_MAX_ADDRESS 128
#define I2C_SCAN_DEVICE_SCAN_ATTEMPTS 1
#define I2C_SCAN_DEVICE_SCAN_TIMEOUT_MS 10
#define I2C_MAX_DEVICES 3 // display, sensor, clock

static App_Params_t app_params;

static uint8_t found_addresses[I2C_MAX_DEVICES];
static uint8_t found_count;

void App_Init(const App_Params_t* params)
{
    app_params = *params;

    I2C_HandleTypeDef *hi2c = app_params.hi2c;
    for (uint16_t i = 0; i < I2C_MAX_ADDRESS; i++)
    {
        HAL_StatusTypeDef device_status = HAL_I2C_IsDeviceReady(
            hi2c,
            i << 1,
            I2C_SCAN_DEVICE_SCAN_ATTEMPTS,
            I2C_SCAN_DEVICE_SCAN_TIMEOUT_MS
        );

        if ((device_status == HAL_OK) && (found_count < I2C_MAX_DEVICES))
        {
            found_addresses[found_count] = (uint8_t) i << 1;
            found_count++;
        }
    }

}

void App_Run (void)
{
    // todo: implement me
}
