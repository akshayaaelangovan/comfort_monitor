/*
* Copyright (c) 2020 - 2024 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier:  BSD-3-Clause
*/
#include <stdio.h>
#include "common_utils.h"
#include "i2c.h"
// Uncomment the desired debug level
#include "log_disabled.h"
//#include "log_error.h"
//#include "log_warning.h"
//#include "log_info.h"
//#include "log_debug.h"

static bool init_done = false;

fsp_err_t i2c_initialize(void) {
    fsp_err_t status = FSP_ERR_ALREADY_OPEN;
    if (false == init_done) {
        // Perform initialization of all I2C buses
        i2c_master_instance_t * p_driver_instance;
        p_driver_instance = (i2c_master_instance_t *) bus_i2c_on_sci_i2c0_extended_cfg.p_driver_instance;
        /* Open I2C driver for bus_i2c_on_sci_i2c0, this must be done before calling any COMMS API */
        status = p_driver_instance->p_api->open(p_driver_instance->p_ctrl, p_driver_instance->p_cfg);
        if (FSP_SUCCESS == status) {
          init_done = true;
        } else {
          log_error("I2C bus_i2c_on_sci_i2c0 open error %d", status)
        }

    }
    return status;
}

void i2c_deinitialize(void) {
    fsp_err_t status = FSP_ERR_NOT_OPEN;
    if (true == init_done) {
        // Perform initialization of all I2C buses
        i2c_master_instance_t * p_driver_instance;
        p_driver_instance = (i2c_master_instance_t *) bus_i2c_on_sci_i2c0_extended_cfg.p_driver_instance;
        /* Close I2C driver for bus_i2c_on_sci_i2c0 */
        status = p_driver_instance->p_api->close(p_driver_instance->p_ctrl);
        if (FSP_SUCCESS == status) {
          init_done = false;
        } else {
          log_error("I2C bus_i2c_on_sci_i2c0 close error %d", status)
        }
      
    }
}
