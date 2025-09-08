/**
 * @file led_driver.h
 * @version 1.0.0
 * @date 2025-08-22
 * @author Nhan Vo
 * @author
 *
 * @brief LED Driver for STM32F4 - Hardware Abstraction Layer
 * Provides high-level LED control functions with automatic
 * active-high/active-low detection based on board configuration.
 *
 * @note This driver automatically handles different LED logic levels
 * by reading board-specific configuration from board_config.h
 *
 * @example main.c
 * Basic LED control example
 */

/* Define to prevent recursive inclusion ------------------------------ */
#ifndef __LED_DRIVER_H
#define __LED_DRIVER_H

/* Includes ----------------------------------------------------------- */
#include "stm32f4xx_hal.h"
#include "board_config.h"

/* Public defines ----------------------------------------------------- */
#define LED_MAX_COUNT (4)    /*!< Maximum number of LEDs supported */
#define LED_INIT_SUCCESS (0) /*!< LED initialization success code */
#define LED_INIT_ERROR (1)   /*!< LED initialization error code */

/* Public enumerate/structure ----------------------------------------- */

/**
 * @brief LED state enumeration
 */
typedef enum
{
  LED_STATE_OFF = 0, /**< LED is turned off */
  LED_STATE_ON = 1   /**< LED is turned on */
} led_state_t;

/**
 * @brief LED driver status enumeration
 */
typedef enum
{
  LED_STATUS_OK = 0,   /**< Operation completed successfully */
  LED_STATUS_ERROR = 1 /**< Operation failed */
} led_status_t;

/* Public macros ------------------------------------------------------ */

/**
 * @brief Check if LED ID is valid
 *
 * @param[in] led_id LED identifier to validate
 *
 * @return
 * - 1: Valid LED ID
 * - 0: Invalid LED ID
 */
#define LED_IS_VALID_ID(led_id) ((led_id) < LED_ID_MAX)

/* Public variables --------------------------------------------------- */

/* Public function prototypes ----------------------------------------- */

/**
 * @brief Initialize all LEDs according to board configuration
 *
 * @attention This function must be called before any other LED operations
 * All LEDs will be turned OFF after initialization
 *
 * @return
 * - LED_INIT_SUCCESS: Initialization successful
 * - LED_INIT_ERROR: Initialization failed
 */
led_status_t led_init(void);

/**
 * @brief Turn LED ON - automatically handles active high/low logic
 *
 * @param[in] led_id LED identifier (LED_ID_1, LED_ID_2, LED_ID_3, LED_ID_4)
 *
 * @attention LED must be initialized before calling this function
 *
 * @return
 * - LED_STATUS_OK: LED turned on successfully
 * - LED_STATUS_ERROR: Invalid LED ID or operation failed
 */
led_status_t led_on(led_id_t led_id);

/**
 * @brief Turn LED OFF - automatically handles active high/low logic
 *
 * @param[in] led_id LED identifier (LED_ID_1, LED_ID_2, LED_ID_3, LED_ID_4)
 *
 * @attention LED must be initialized before calling this function
 *
 * @return
 * - LED_STATUS_OK: LED turned off successfully
 * - LED_STATUS_ERROR: Invalid LED ID or operation failed
 */
led_status_t led_off(led_id_t led_id);

/**
 * @brief Toggle LED state
 *
 * @param[in] led_id LED identifier (LED_ID_1, LED_ID_2, LED_ID_3, LED_ID_4)
 *
 * @attention LED must be initialized before calling this function
 *
 * @return
 * - LED_STATUS_OK: LED toggled successfully
 * - LED_STATUS_ERROR: Invalid LED ID or operation failed
 */
led_status_t led_toggle(led_id_t led_id);

/**
 * @brief Get current LED state
 *
 * @param[in] led_id LED identifier (LED_ID_1, LED_ID_2, LED_ID_3, LED_ID_4)
 * @param[out] p_state Pointer to store current LED state
 *
 * @attention LED must be initialized before calling this function
 * p_state pointer must be valid
 *
 * @return
 * - LED_STATUS_OK: State retrieved successfully
 * - LED_STATUS_ERROR: Invalid LED ID or null pointer
 */
led_status_t led_get_state(led_id_t led_id, led_state_t *p_state);

#endif // __LED_DRIVER_H

/* End of file -------------------------------------------------------- */
