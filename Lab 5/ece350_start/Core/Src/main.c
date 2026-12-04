/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "main.h"
#include <stdio.h> //You are permitted to use this library, but currently only printf is implemented. Anything else is up to you!
#include "kernel.h"

/**
  * @brief  The application entry point.
  * @retval int
  */

void jumpAssembly(void* fcn)
{
	__asm("MOV PC, R0");
}

typedef struct {
  uint32_t a;
  uint32_t b;
} st_args;

st_args printer_args = {0xBA5EBA11, 241}; // global so it outlives main's stack frame
volatile uint32_t counter = 0;

// Never yields, so the OS pre-empts it when its time-slice ends
void count_forever(void* args)
{
  while (1)
  {
    counter++;
  }
}

// Only this thread calls printf, so the output does not interleave
void print_and_yield(void* args)
{
  st_args values = *(st_args*)args;
  while (1)
  {
    printf("a = 0x%lx, b = %lu, counter = %lu\r\n", values.a, values.b, counter);
    osYield();
  }
}

void print_success(void)
{
	__asm("SVC #17");
}

void print_a(void)
{
	__asm("SVC #1");
}

void print_b(void)
{
	__asm("SVC #2");
}


int main(void)
{

  /* MCU Configuration: Don't change this or the whole chip won't work!*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  /* MCU Configuration is now complete. Start writing your code below this line */

//  jumpAssembly((void*)print_continuously);
  print_success();
  print_a();
  print_b();

  // uint32_t* MSP_INIT_VAL = *(uint32_t**)0x0;
  // stackptr = (uint32_t*)((uint32_t)MSP_INIT_VAL - 0x400);

  // *(--stackptr) = 1 << 24;
  // *(--stackptr) = (uint32_t)print_continuously;
  // for (int i = 0; i<14; i++)
  // {
	//   *(--stackptr) = 0xA;
  // }

  // __asm("SVC #3");

  osKernelInitialize();
  osCreateThread(print_and_yield, &printer_args);
  osCreateThreadWithDeadline(count_forever, NULL, 10); // time-slice is in milliseconds
  osKernelStart();
  

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
//	  printf("Hello, world!\r\n");

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

