/*
 * SPDX-FileCopyrightText: Copyright Nordic Semiconductor ASA
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/ztest.h>
#include <zephyr/usb/usbh.h>
#include <zephyr/logging/log.h>
#include <zephyr/devicetree.h>

#include "usbh_device.h"

LOG_MODULE_REGISTER(udc_test, LOG_LEVEL_INF);

const struct device *const uhc_dev = DEVICE_DT_GET(DT_NODELABEL(zephyr_uhc0));

USBH_CONTROLLER_DEFINE(uhs_ctx, uhc_dev);

int test_uhc_event_cb(const struct device *const dev,
		      const struct uhc_event *const event)
{
	switch (event->type) {
	case UHC_EVT_DEV_CONNECTED_LS:
		LOG_INF("UHC_EVT_DEV_CONNECTED_LS with status %d", event->status);
		break;
	case UHC_EVT_DEV_CONNECTED_FS:
		LOG_INF("UHC_EVT_DEV_CONNECTED_FS with status %d", event->status);
		break;
	case UHC_EVT_DEV_CONNECTED_HS:
		LOG_INF("UHC_EVT_DEV_CONNECTED_HS with status %d", event->status);
		break;
	case UHC_EVT_DEV_REMOVED:
		LOG_INF("UHC_EVT_DEV_REMOVED with status %d", event->status);
		break;
	case UHC_EVT_RESETED:
		LOG_INF("UHC_EVT_RESETED with status %d", event->status);
		break;
	case UHC_EVT_SUSPENDED:
		LOG_INF("UHC_EVT_SUSPENDED with status %d", event->status);
		break;
	case UHC_EVT_RESUMED:
		LOG_INF("UHC_EVT_RESUMED with status %d", event->status);
		break;
	case UHC_EVT_RWUP:
		LOG_INF("UHC_EVT_RWUP with status %d", event->status);
		break;
	case UHC_EVT_EP_REQUEST:
		LOG_INF("UHC_EVT_EP_REQUEST with xfer %p", event->xfer);
		break;
	case UHC_EVT_ERROR:
		LOG_INF("UHC_EVT_ERROR with status %d", event->status);
		break;
	default:
		LOG_INF("unknown event received: %d", event->type);
		return -EINVAL;
	}

	return 0;
}

ZTEST(usbh_test, test_device)
{
	struct usb_device *udev;
	int ret;

	ret = uhc_init(uhc_dev, test_uhc_event_cb, NULL);
	zassert_ok(ret, "Failed to initialize USB host driver");

	ret = uhc_enable(uhc_dev);
	zassert_ok(ret, "Failed to enable USB host driver");
}

ZTEST_SUITE(usbh_test, NULL, NULL, NULL, NULL, NULL);
