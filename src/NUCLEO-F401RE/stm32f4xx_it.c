/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @date    13/05/2015 09:14:38
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  *
  * COPYRIGHT(c) 2015 STMicroelectronics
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
/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_it.h"
#include "xnucleoihm02a1_interface.h"
#include "example_usart.h"
#include "params.h"

/**
  * @addtogroup MicrosteppingMotor_Example
  * @{
  */

/**
  * @addtogroup STM32F4XX_IT
  * @{
  */

/******************************************************************************/
/*            Cortex-M4 Processor Interruption and Exception Handlers         */ 
/******************************************************************************/

/**
  * @addtogroup STM32F4XX_IT_Exported_Functions
  * @{
  */

/**
* @brief This function handles System tick timer.
*/
void SysTick_Handler(void)
{
  HAL_IncTick();
  HAL_SYSTICK_IRQHandler();
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/
uint8_t StopMsgM1[USARTTEXTSTRINGSIZE] = "M1.HARDSTOP";
uint8_t StopMsgM0[USARTTEXTSTRINGSIZE] = "M0.HARDSTOP";

sL6470_TextCommandBundle L6470_TextCommandBundle[L6470DAISYCHAINSIZE];
/**
* @brief This function handles EXTI Line1 interrupt.
*/
// void EXTI9_5_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_5) != RESET){
//     limSwB2_flag = 1;
//     USART_DecodeTextString(StopMsg);
//   }
// }

// void EXTI4_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_4) != RESET){
//     limSwB1_flag = 1;
//     USART_DecodeTextString(StopMsg);
//   }
// }

// void EXTI3_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_3) != RESET){
//     limSwA2_flag = 1;
//     USART_DecodeTextString(StopMsg);
//   }
// }

void EXTI1_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
}

/**
* @brief This function handles EXTI Line0 interrupt.
*/
void EXTI0_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}


// void EXTI2_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_2) != RESET){
//     limSwA1_flag = 1;
//     USART_DecodeTextString(StopMsg, L6470_TextCommandBundle,
//       (uint8_t*) L6470_DaisyChainSpiTxStruct,
//       (uint8_t*) L6470_DaisyChainSpiRxStruct);
//   }
// }

// void EXTI3_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_3) != RESET){
//     limSwA2_flag = 1;
//     USART_DecodeTextString(StopMsg, L6470_TextCommandBundle,
//       (uint8_t*) L6470_DaisyChainSpiTxStruct,
//       (uint8_t*) L6470_DaisyChainSpiRxStruct);
//   }
// }

// void EXTI4_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_4) != RESET){
//     limSwB1_flag = 1;
//     USART_DecodeTextString(StopMsg, L6470_TextCommandBundle,
//       (uint8_t*) L6470_DaisyChainSpiTxStruct,
//       (uint8_t*) L6470_DaisyChainSpiRxStruct);
//   }
// }

// void EXTI5_IRQHandler(void)
// {
//   if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_3) != RESET){
//     limSwB2_flag = 1;
//     USART_DecodeTextString(StopMsg, L6470_TextCommandBundle,
//       (uint8_t*) L6470_DaisyChainSpiTxStruct,
//       (uint8_t*) L6470_DaisyChainSpiRxStruct);
//   }
// }

/**
* @brief This function handles USART2 global interrupt.
*/
void USART2_IRQHandler(void)
{
  HAL_UART_IRQHandler(&huart2);
  USART_ITCharManager(&huart2);
}

void EXTI9_5_IRQHandler(void)
{
  if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_5) != RESET) {
    limSwA1_flag = 1;
    USART_DecodeTextString(StopMsgM0, L6470_TextCommandBundle,
      (uint8_t*) L6470_DaisyChainSpiTxStruct,
      (uint8_t*) L6470_DaisyChainSpiRxStruct);
  }
  // if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_6) != RESET) {
  //   limSwA2_flag = 1;
  //   USART_DecodeTextString(StopMsg, L6470_TextCommandBundle,
  //     (uint8_t*) L6470_DaisyChainSpiTxStruct,
  //     (uint8_t*) L6470_DaisyChainSpiRxStruct);
  // }
  // if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_7) != RESET) {
  //   limSwB1_flag = 1;
  //   USART_DecodeTextString(StopMsg, L6470_TextCommandBundle,
  //     (uint8_t*) L6470_DaisyChainSpiTxStruct,
  //     (uint8_t*) L6470_DaisyChainSpiRxStruct);
  // }
  if (__HAL_GPIO_EXTI_GET_IT(GPIO_PIN_8) != RESET) {
    limSwB2_flag = 1;
    USART_DecodeTextString(StopMsgM1, L6470_TextCommandBundle,
      (uint8_t*) L6470_DaisyChainSpiTxStruct,
      (uint8_t*) L6470_DaisyChainSpiRxStruct);
  }

}
/**
* @brief This function handles EXTI Line[15:10] interrupts.
*/
void EXTI15_10_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
}

/**
  * @}
  */ /* End of STM32F4XX_IT_Exported_Functions */

/**
  * @}
  */ /* End of STM32F4XX_IT */

/**
  * @}
  */ /* End of MicrosteppingMotor_Example */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
