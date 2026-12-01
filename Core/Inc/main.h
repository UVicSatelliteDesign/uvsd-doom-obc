/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void handle_telemetry(void *vpParameters);
void handle_command(void *vpParameters);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TEMP_SENSOR_Pin GPIO_PIN_2
#define TEMP_SENSOR_GPIO_Port GPIOC
#define LED_GREEN_Pin GPIO_PIN_0
#define LED_GREEN_GPIO_Port GPIOB
#define TTC_TX_WD_Pin GPIO_PIN_2
#define TTC_TX_WD_GPIO_Port GPIOB
#define TTC_UART_RX_Pin GPIO_PIN_7
#define TTC_UART_RX_GPIO_Port GPIOE
#define TTC_UART_TX_Pin GPIO_PIN_8
#define TTC_UART_TX_GPIO_Port GPIOE
#define TTC_UART_RTS_Pin GPIO_PIN_9
#define TTC_UART_RTS_GPIO_Port GPIOE
#define TTC_UART_CTS_Pin GPIO_PIN_10
#define TTC_UART_CTS_GPIO_Port GPIOE
#define PAY_SPI_NSS_Pin GPIO_PIN_11
#define PAY_SPI_NSS_GPIO_Port GPIOE
#define PAY_SPI_SCK_Pin GPIO_PIN_12
#define PAY_SPI_SCK_GPIO_Port GPIOE
#define PAY_SPI_MISO_Pin GPIO_PIN_13
#define PAY_SPI_MISO_GPIO_Port GPIOE
#define PAY_SPI_MOSI_Pin GPIO_PIN_14
#define PAY_SPI_MOSI_GPIO_Port GPIOE
#define BMS_I2C_SCL_Pin GPIO_PIN_10
#define BMS_I2C_SCL_GPIO_Port GPIOB
#define BMS_I2C_SDA_Pin GPIO_PIN_11
#define BMS_I2C_SDA_GPIO_Port GPIOB
#define LED_RED_Pin GPIO_PIN_14
#define LED_RED_GPIO_Port GPIOB
#define SENSOR_I2C_SCL_Pin GPIO_PIN_12
#define SENSOR_I2C_SCL_GPIO_Port GPIOD
#define SENSOR_I2C_SDA_Pin GPIO_PIN_13
#define SENSOR_I2C_SDA_GPIO_Port GPIOD
#define Detect_SDIO_Pin GPIO_PIN_7
#define Detect_SDIO_GPIO_Port GPIOC
#define PARA_BRN_1_Pin GPIO_PIN_11
#define PARA_BRN_1_GPIO_Port GPIOA
#define ANT_BRN_Pin GPIO_PIN_12
#define ANT_BRN_GPIO_Port GPIOA
#define JTAG_JTMSSWDIO_Pin GPIO_PIN_13
#define JTAG_JTMSSWDIO_GPIO_Port GPIOA
#define JTAG_JTCKSWCLK_Pin GPIO_PIN_14
#define JTAG_JTCKSWCLK_GPIO_Port GPIOA
#define JTAG_JTDI_Pin GPIO_PIN_15
#define JTAG_JTDI_GPIO_Port GPIOA
#define DEPLOY_SW_1_Pin GPIO_PIN_3
#define DEPLOY_SW_1_GPIO_Port GPIOD
#define DEPLOY_SW_2_Pin GPIO_PIN_4
#define DEPLOY_SW_2_GPIO_Port GPIOD
#define PAY_ENABLE_Pin GPIO_PIN_5
#define PAY_ENABLE_GPIO_Port GPIOD
#define PAY_DATA_READY_Pin GPIO_PIN_6
#define PAY_DATA_READY_GPIO_Port GPIOD
#define JTAG_JTDOSWO_Pin GPIO_PIN_3
#define JTAG_JTDOSWO_GPIO_Port GPIOB
#define JTAG_NJTRST_Pin GPIO_PIN_4
#define JTAG_NJTRST_GPIO_Port GPIOB
#define LED_YELLOW_Pin GPIO_PIN_1
#define LED_YELLOW_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
