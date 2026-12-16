/*
 * MS5611 pressure and temperature sensor driver (I2C bus)
 *
 * Copyright (c) Tomasz Duszynski <tduszyns@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * 7-bit I2C slave addresses:
 *
 * 0x77 (CSB pin low)
 * 0x76 (CSB pin high)
 *
 */

#define pr_fmt(fmt)         "ms5611:" fmt
#define USE_SMBUS       1
#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/module.h>

#include "ms5611.h"

static int ms5611_i2c_reset(struct device *dev)
{
	struct ms5611_state *st = iio_priv(dev_to_iio_dev(dev));

#if USE_SMBUS
	return i2c_smbus_write_byte(st->client, MS5611_RESET);
#else
    char buf = MS5611_RESET;
    return i2c_master_send(st->client, &buf, 1);
#endif
}

static int ms5611_i2c_read_prom_word(struct device *dev, int index, u16 *word)
{
	int ret;
	struct ms5611_state *st = iio_priv(dev_to_iio_dev(dev));

#if USE_SMBUS
	ret = i2c_smbus_read_word_swapped(st->client,
			MS5611_READ_PROM_WORD + (index << 1));
#else
    uint8_t u8_data = MS5611_READ_PROM_WORD + (index << 1);
    if(i2c_master_send(st->client, &u8_data, 1) != 1)
    {
        pr_err("write rom [%x] failed!\n", u8_data);
        return -1;
    }
    if(i2c_master_recv(st->client, (char *)&ret, 2) != 2)
    {
        pr_err("read rom [%x] failed!\n", u8_data);
        return -1;
    }
#endif
	if (ret < 0)
		return ret;

	*word = ret;
    //pr_info("get rom = %x\n", *word);

	return 0;
}

static int ms5611_i2c_read_adc(struct ms5611_state *st, s32 *val)
{
	u8 buf[3];
#if USE_SMBUS
	int ret;
	ret = i2c_smbus_read_i2c_block_data(st->client, MS5611_READ_ADC,
					    3, buf);
	if (ret < 0)
		return ret;
#else
    uint8_t u8_data = MS5611_READ_ADC;
    if(i2c_master_send(st->client, &u8_data, 1) != 1)
    {
        pr_err("write adc [%x] failed!\n", u8_data);
        return -1;
    }
    if(i2c_master_recv(st->client, buf, 3) != 3)
    {
        pr_err("read adc [%x] failed!\n", u8_data);
        return -1;
    }

#endif

	*val = (buf[0] << 16) | (buf[1] << 8) | buf[2];
    //pr_info("get adc val = %x\n", *val);

	return 0;
}

static int ms5611_i2c_read_adc_temp_and_pressure(struct device *dev,
						 s32 *temp, s32 *pressure)
{
	int ret;
	struct ms5611_state *st = iio_priv(dev_to_iio_dev(dev));

#if USE_SMBUS
	ret = i2c_smbus_write_byte(st->client, MS5611_START_TEMP_CONV);
#else
    char buf = MS5611_START_TEMP_CONV;
    ret = i2c_master_send(st->client, &buf, 1);
#endif
	if (ret < 0)
		return ret;

	usleep_range(MS5611_CONV_TIME_MIN, MS5611_CONV_TIME_MAX);

	ret = ms5611_i2c_read_adc(st, temp);
	if (ret < 0)
		return ret;

#if USE_SMBUS
	ret = i2c_smbus_write_byte(st->client, MS5611_START_PRESSURE_CONV);
#else
    buf = MS5611_START_PRESSURE_CONV;
    ret = i2c_master_send(st->client, &buf, 1);
#endif
	if (ret < 0)
		return ret;

	usleep_range(MS5611_CONV_TIME_MIN, MS5611_CONV_TIME_MAX);

	return ms5611_i2c_read_adc(st, pressure);
}

static int ms5611_i2c_probe(struct i2c_client *client,
			    const struct i2c_device_id *id)
{
	struct ms5611_state *st;
	struct iio_dev *indio_dev;

    pr_info("<----------------- probe ----------------->\n");

	if (!i2c_check_functionality(client->adapter,
				     I2C_FUNC_SMBUS_WRITE_BYTE |
				     I2C_FUNC_SMBUS_READ_WORD_DATA |
				     I2C_FUNC_SMBUS_READ_I2C_BLOCK))
		return -ENODEV;

	indio_dev = devm_iio_device_alloc(&client->dev, sizeof(*st));
	if (!indio_dev)
		return -ENOMEM;

	st = iio_priv(indio_dev);
	st->reset = ms5611_i2c_reset;
	st->read_prom_word = ms5611_i2c_read_prom_word;
	st->read_adc_temp_and_pressure = ms5611_i2c_read_adc_temp_and_pressure;
	st->client = client;

    pr_info("get device [%s] -> flags = %x, address = %x\n", client->name,client->flags, client->addr);

	return ms5611_probe(indio_dev, &client->dev, id->driver_data);
}

static const struct i2c_device_id ms5611_id[] = {
	{ "ms5611", MS5611 },
	{ "ms5607", MS5607 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, ms5611_id);

static struct i2c_driver ms5611_driver = {
	.driver = {
		.name = "ms5611",
	},
	.id_table = ms5611_id,
	.probe = ms5611_i2c_probe,
};
module_i2c_driver(ms5611_driver);

MODULE_AUTHOR("Tomasz Duszynski <tduszyns@gmail.com>");
MODULE_DESCRIPTION("MS5611 i2c driver");
MODULE_LICENSE("GPL v2");
