/*
* Copyright (c) 2020 - 2024 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier:  BSD-3-Clause
*/

#ifndef QC_SVC_H
#define QC_SVC_H

#include <stdint.h>
#include "sm_handle.h"

typedef enum e_qc_svc_err
{
    QC_SVC_SUCCESS                     = 0,
    QC_SVC_ERR_INVALID_REQEST          = 1,
    QC_SVC_ERR_UNKNOWN_REQUEST_TYPE    = 2,
    QC_SVC_ERR_ALREADY_REGISTERED      = 3,
    QC_SVC_ERR_HANLDERS_NOT_REGISTERED = 4,
    QC_SVC_ERR_UNKNOWN_ID              = 5,
} qc_svc_error_t;

typedef void (* qc_svc_request_handler_t)(uint16_t id, uint8_t const * const data);
typedef void (* qc_svc_response_transmit_cb_t)(uint8_t const * const data, uint16_t len);

typedef struct
{
    uint16_t                 id;
    qc_svc_request_handler_t rd_handler;
    qc_svc_request_handler_t wr_handler;
    sm_handle				sensor_handler;
} qc_svc_request_handlers_t;

qc_svc_error_t qc_svc_set_transport_mtu(uint16_t mtu);
qc_svc_error_t qc_svc_register_handlers(qc_svc_request_handlers_t const * const p_handlers);
qc_svc_error_t qc_svc_register_transmit_cb(qc_svc_response_transmit_cb_t cb);
qc_svc_error_t qc_svc_handle_request(uint8_t const * const p_request, uint32_t len);
qc_svc_error_t qc_svc_send_read_response(qc_svc_error_t status, uint16_t id, uint16_t len, uint8_t * data);
qc_svc_error_t qc_svc_handle_response_write_cfm(void);

#endif
