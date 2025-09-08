/**
 * @file button.h
 * @version 1.0.0
 * @date 2025-09-09
 * @author Nhan Vo
 * @author
 *
 * @brief Button control header file
 * Control LEDs via button interrupt using FSM (Finite State Machine) for debouncing,
 * click counting, and timing.
 *
 * - Debounce time: 50ms
 * - Rise time >= 300ms detection
 * - Fall time >= 200ms detection for single click, else double-click
 *
 * Designed for STM32 with LEDs connected to PB13, PB14, PB15
 */

#ifndef __BUTTON_H
#define __BUTTON_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include "led_driver.h"

/* Public defines ----------------------------------------------------- */
#define DEBOUNCE_TIME_MS (50)         /*!< Debounce time in milliseconds */
#define RISE_TIME_THRESHOLD_MS (3000) /*!< Rise time threshold for long press */
#define FALL_TIME_THRESHOLD_MS (200)  /*!< Fall time threshold for single/double click */

/* Public enumerate/structure ----------------------------------------- */

/**
 * @brief Button State Enumeration for FSM
 */
typedef enum
{
    BUTTON_STATE_IDLE = 0,         /**< Idle state */
    BUTTON_STATE_DEBOUNCE,         /**< Debounce state */
    BUTTON_STATE_PRESSED,          /**< Button pressed state */
    BUTTON_STATE_WAIT_DOUBLE_CLICK /**< Wait for double click state */
} button_state_t;

/**
 * @brief Click type enumeration
 */
typedef enum
{
    BUTTON_SINGLE_CLICK = 1, /**< Single click detected */
    BUTTON_DOUBLE_CLICK = 2, /**< Double click detected */
    BUTTON_LONG_PRESS = 3    /**< Long press detected (3+ seconds) */
} button_click_type_t;

/**
 * @brief Button Event Callback prototype
 */
typedef void (*button_event_callback_t)(button_click_type_t click_type);

/* Public function prototypes ----------------------------------------- */

/**
 * @brief Initialize button control system
 *
 * @param[in] gpio_port GPIO port of button
 * @param[in] gpio_pin GPIO pin of button
 * @param[in] callback Callback function for button events
 */
void button_init(GPIO_TypeDef *gpio_port, uint16_t gpio_pin, button_event_callback_t callback);

/**
 * @brief Button interrupt service routine handler
 *
 * @attention Call this function from GPIO EXTI interrupt handler
 */
void button_isr_handler(void);

/**
 * @brief Process button FSM (call periodically)
 *
 * @attention Call this every 10ms or suitable interval from SysTick or timer
 */
void button_fsm_process(void);

/**
 * @brief Example button event handler for LED control
 *
 * @param[in] click_type Type of click detected
 */
void button_event_handler(button_click_type_t click_type);

#endif // __BUTTON_H

/* End of file -------------------------------------------------------- */
