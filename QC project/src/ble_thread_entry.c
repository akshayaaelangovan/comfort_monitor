/*
* Copyright (c) 2020 - 2024 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier:  BSD-3-Clause
*/
#include "ble_thread.h"
#include "ble_app.h"
#include "SEGGER_RTT.h"
/* BLE Thread entry function */
/* pvParameters contains TaskHandle_t */
void ble_thread_entry(void *pvParameters);
void ble_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);
    /* TODO: add your own code here */
    SEGGER_RTT_printf(0, "ble_thread_entry started\n");
    ble_app_init();
    SEGGER_RTT_printf(0, "ble_app_init() completed\n");
    while (1) {
        ble_app_run();
    }
}
