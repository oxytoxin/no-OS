/***************************************************************************//**
 *   @file   hmc5883l.c
 *   @brief  Implementation of HMC5883L Driver.
 *   @author Mark John Lerry Casero (markjohnlerry.casero@analog.com)
********************************************************************************
 * Copyright 2026(c) Analog Devices, Inc.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * 3. Neither the name of Analog Devices, Inc. nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY ANALOG DEVICES, INC. “AS IS” AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO
 * EVENT SHALL ANALOG DEVICES, INC. BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*******************************************************************************/

#include "stdlib.h"
#include "hmc5883l.h"
#include "no_os_alloc.h"
#include "no_os_error.h"


/***************************************************************************//**
 * @brief Initializes HMC5883L.
 *
 * @param device     - The device structure.
 * @param init_param - The structure that contains the device initial
 * 		       parameters.
 *
 * @return ret    - Result of the initialization procedure- 0 in case of success,
 *                  negative error code otherwise.
*******************************************************************************/
int hmc5883l_init(struct hmc5883l_dev **device,
		  struct hmc5883l_init_param init_param)
{
	struct hmc5883l_dev *dev;
	int32_t ret = 0;

	dev = (struct hmc5883l_dev *) no_os_malloc(sizeof(*dev));
	if (!dev) {
		return -ENOMEM;
	}

	*device = dev;

	ret = no_os_i2c_init(&dev->i2c_desc, &init_param.i2c_init);

	if (ret) {
		goto error_dev;
	}

	ret = hmc5883l_set_op_mode(dev, HMC5883L_MODE_DEFAULT);
	dev->op_mode = HMC5883L_OP_IDLE;

	if (ret) {
		goto error_com;
	}

	return ret;

error_com:
	no_os_i2c_remove(dev->i2c_desc);
	no_os_free(dev);
	return -EPIPE;

error_dev:
	no_os_free(dev);
	return -ENODEV;
}

/**
 * @brief Free the resources allocated by hmc5883l_init.
 *
 * @param device - The device structure.
 * @return ret - The result of the remove procedure.
 */
int hmc5883l_remove(struct hmc5883l_dev *device)
{
	int32_t ret;

	ret = no_os_i2c_remove(device->i2c_desc);

	no_os_free(device);

	return ret;
}

/**
 * @brief Set operating mode.
 *
 * @param dev - The device structure.
 * @param mode - Operating mode to set.
 * @return ret - The result of the operation.
 */
int hmc5883l_set_op_mode(struct hmc5883l_dev *dev, enum hmc5883l_op_mode mode)
{
	int32_t ret;

	ret = hmc5883l_write(dev, HMC5883L_MODE, mode, 1);

	if (!ret)
		dev->op_mode = mode;

	return ret;
}


/**
 * @brief Write data to the device.
 *
 * @param dev - The device structure.
 * @param reg_addr - The register address to write to.
 * @param data - The data to write.
 * @param size - The size of the data to write.
 *
 * @return ret - The result of the write operation.
 */
int hmc5883l_write(struct hmc5883l_dev *dev, uint8_t reg_addr, uint8_t data,
		   uint16_t size)
{
	int ret;

	uint8_t data = HMC5883L_I2C_WRITE_OP << 16 | reg_addr << 8 | data;

	ret = no_os_i2c_write(dev->i2c_desc, &data, size + 2, 1);

	return ret;
}

/**
 * @brief Read data from the device.
 *
 * @param dev - The device structure.
 * @param size - The number of bytes to read.
 * @param read_data - The buffer to store the read data.
 *
 * @return ret - The result of the read operation.
 */
int hmc5883l_read(struct hmc5883l_dev *dev, uint8_t *read_data, uint16_t size)
{
	int ret;

	uint8_t reg_addr = HMC5883L_I2C_READ_OP << 8 | size;

	ret = no_os_i2c_write(dev->i2c_desc, &reg_addr, 2, 0);
	if (ret)
		return ret;
	ret = no_os_i2c_read(dev->i2c_desc, read_data, size, 1);

	return ret;
}

/**
 * @brief Get raw x,y,z data from the device.
 *
 * @param dev - The device structure.
 * @param x - Pointer to store the x-axis data.
 * @param y - Pointer to store the y-axis data.
 * @param z - Pointer to store the z-axis data.
 */
int hmc5883l_get_raw_xyz(struct hmc5883l_dev *dev, int16_t *x, int16_t *y,
			 int16_t *z)
{
	int ret;
	uint8_t read_data[6] = {0};

	if (dev->op_mode == HMC5883L_OP_IDLE) {
		/*! Default operation mode is SINGLE */
		ret = hmc5883l_set_op_mode(dev, HMC5883L_OP_SINGLE);
		if (ret)
			return ret;
	}

	int ret = hmc5883l_read(dev, read_data, 6);

	if (ret)
		return ret;

	if (dev->op_mode == HMC5883L_OP_CONTINUOUS) {

		/*! Point address pointer to first data register. */
		ret = hmc5883l_write(dev, HMC5883L_DATA_X_MSB, 0x00, 1);

		if (ret)
			return ret;
	} else {
		/*! Operation SINGLE automatically returns to IDLE operation. */
		dev->op_mode = HMC5883L_OP_IDLE;
	}

	*x = (int16_t)(read_data[0] << 8 | read_data[1]);
	*y = (int16_t)(read_data[2] << 8 | read_data[3]);
	*z = (int16_t)(read_data[4] << 8 | read_data[5]);

	return ret;
}

/**
 * @brief Read RDY Status from the device.
 *
 * @param dev - The device structure.
 * @return ret - The result of the read operation.
 */
int hmc5883l_get_rdy_status(struct hmc5883l_dev *dev)
{
	uint8_t read_data = 0;

	int ret = hmc5883l_read(dev, &read_data, 1);

	if (ret)
		return ret;

	return read_data & HMC5883L_STATUS_READY;
}