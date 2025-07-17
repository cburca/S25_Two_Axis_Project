/**
  ******************************************************************************
  * File Name          : main.c
  * Date               : 09/10/2014 11:13:03
  * Description        : Main program body
  ******************************************************************************
  *
  * COPYRIGHT(c) 2014 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

//test git

#include <string.h>
#include "example.h"
#include "example_usart.h"
#include "stm32f4xx_nucleo.h"
#include "params.h"
#include "xnucleoihm02a1.h"

/**
  * @defgroup   MotionControl
  * @{
  */

/**
  * @addtogroup BSP
  * @{
  */

/**
  * @}
  */ /* End of BSP */

/**
  * @addtogroup MicrosteppingMotor_Example
  * @{
  */

/**
  * @defgroup   ExampleTypes
  * @{
  */

// #define MICROSTEPPING_MOTOR_EXAMPLE        //!< Uncomment to performe the standalone example
#define MICROSTEPPING_MOTOR_USART_EXAMPLE  //!< Uncomment to performe the USART example
#if ((defined (MICROSTEPPING_MOTOR_EXAMPLE)) && (defined (MICROSTEPPING_MOTOR_USART_EXAMPLE)))
  #error "Please select an option only!"
#elif ((!defined (MICROSTEPPING_MOTOR_EXAMPLE)) && (!defined (MICROSTEPPING_MOTOR_USART_EXAMPLE)))
  #error "Please select an option!"
#endif
#if (defined (MICROSTEPPING_MOTOR_USART_EXAMPLE) && (!defined (NUCLEO_USE_USART)))
  #error "Please define "NUCLEO_USE_USART" in "stm32fxxx_x-nucleo-ihm02a1.h"!"
#endif

/**
  * @}
  */ /* End of ExampleTypes */

/**
  * @brief The FW main module
  */
// M0.RUN.FWD.2000
// M1.RUN.FWD.2000

int main(void)
{
  /* NUCLEO board initialization */
  NUCLEO_Board_Init();
  
  /* X-NUCLEO-IHM02A1 initialization */
  BSP_Init();

  MX_ADC1_Init(); 

  // GPIO_InitTypeDef Limit_Switch_A1 = {0};
  // Limit_Switch_A1.Pin = GPIO_PIN_9; //Change X to your pin
  // Limit_Switch_A1.Mode = GPIO_MODE_IT_FALLING; //External Interrupt Mode with Rising edge trigger detection
  // Limit_Switch_A1.Pull = GPIO_PULLDOWN; //No internal pullup/down for output
  // Limit_Switch_A1.Speed = GPIO_SPEED_FREQ_LOW;
  // HAL_GPIO_Init(GPIOA, &Limit_Switch_A1);

  GPIO_InitTypeDef Limit_Switch_A1 = {0};
  Limit_Switch_A1.Pin = GPIO_PIN_9; //Change X to your pin
  Limit_Switch_A1.Mode = GPIO_MODE_INPUT;
  Limit_Switch_A1.Pull = GPIO_PULLDOWN; //No internal pullup/down for output
  Limit_Switch_A1.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &Limit_Switch_A1);

  // GPIO_InitTypeDef Limit_Switch_A2 = {0};
  // Limit_Switch_A2.Pin = GPIO_PIN_4; //Change X to your pin
  // Limit_Switch_A2.Mode = GPIO_MODE_IT_FALLING; //External Interrupt Mode with Rising edge trigger detection
  // Limit_Switch_A2.Pull = GPIO_PULLDOWN; //No internal pullup/down for output
  // Limit_Switch_A2.Speed = GPIO_SPEED_FREQ_LOW;
  // HAL_GPIO_Init(GPIOB, &Limit_Switch_A2);

  GPIO_InitTypeDef Limit_Switch_B1 = {0};
  Limit_Switch_B1.Pin = GPIO_PIN_10; //Change X to your pin
  Limit_Switch_B1.Mode = GPIO_MODE_INPUT;
  Limit_Switch_B1.Pull = GPIO_PULLDOWN; //No internal pullup/down for output
  Limit_Switch_B1.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &Limit_Switch_B1);

  // GPIO_InitTypeDef Limit_Switch_B2 = {0};
  // Limit_Switch_B2.Pin = GPIO_PIN_8; //Change X to your pin
  // Limit_Switch_B2.Mode = GPIO_MODE_IT_FALLING; //External Interrupt Mode with Rising edge trigger detection
  // Limit_Switch_B2.Pull = GPIO_PULLDOWN; //No internal pullup/down for output
  // Limit_Switch_B2.Speed = GPIO_SPEED_FREQ_LOW;
  // HAL_GPIO_Init(GPIOA, &Limit_Switch_B2);

  // HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  // HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
  // HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
  // HAL_NVIC_EnableIRQ(EXTI4_IRQn);
  // HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  // HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  uint32_t res = 0;
  char str[20]; 

#ifdef NUCLEO_USE_USART
  /* Transmit the initial message to the PC via UART */
  USART_TxWelcomeMessage();
  	// USART_Transmit(&hurfart2, " X-CUBE-SPN2 v1.0.0\n\r");
#endif
  
#if defined (MICROSTEPPING_MOTOR_EXAMPLE)
  /* Perform a batch commands for X-NUCLEO-IHM02A1 */
  MicrosteppingMotor_Example_01();
  
  /* Infinite loop */
  while (1);
#elif defined (MICROSTEPPING_MOTOR_USART_EXAMPLE)
  /* Fill the L6470_DaisyChainMnemonic structure */
  Fill_L6470_DaisyChainMnemonic();
	
	/*Initialize the motor parameters */
	Motor_Param_Reg_Init();

  //Homing 
  uint8_t homing_x = 1;
  uint8_t homing_y = 1;
  uint8_t running = 0;

  // Looking at B-5
  // Motor1 is x axis, 0 dir goes to +X right, 1 dir goes to -X left. 
  // Motor0 is y axis, 0 dir goes to +Y up, 1 dir goes to -Y down.  

  /* Infinite loop */
  while (1)
  {

    // L6470_Move(1, 0, 2000);
    // L6470_HardStop(1);
    GPIO_PinState a1_readin = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9);
    GPIO_PinState b1_readin = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_10);
    if (running == 0) {
      if (homing_x == 1) {
        L6470_Run(1, 0, 20000);
        if (a1_readin == GPIO_PIN_RESET) {
          L6470_HardStop(1);
          L6470_Move(1, 1, 15000);
          homing_x = 0;
        }
      }
      if (homing_y == 1) {
        L6470_Run(0, 1, 1000);
        if (b1_readin == GPIO_PIN_RESET) {
          L6470_HardStop(0);
          L6470_Move(0, 0, 200);
          homing_y = 0;
        }
      }
      if (homing_y == 0 && homing_x == 0) {
        running = 1;
      }
    }
    else {
      HAL_ADC_Start(&hadc1);
      HAL_ADC_PollForConversion(&hadc1, 20);
      res = HAL_ADC_GetValue(&hadc1);
      res = res * -100;
      sprintf(str, "ADC: %d \n", res);
      USART_Transmit(&huart2, str);
      L6470_GoTo(1, res);

      // if (a1_readin == GPIO_PIN_RESET) {
      //   L6470_HardStop(1);
      //   L6470_Move(1, 0, 1000);
      // }

    }
    /* Check if any Application Command for L6470 has been entered by USART */
    // USART_CheckAppCmd();
    // HAL_ADC_Start(&hadc1);
    // HAL_ADC_PollForConversion(&hadc1, 20);
    // res = HAL_ADC_GetValue(&hadc1);
    // res = res * 100;
    // sprintf(str, "ADC: %d \n", res);
    // USART_Transmit(&huart2, str);

    // L6470_GoTo(1, res);


  }
#endif
}

#ifdef USE_FULL_ASSERT

/**
   * @brief Reports the name of the source file and the source line number
   * where the assert_param error has occurred.
   * @param file: pointer to the source file name
   * @param line: assert_param error line source number
   * @retval None
   */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
    ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */

}

#endif

/**
  * @}
  */ /* End of MicrosteppingMotor_Example */

/**
  * @}
  */ /* End of MotionControl */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
