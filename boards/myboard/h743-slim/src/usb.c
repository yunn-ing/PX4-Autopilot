/****************************************************************************
 * boards/myboard/h743-slim/src/usb.c
 *
 * USB D-/D+ use PA11/PA12.
 * The board has no dedicated GPIO connected to USB VBUS.
 * No board-specific VBUS GPIO initialization is required.
 ****************************************************************************/

#include "board_config.h"
#include <nuttx/usb/usbdev.h>
#include <debug.h>

__EXPORT void stm32_usbinitialize(void)
{
	/* Intentionally empty — no VBUS sense GPIO on this board */
}

__EXPORT void stm32_usbsuspend(FAR struct usbdev_s *dev, bool resume)
{
	uinfo("resume: %d\n", resume);
}

/*
 * PX4 convention:
 *   0     USB connected
 *   non-0 USB disconnected
 *
 * There is no physical VBUS sensing pin, so report connected.
 */
__EXPORT int board_read_VBUS_state(void)
{
	return 0;
}
