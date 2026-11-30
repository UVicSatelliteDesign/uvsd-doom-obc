/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file          : freertos.c
  * @brief        : Code for freertos applications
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "semphr.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

SemaphoreHandle_t sdMutex = NULL;

/* USER CODE END Variables */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

int task_communication_center(void)
{

  for(;;){
    
  }
}

int lock_sd_card(void)
{
  // Mutex is not initalized yet
  if(sdMutex == NULL){
    return 0;
  }

  // Waits until the SD card is available
  if(xSemaphoreTake(sdMutex, portMAX_DELAY) == pdTRUE){
    return 1;
  }

  // Mutex is in use at the moment
  return 0;
}


int unlock_sd_card(void)
{
  if(sdMutex != NULL){
    // Unlock the SD card for other tasks to use
    if(xSemaphoreGive(sdMutex) == pdTRUE){
      return 1;
    }
  }

  return 0;
}


/* USER CODE END Application */

