//
// Created by Denys Vovk on 01.01.2027.
//

#include "logger/i2c_analyzer.h"
#include "logger/i2c_defs.h"

#define I2C_MAX_ADDRESS 128
#define I2C_SCAN_DEVICE_SCAN_ATTEMPTS 1
#define I2C_SCAN_DEVICE_SCAN_TIMEOUT_MS 10

static const uint8_t board_devices[] = {I2C_ADDRESS_SSD1306, I2C_ADDRESS_24C32_EEPROM, I2C_ADDRESS_DS1307, I2C_ADDRESS_BME280};
#define BOARD_DEVICES_COUNT (sizeof(board_devices) / sizeof(board_devices[0]))

static uint8_t found_addresses[I2C_MAX_ADDRESS];
static uint8_t found_count;

static bool is_address_found(uint8_t address)
{
    for (uint8_t i = 0; i < found_count; i++)
    {
        if (found_addresses[i] == address)
        {
            return true;
        }
    }
    return false;
}

bool I2C_Analyze(I2C_HandleTypeDef *hi2c)
{
    found_count = 0;

    for (uint16_t i = 0; i < I2C_MAX_ADDRESS; i++)
    {
        HAL_StatusTypeDef device_status = HAL_I2C_IsDeviceReady(
            hi2c,
            i << 1,
            I2C_SCAN_DEVICE_SCAN_ATTEMPTS,
            I2C_SCAN_DEVICE_SCAN_TIMEOUT_MS
        );

        if (device_status == HAL_OK)
        {
            found_addresses[found_count] = (uint8_t) i;
            found_count++;
        }
    }

    for (uint8_t i = 0; i < BOARD_DEVICES_COUNT; i++)
    {
        if (!is_address_found(board_devices[i]))
        {
            return false;
        }
    }

    return true;
}