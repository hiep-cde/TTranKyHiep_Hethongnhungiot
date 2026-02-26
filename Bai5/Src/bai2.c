/*
 * bai2.c
 *
 *
 */
#include <stdint.h>
#include "stm32f401re_gpio.h"
#include "stm32f401re_rcc.h"

/******************************************************************************/
//                         DEFINE
/******************************************************************************/
#define BTN_PRESS               0
#define GPIO_PIN_SET            1
#define GPIO_PIN_RESET          0
#define GPIO_PIN_HIGH           1
#define GPIO_PIN_LOW            0

// Buzzer: PC9, Button B5: PB4
#define BUZZER_GPIO_PORT        GPIOC
#define BUZZER_GPIO_PIN         GPIO_Pin_9
#define BUZZER_CLK              RCC_AHB1Periph_GPIOC

#define BUTTON_GPIO_PORT        GPIOB
#define BUTTON_GPIO_PIN         GPIO_Pin_4
#define BUTTON_CLK              RCC_AHB1Periph_GPIOB

/******************************************************************************/
//                         FUNCTION DECLARATIONS
/******************************************************************************/
void delay(void);
static void buzzer_Init(void);
static void button_Init(void);
static void buzzer_SetStatus(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, uint8_t status);
static uint8_t button_Read(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

/******************************************************************************/
//                                  MAIN
/******************************************************************************/
int main(void) {
    uint8_t toggle = 0;

    buzzer_Init();
    button_Init();

    while (1) {
        if (button_Read(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == BTN_PRESS) {
            delay(); // chống rung
            toggle++;
            while (button_Read(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == BTN_PRESS); // chờ nhả nút
        }

        if (toggle % 2 == 0) {
            buzzer_SetStatus(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN, GPIO_PIN_SET);
        } else {
            buzzer_SetStatus(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN, GPIO_PIN_RESET);
        }
    }

    return 0;
}

/******************************************************************************/
//                          FUNCTION DEFINITIONS
/******************************************************************************/

void delay(void) {
    for (uint32_t i = 0; i < 500000; i++);
}

static void buzzer_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(BUZZER_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BUZZER_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
}

static void button_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(BUTTON_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BUTTON_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;

    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}

static void buzzer_SetStatus(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, uint8_t status) {
    if (status == GPIO_PIN_SET) {
        GPIOx->BSRRL = GPIO_Pin;
    } else {
        GPIOx->BSRRH = GPIO_Pin;
    }
}

static uint8_t button_Read(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin) {
    return ((GPIOx->IDR & GPIO_Pin) != 0) ? 1 : 0;
}
