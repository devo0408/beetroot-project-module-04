//
// Created by Denys Vovk on 31.12.2026.
//

#ifndef BEETROOT_PROJECT_MODULE_04_APP_H
#define BEETROOT_PROJECT_MODULE_04_APP_H

#include "main.h"

typedef struct
{
    I2C_HandleTypeDef *hi2c;
} App_Params_t;

void App_Init (const App_Params_t* params);
void App_Run(void);

#endif //BEETROOT_PROJECT_MODULE_04_APP_H