/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     32000000



/* Defines for PWM_B9 */
#define PWM_B9_INST                                                        TIMA0
#define PWM_B9_INST_IRQHandler                                  TIMA0_IRQHandler
#define PWM_B9_INST_INT_IRQN                                    (TIMA0_INT_IRQn)
#define PWM_B9_INST_CLK_FREQ                                             8000000
/* GPIO defines for channel 1 */
#define GPIO_PWM_B9_C1_PORT                                                GPIOB
#define GPIO_PWM_B9_C1_PIN                                         DL_GPIO_PIN_9
#define GPIO_PWM_B9_C1_IOMUX                                     (IOMUX_PINCM26)
#define GPIO_PWM_B9_C1_IOMUX_FUNC                    IOMUX_PINCM26_PF_TIMA0_CCP1
#define GPIO_PWM_B9_C1_IDX                                   DL_TIMER_CC_1_INDEX

/* Defines for PWM_A25 */
#define PWM_A25_INST                                                      TIMG12
#define PWM_A25_INST_IRQHandler                                TIMG12_IRQHandler
#define PWM_A25_INST_INT_IRQN                                  (TIMG12_INT_IRQn)
#define PWM_A25_INST_CLK_FREQ                                           32000000
/* GPIO defines for channel 1 */
#define GPIO_PWM_A25_C1_PORT                                               GPIOA
#define GPIO_PWM_A25_C1_PIN                                       DL_GPIO_PIN_25
#define GPIO_PWM_A25_C1_IOMUX                                    (IOMUX_PINCM55)
#define GPIO_PWM_A25_C1_IOMUX_FUNC                  IOMUX_PINCM55_PF_TIMG12_CCP1
#define GPIO_PWM_A25_C1_IDX                                  DL_TIMER_CC_1_INDEX



/* Defines for TIMER_0 */
#define TIMER_0_INST                                                     (TIMA1)
#define TIMER_0_INST_IRQHandler                                 TIMA1_IRQHandler
#define TIMER_0_INST_INT_IRQN                                   (TIMA1_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                         (39999U)
/* Defines for TIMER_1 */
#define TIMER_1_INST                                                     (TIMG0)
#define TIMER_1_INST_IRQHandler                                 TIMG0_IRQHandler
#define TIMER_1_INST_INT_IRQN                                   (TIMG0_INT_IRQn)
#define TIMER_1_INST_LOAD_VALUE                                          (9999U)



/* Defines for UART_0 */
#define UART_0_INST                                                        UART3
#define UART_0_INST_FREQUENCY                                            8000000
#define UART_0_INST_IRQHandler                                  UART3_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART3_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOB
#define GPIO_UART_0_TX_PORT                                                GPIOB
#define GPIO_UART_0_RX_PIN                                         DL_GPIO_PIN_3
#define GPIO_UART_0_TX_PIN                                         DL_GPIO_PIN_2
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM16)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM15)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM16_PF_UART3_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM15_PF_UART3_TX
#define UART_0_BAUD_RATE                                                  (9600)
#define UART_0_IBRD_8_MHZ_9600_BAUD                                         (52)
#define UART_0_FBRD_8_MHZ_9600_BAUD                                          (5)





/* Port definition for Pin Group WulaWula */
#define WulaWula_PORT                                                    (GPIOA)

/* Defines for PIN_2: GPIOA.2 with pinCMx 7 on package pin 42 */
#define WulaWula_PIN_2_PIN                                       (DL_GPIO_PIN_2)
#define WulaWula_PIN_2_IOMUX                                      (IOMUX_PINCM7)
/* Port definition for Pin Group Led */
#define Led_PORT                                                         (GPIOA)

/* Defines for PIN_7: GPIOA.7 with pinCMx 14 on package pin 49 */
#define Led_PIN_7_PIN                                            (DL_GPIO_PIN_7)
#define Led_PIN_7_IOMUX                                          (IOMUX_PINCM14)
/* Port definition for Pin Group OLED */
#define OLED_PORT                                                        (GPIOA)

/* Defines for sck: GPIOA.31 with pinCMx 6 on package pin 39 */
#define OLED_sck_PIN                                            (DL_GPIO_PIN_31)
#define OLED_sck_IOMUX                                            (IOMUX_PINCM6)
/* Defines for sda: GPIOA.28 with pinCMx 3 on package pin 35 */
#define OLED_sda_PIN                                            (DL_GPIO_PIN_28)
#define OLED_sda_IOMUX                                            (IOMUX_PINCM3)
/* Port definition for Pin Group Motor_Left */
#define Motor_Left_PORT                                                  (GPIOA)

/* Defines for PIN_24: GPIOA.24 with pinCMx 54 on package pin 25 */
#define Motor_Left_PIN_24_PIN                                   (DL_GPIO_PIN_24)
#define Motor_Left_PIN_24_IOMUX                                  (IOMUX_PINCM54)
/* Defines for PIN_23: GPIOA.23 with pinCMx 53 on package pin 24 */
#define Motor_Left_PIN_23_PIN                                   (DL_GPIO_PIN_23)
#define Motor_Left_PIN_23_IOMUX                                  (IOMUX_PINCM53)
/* Port definition for Pin Group Encoder */
#define Encoder_PORT                                                     (GPIOA)

/* Defines for L_B: GPIOA.9 with pinCMx 20 on package pin 55 */
#define Encoder_L_B_PIN                                          (DL_GPIO_PIN_9)
#define Encoder_L_B_IOMUX                                        (IOMUX_PINCM20)
/* Defines for L_A: GPIOA.8 with pinCMx 19 on package pin 54 */
// pins affected by this interrupt request:["L_A","R_A"]
#define Encoder_INT_IRQN                                        (GPIOA_INT_IRQn)
#define Encoder_INT_IIDX                        (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define Encoder_L_A_IIDX                                     (DL_GPIO_IIDX_DIO8)
#define Encoder_L_A_PIN                                          (DL_GPIO_PIN_8)
#define Encoder_L_A_IOMUX                                        (IOMUX_PINCM19)
/* Defines for R_B: GPIOA.26 with pinCMx 59 on package pin 30 */
#define Encoder_R_B_PIN                                         (DL_GPIO_PIN_26)
#define Encoder_R_B_IOMUX                                        (IOMUX_PINCM59)
/* Defines for R_A: GPIOA.27 with pinCMx 60 on package pin 31 */
#define Encoder_R_A_IIDX                                    (DL_GPIO_IIDX_DIO27)
#define Encoder_R_A_PIN                                         (DL_GPIO_PIN_27)
#define Encoder_R_A_IOMUX                                        (IOMUX_PINCM60)
/* Port definition for Pin Group Motor_Right */
#define Motor_Right_PORT                                                 (GPIOA)

/* Defines for PIN_21: GPIOA.21 with pinCMx 46 on package pin 17 */
#define Motor_Right_PIN_21_PIN                                  (DL_GPIO_PIN_21)
#define Motor_Right_PIN_21_IOMUX                                 (IOMUX_PINCM46)
/* Defines for PIN_22: GPIOA.22 with pinCMx 47 on package pin 18 */
#define Motor_Right_PIN_22_PIN                                  (DL_GPIO_PIN_22)
#define Motor_Right_PIN_22_IOMUX                                 (IOMUX_PINCM47)
/* Defines for PIN_12: GPIOA.12 with pinCMx 34 on package pin 5 */
#define Grey_Sensor_PIN_12_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_12_PIN                                  (DL_GPIO_PIN_12)
#define Grey_Sensor_PIN_12_IOMUX                                 (IOMUX_PINCM34)
/* Defines for PIN_13: GPIOA.13 with pinCMx 35 on package pin 6 */
#define Grey_Sensor_PIN_13_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_13_PIN                                  (DL_GPIO_PIN_13)
#define Grey_Sensor_PIN_13_IOMUX                                 (IOMUX_PINCM35)
/* Defines for PIN_14: GPIOA.14 with pinCMx 36 on package pin 7 */
#define Grey_Sensor_PIN_14_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_14_PIN                                  (DL_GPIO_PIN_14)
#define Grey_Sensor_PIN_14_IOMUX                                 (IOMUX_PINCM36)
/* Defines for PIN_15: GPIOA.15 with pinCMx 37 on package pin 8 */
#define Grey_Sensor_PIN_15_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_15_PIN                                  (DL_GPIO_PIN_15)
#define Grey_Sensor_PIN_15_IOMUX                                 (IOMUX_PINCM37)
/* Defines for PIN_16: GPIOA.16 with pinCMx 38 on package pin 9 */
#define Grey_Sensor_PIN_16_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_16_PIN                                  (DL_GPIO_PIN_16)
#define Grey_Sensor_PIN_16_IOMUX                                 (IOMUX_PINCM38)
/* Defines for PIN_17: GPIOA.17 with pinCMx 39 on package pin 10 */
#define Grey_Sensor_PIN_17_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_17_PIN                                  (DL_GPIO_PIN_17)
#define Grey_Sensor_PIN_17_IOMUX                                 (IOMUX_PINCM39)
/* Defines for PIN_18: GPIOA.18 with pinCMx 40 on package pin 11 */
#define Grey_Sensor_PIN_18_PORT                                          (GPIOA)
#define Grey_Sensor_PIN_18_PIN                                  (DL_GPIO_PIN_18)
#define Grey_Sensor_PIN_18_IOMUX                                 (IOMUX_PINCM40)
/* Defines for PIN_8: GPIOB.8 with pinCMx 25 on package pin 60 */
#define Grey_Sensor_PIN_8_PORT                                           (GPIOB)
#define Grey_Sensor_PIN_8_PIN                                    (DL_GPIO_PIN_8)
#define Grey_Sensor_PIN_8_IOMUX                                  (IOMUX_PINCM25)
/* Port definition for Pin Group GPIO */
#define GPIO_PORT                                                        (GPIOA)

/* Defines for SCL: GPIOA.1 with pinCMx 2 on package pin 34 */
#define GPIO_SCL_PIN                                             (DL_GPIO_PIN_1)
#define GPIO_SCL_IOMUX                                            (IOMUX_PINCM2)
/* Defines for SDA: GPIOA.0 with pinCMx 1 on package pin 33 */
#define GPIO_SDA_PIN                                             (DL_GPIO_PIN_0)
#define GPIO_SDA_IOMUX                                            (IOMUX_PINCM1)
/* Port definition for Pin Group Key */
#define Key_PORT                                                         (GPIOB)

/* Defines for PIN_19: GPIOB.19 with pinCMx 45 on package pin 16 */
// pins affected by this interrupt request:["PIN_19","PIN_20"]
#define Key_INT_IRQN                                            (GPIOB_INT_IRQn)
#define Key_INT_IIDX                            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define Key_PIN_19_IIDX                                     (DL_GPIO_IIDX_DIO19)
#define Key_PIN_19_PIN                                          (DL_GPIO_PIN_19)
#define Key_PIN_19_IOMUX                                         (IOMUX_PINCM45)
/* Defines for PIN_20: GPIOB.20 with pinCMx 48 on package pin 19 */
#define Key_PIN_20_IIDX                                     (DL_GPIO_IIDX_DIO20)
#define Key_PIN_20_PIN                                          (DL_GPIO_PIN_20)
#define Key_PIN_20_IOMUX                                         (IOMUX_PINCM48)



/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_B9_init(void);
void SYSCFG_DL_PWM_A25_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_TIMER_1_init(void);
void SYSCFG_DL_UART_0_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
