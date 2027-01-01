//
// Created by Denys Vovk on 31.12.2026.
//

#include "app.h"
#include "logger/i2c_bus.h"
#include "logger/i2c_analyzer.h"

void App_Init(const App_Params_t* params)
{
    I2C_HandleTypeDef *hi2c = params->hi2c;

    bool is_all_devices_online = I2C_Analyze(hi2c);
    if (!is_all_devices_online) {
        // todo: A13 blink
    }

    I2C_Bus_Init(hi2c);
}

void App_Run (void)
{
    // todo: implement me
}
