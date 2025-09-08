/**
 * @file board_config.h
 * @version 1.0.0
 * @date 2025-08-22
 * @author Nhan Vo
 * @author
 *
 * @brief Board-specific LED configuration for STM32F4
 * Contains hardware-specific LED pin assignments and logic levels
 *
 * @note Modify this file when porting to different hardware boards
 * Each LED configuration specifies GPIO port, pin, and active logic level
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __BOARD_CONFIG_H
#define __BOARD_CONFIG_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"

/* Public defines ----------------------------------------------------- */
#define BOARD_LED_COUNT (4) /*!< Number of LEDs available on this board */

/* Public enumerate/structure ----------------------------------------- */

/**
 * @brief LED identifier enumeration
 */
typedef enum
{
  LED_ID_1 = 0, /**< LED 1 identifier */
  LED_ID_2 = 1, /**< LED 2 identifier */
  LED_ID_3 = 2, /**< LED 3 identifier */
  LED_ID_4 = 3, /**< LED 4 identifier */
  LED_ID_MAX    /**< Maximum LED ID boundary */
} led_id_t;

/**
 * @brief LED hardware configuration structure
 */
typedef struct
{
  GPIO_TypeDef *p_gpio_port;  /**< GPIO port pointer (GPIOA, GPIOB, etc.) */
  uint16_t gpio_pin;          /**< GPIO pin number (GPIO_PIN_0, GPIO_PIN_1, etc.) */
  GPIO_PinState active_state; /**< Active logic level (GPIO_PIN_SET or GPIO_PIN_RESET) */
} led_config_t;

/* Public macros ------------------------------------------------------ */

/* Public variables --------------------------------------------------- */

/**
 * @brief Board-specific LED configurations array
 * Index corresponds to led_id_t enumeration values
 *
 * @note LED pin mapping based on main.h definitions:
 * - LED_1: PB13 (led_1_Pin) - Active High
 * - LED_2: PB14 (led_2_Pin) - Active High
 * - LED_3: PB15 (led_3_Pin) - Active High
 * - LED_4: PA10 (led_4_Pin) - Active High
 */
static const led_config_t g_led_configs[BOARD_LED_COUNT] =
    {
        // LED_ID_1: PB13 - LED 1 (active high - LED ON when GPIO = 1)
        {GPIOB, GPIO_PIN_13, GPIO_PIN_SET},
        // LED_ID_3: PB15 - LED 3 (active high - LED ON when GPIO = 1)
        {GPIOB, GPIO_PIN_15, GPIO_PIN_SET},
        // LED_ID_2: PB14 - LED 2 (active high - LED ON when GPIO = 1)
        {GPIOB, GPIO_PIN_14, GPIO_PIN_SET},

        // LED_ID_4: PA10 - LED 4 (active high - LED ON when GPIO = 1)
        {GPIOA, GPIO_PIN_10, GPIO_PIN_SET}};

/* Public function prototypes ----------------------------------------- */

#endif // __BOARD_CONFIG_H

/* End of file -------------------------------------------------------- */
