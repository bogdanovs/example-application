#include <zephyr/kernel.h>
#include <zephyr/drivers/sensor.h>
#include <app_version.h>

#include <zephyr/logging/log.h>

#define ATCA_I2C_IFACE
#define ATECC608A

#include "cryptoauthlib.h"

LOG_MODULE_REGISTER(main, CONFIG_APP_LOG_LEVEL);

ATCAIfaceCfg cfg_ateccx08a_i2c_default = {
	.iface_type = ATCA_I2C_IFACE,
	.devtype = ATECC508A,
	.atcai2c.slave_address = 0xC0,
	.atcai2c.bus = 2,
	.atcai2c.baud = 400000,
	//.atcai2c.baud = 100000,
	.wake_delay = 800,
	.rx_retries = 20
};

int main(void)
{
	int ret;
	const struct device *sensor;

	printk("Zephyr Example Application %s\n", APP_VERSION_STRING);

	sensor = DEVICE_DT_GET(DT_NODELABEL(examplesensor0));
	if (!device_is_ready(sensor)) {
		LOG_ERR("Sensor not ready");
		return 0;
	}

	while (1) {
		struct sensor_value val;

		ret = sensor_sample_fetch(sensor);
		if (ret < 0) {
			LOG_ERR("Could not fetch sample (%d)", ret);
			return 0;
		}

		ret = sensor_channel_get(sensor, SENSOR_CHAN_PROX, &val);
		if (ret < 0) {
			LOG_ERR("Could not get sample (%d)", ret);
			return 0;
		}

		printk("Sensor value: %d\n", val.val1);

		k_sleep(K_MSEC(1000));
	}

	return 0;
}

