/* generated thread header file - do not edit */
#ifndef SENSOR_THREAD_H_
#define SENSOR_THREAD_H_
#include "bsp_api.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "hal_data.h"
#ifdef __cplusplus
                extern "C" void sensor_thread_entry(void * pvParameters);
                #else
extern void sensor_thread_entry(void *pvParameters);
#endif
#include "rm_comms_i2c.h"
#include "rm_comms_api.h"
#include "rm_hs400x.h"
#include "rm_hs400x_api.h"
FSP_HEADER
/* I2C Communication Device */
extern const rm_comms_instance_t g_comms_i2c_device0;
extern rm_comms_i2c_instance_ctrl_t g_comms_i2c_device0_ctrl;
extern const rm_comms_cfg_t g_comms_i2c_device0_cfg;
#ifndef rm_hs400x_comms_i2c_callback
void rm_hs400x_comms_i2c_callback(rm_comms_callback_args_t *p_args);
#endif
/* HS400X Sensor */
extern const rm_hs400x_instance_t g_hs400x_sensor0;
extern rm_hs400x_instance_ctrl_t g_hs400x_sensor0_ctrl;
extern const rm_hs400x_cfg_t g_hs400x_sensor0_cfg;
#ifndef hs400x_comms_i2c_callback
void hs400x_comms_i2c_callback(rm_hs400x_callback_args_t *p_args);
#endif
FSP_FOOTER
#endif /* SENSOR_THREAD_H_ */
