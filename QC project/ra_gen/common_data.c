/* generated common source file - do not edit */
#include "common_data.h"
#include "r_sci_i2c_cfg.h"
sci_i2c_instance_ctrl_t g_i2c_on_sci_i2c0_ctrl;
const sci_i2c_extended_cfg_t g_i2c_on_sci_i2c0_cfg_extend =
		{
				/* Actual calculated bitrate: 99981. Actual SDA delay: 300 ns. */.clock_settings.clk_divisor_value =
						0, .clock_settings.brr_value = 20,
				.clock_settings.mddr_value = 172,
				.clock_settings.bitrate_modulation = true,
				.clock_settings.cycles_value = 30, .clock_settings.snfr_value =
						(1), };

const i2c_master_cfg_t g_i2c_on_sci_i2c0_cfg = { .channel = 0, .rate =
		I2C_MASTER_RATE_STANDARD, .slave = 0x00, .addr_mode =
		I2C_MASTER_ADDR_MODE_7BIT,
#define RA_NOT_DEFINED (1)
#if (RA_NOT_DEFINED == RA_NOT_DEFINED)
		.p_transfer_tx = NULL,
#else
    .p_transfer_tx       = &RA_NOT_DEFINED,
#endif
#if (RA_NOT_DEFINED == RA_NOT_DEFINED)
		.p_transfer_rx = NULL,
#else
    .p_transfer_rx       = &RA_NOT_DEFINED,
#endif
#undef RA_NOT_DEFINED
		.p_callback = rm_comms_i2c_callback, .p_context = NULL,
#if defined(VECTOR_NUMBER_SCI0_RXI) && SCI_I2C_CFG_DTC_ENABLE
    .rxi_irq             = VECTOR_NUMBER_SCI0_RXI,
#else
		.rxi_irq = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI0_TXI)
    .txi_irq             = VECTOR_NUMBER_SCI0_TXI,
#else
		.txi_irq = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI0_TEI)
    .tei_irq             = VECTOR_NUMBER_SCI0_TEI,
#else
		.tei_irq = FSP_INVALID_VECTOR,
#endif
		.ipl = (12), /* (BSP_IRQ_DISABLED) is unused */
		.p_extend = &g_i2c_on_sci_i2c0_cfg_extend, };
/* Instance structure to use this module. */
const i2c_master_instance_t g_i2c_on_sci_i2c0 = { .p_ctrl =
		&g_i2c_on_sci_i2c0_ctrl, .p_cfg = &g_i2c_on_sci_i2c0_cfg, .p_api =
		&g_i2c_master_on_sci };
#if BSP_CFG_RTOS
#if BSP_CFG_RTOS == 1
#if !defined(bus_i2c_on_sci_i2c0_recursive_mutex)
TX_MUTEX bus_i2c_on_sci_i2c0_recursive_mutex_handle;
CHAR bus_i2c_on_sci_i2c0_recursive_mutex_name[] = "bus_i2c_on_sci_i2c0 recursive mutex";
#endif
#if !defined(bus_i2c_on_sci_i2c0_blocking_semaphore)
TX_SEMAPHORE bus_i2c_on_sci_i2c0_blocking_semaphore_handle;
CHAR bus_i2c_on_sci_i2c0_blocking_semaphore_name[] = "bus_i2c_on_sci_i2c0 blocking semaphore";
#endif
#elif BSP_CFG_RTOS == 2
#if !defined(bus_i2c_on_sci_i2c0_recursive_mutex)
SemaphoreHandle_t bus_i2c_on_sci_i2c0_recursive_mutex_handle;
StaticSemaphore_t bus_i2c_on_sci_i2c0_recursive_mutex_memory;
#endif
#if !defined(bus_i2c_on_sci_i2c0_blocking_semaphore)
SemaphoreHandle_t bus_i2c_on_sci_i2c0_blocking_semaphore_handle;
StaticSemaphore_t bus_i2c_on_sci_i2c0_blocking_semaphore_memory;
#endif
#endif

#if !defined(bus_i2c_on_sci_i2c0_recursive_mutex)
/* Recursive Mutex for I2C bus */
rm_comms_i2c_mutex_t bus_i2c_on_sci_i2c0_recursive_mutex =
{
    .p_mutex_handle = &bus_i2c_on_sci_i2c0_recursive_mutex_handle,
#if BSP_CFG_RTOS == 1 // ThradX
    .p_mutex_name = &bus_i2c_on_sci_i2c0_recursive_mutex_name[0],
#elif BSP_CFG_RTOS == 2 // FreeRTOS
    .p_mutex_memory = &bus_i2c_on_sci_i2c0_recursive_mutex_memory,
#endif
};
#endif

#if !defined(bus_i2c_on_sci_i2c0_blocking_semaphore)
/* Semaphore for blocking */
rm_comms_i2c_semaphore_t bus_i2c_on_sci_i2c0_blocking_semaphore =
{
    .p_semaphore_handle = &bus_i2c_on_sci_i2c0_blocking_semaphore_handle,
#if BSP_CFG_RTOS == 1 // ThreadX
    .p_semaphore_name = &bus_i2c_on_sci_i2c0_blocking_semaphore_name[0],
#elif BSP_CFG_RTOS == 2 // FreeRTOS
    .p_semaphore_memory = &bus_i2c_on_sci_i2c0_blocking_semaphore_memory,
#endif
};
#endif
#endif

/* Shared I2C Bus */
#define RA_NOT_DEFINED (1)
rm_comms_i2c_bus_extended_cfg_t bus_i2c_on_sci_i2c0_extended_cfg = {
#if !defined(RA_NOT_DEFINED)
    .p_driver_instance      = (void*)&RA_NOT_DEFINED,
#elif !defined(g_i2c_on_sci_i2c0)
		.p_driver_instance = (void*) &g_i2c_on_sci_i2c0,
#elif !defined(RA_NOT_DEFINED)
    .p_driver_instance      = (void*)&RA_NOT_DEFINED,
#endif
		.p_current_ctrl = NULL, .bus_timeout = 0xFFFFFFFF,
#if BSP_CFG_RTOS
#if !defined(bus_i2c_on_sci_i2c0_blocking_semaphore)
    .p_blocking_semaphore = &bus_i2c_on_sci_i2c0_blocking_semaphore,
#if !defined(bus_i2c_on_sci_i2c0_recursive_mutex)
    .p_bus_recursive_mutex = &bus_i2c_on_sci_i2c0_recursive_mutex,
#else
    .p_bus_recursive_mutex = NULL,
#endif
#else
    .p_bus_recursive_mutex = NULL,
    .p_blocking_semaphore = NULL,
#endif
#else
#endif

#if (0)
    .p_elc = (void*)&g_elc,
    .p_timer = (void*)&g_timer,
#else
		.p_elc = NULL, .p_timer = NULL,
#endif
		};
ioport_instance_ctrl_t g_ioport_ctrl;
const ioport_instance_t g_ioport = { .p_api = &g_ioport_on_ioport, .p_ctrl =
		&g_ioport_ctrl, .p_cfg = &g_bsp_pin_cfg, };
void g_common_init(void) {
}
