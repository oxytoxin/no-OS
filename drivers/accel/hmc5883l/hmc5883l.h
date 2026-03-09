/***************************************************************************//**
 *   @file   hmc5883l.h
 *   @brief  Header file of HMC5883L Driver.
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
#ifndef __HMC5883L_H__
#define __HMC5883L_H__

#include "no_os_i2c.h"

/* I2C Operations */
#define HMC5883L_I2C_WRITE_OP	0x3C
#define HMC5883L_I2C_READ_OP	0x3D

/* Register Map */
#define HMC5883L_WRCFGA         0x00
#define HMC5883L_WRCFGB         0x01
#define HMC5883L_MODE           0x02
#define HMC5883L_DATA_X_MSB     0x03
#define HMC5883L_DATA_X_LSB     0x04
#define HMC5883L_DATA_Z_MSB     0x05
#define HMC5883L_DATA_Z_LSB     0x06
#define HMC5883L_DATA_Y_MSB     0x07
#define HMC5883L_DATA_Y_LSB     0x08
#define HMC5883L_REG_STATUS     0x09
#define HMC5883L_REG_IDA        0x10
#define HMC5883L_REG_IDB        0x11
#define HMC5883L_REG_IDC        0x12

/* Register Defaults */
#define HMC5883L_WRCFGA_DEFAULT         0x10
#define HMC5883L_WRCFGB_DEFAULT         0x20
#define HMC5883L_MODE_DEFAULT           0x01

/**
 *  @enum hmc5883l_op_mode
 *  @brief Enum for HMC5883L Operating modes.
 */
enum hmc5883l_op_mode {
	HMC5883L_OP_CONTINUOUS = 0x00,
	HMC5883L_OP_SINGLE = 0x01,
	HMC5883L_OP_IDLE = 0x02
};

/**
 * @enum hmc5883l_status
 * @brief Enum for HMC5883L status.
 */
enum hmc5883l_status {
	HMC5883L_STATUS_READY = 0x01,
	HMC5883L_STATUS_LOCK = 0x02,
};

/**
 * @struct hmc5883l_init_param
 * @brief Structure holding the parameters for HMC5883L device initialization.
 */
struct hmc5883l_init_param {
	/** I2C Initialization structure. */
	struct no_os_i2c_init_param	i2c_init;
};

/**
 * @struct hmc5883l_dev
 * @brief HMC5883L Device structure.
 */
struct hmc5883l_dev {
	/** I2C Descriptor */
	struct no_os_i2c_desc *i2c_desc;

	/** Operating mode */
	enum hmc5883l_op_mode op_mode;
};

/*! Initialize device. */
int hmc5883l_init(struct hmc5883l_dev **device,
		  struct hmc5883l_init_param init_param);

/*! Free resources allocated by hmc5883l_init. */
int hmc5883l_remove(struct hmc5883l_dev *device);

/*! Set operating mode. */
int hmc5883l_set_op_mode(struct hmc5883l_dev *dev, enum hmc5883l_op_mode mode);

/*! Write data to the device. */
int hmc5883l_write(struct hmc5883l_dev *dev, uint8_t reg_addr, uint8_t data,
		   uint16_t size);

/*! Read data from the device. */
int hmc5883l_read(struct hmc5883l_dev *dev, uint8_t *read_data, uint16_t size);

/*! Get raw x,y,z data from the device. */
int hmc5883l_get_raw_xyz(struct hmc5883l_dev *dev, int16_t *x, int16_t *y,
			 int16_t *z);

/*! Read RDY Status from the device */
int hmc5883l_get_rdy_status(struct hmc5883l_dev *dev);

#endif
