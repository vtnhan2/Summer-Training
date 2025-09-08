/**
 * @file led_driver.c
 * @version 1.0.0
 * @date 2025-08-22
 * @author Nhan Vo
 * @author
 *
 * @brief LED Driver implementation for STM32F4
 *        Provides hardware-independent LED control with automatic
 *        active-high/active-low logic handling
 *
 * @note This implementation uses STM32 HAL library for GPIO operations
 */

/* Includes ----------------------------------------------------------- */
#include "led_driver.h"
#include "board_config.h"
/* Private defines ---------------------------------------------------- */
#define GPIO_SPEED_DEFAULT (GPIO_SPEED_FREQ_LOW) /*!< Default GPIO speed setting */
#define GPIO_MODE_DEFAULT (GPIO_MODE_OUTPUT_PP)  /*!< Default GPIO mode setting */
#define GPIO_PULL_DEFAULT (GPIO_NOPULL)          /*!< Default GPIO pull setting */

/* Private enumerate/structure ---------------------------------------- */

/* Private macros ----------------------------------------------------- */

/**
 * @brief Get inactive state for LED (opposite of active state)
 *
 * @param[in] active_state Active GPIO pin state
 *
 * @return Inactive GPIO pin state
 */
#define GET_INACTIVE_STATE(active_state) \
  ((active_state) == GPIO_PIN_SET ? GPIO_PIN_RESET : GPIO_PIN_SET)
/* Public variables --------------------------------------------------- */

/* Note: LED configurations are now defined in board_config.h */

/* Private variables -------------------------------------------------- */
static uint8_t is_initialized = 0; /**< Initialization flag */
/* Private function prototypes ---------------------------------------- */

/**
 * @brief Enable GPIO clock for specific port
 *
 * @param[in] p_gpio_port GPIO port pointer
 *
 * @return
 * - LED_STATUS_OK: Clock enabled successfully
 * - LED_STATUS_ERROR: Invalid GPIO port
 */
static led_status_t enable_gpio_clock(GPIO_TypeDef *p_gpio_port);

/**
 * @brief Validate LED ID parameter
 *
 * @param[in] led_id LED identifier to validate
 *
 * @return
 * - LED_STATUS_OK: Valid LED ID
 * - LED_STATUS_ERROR: Invalid LED ID
 */
static led_status_t validate_led_id(led_id_t led_id);

/* Function definitions ----------------------------------------------- */
led_status_t led_init(void)
{
  GPIO_InitTypeDef gpio_init_struct = {0};
  led_status_t status = LED_STATUS_OK;

  // Enable GPIO clocks for all LED ports
  for (uint8_t i = 0; i < BOARD_LED_COUNT; i++)
  {
    if (enable_gpio_clock(g_led_configs[i].p_gpio_port) != LED_STATUS_OK)
    {
      status = LED_STATUS_ERROR;
    }
  }

  if (status != LED_STATUS_OK)
  {
    return LED_STATUS_ERROR;
  }

  // Configure all LED pins
  for (uint8_t i = 0; i < BOARD_LED_COUNT; i++)
  {
    gpio_init_struct.Pin = g_led_configs[i].gpio_pin;
    gpio_init_struct.Mode = GPIO_MODE_DEFAULT;
    gpio_init_struct.Pull = GPIO_PULL_DEFAULT;
    gpio_init_struct.Speed = GPIO_SPEED_DEFAULT;

    HAL_GPIO_Init(g_led_configs[i].p_gpio_port, &gpio_init_struct);

    // Turn off LED by default
    led_off((led_id_t)i);
  }

  is_initialized = 1;
  return LED_STATUS_OK;
}

led_status_t led_on(led_id_t led_id)
{
  if (!is_initialized)
  {
    return LED_STATUS_ERROR;
  }

  if (validate_led_id(led_id) != LED_STATUS_OK)
  {
    return LED_STATUS_ERROR;
  }

  // Write active state to turn LED ON
  HAL_GPIO_WritePin(g_led_configs[led_id].p_gpio_port,
                    g_led_configs[led_id].gpio_pin,
                    g_led_configs[led_id].active_state);

  return LED_STATUS_OK;
}

led_status_t led_off(led_id_t led_id)
{
  GPIO_PinState inactive_state;

  if (!is_initialized)
  {
    return LED_STATUS_ERROR;
  }

  if (validate_led_id(led_id) != LED_STATUS_OK)
  {
    return LED_STATUS_ERROR;
  }

  // Write inactive state to turn LED OFF
  inactive_state = GET_INACTIVE_STATE(g_led_configs[led_id].active_state);

  HAL_GPIO_WritePin(g_led_configs[led_id].p_gpio_port,
                    g_led_configs[led_id].gpio_pin,
                    inactive_state);

  return LED_STATUS_OK;
}

led_status_t led_toggle(led_id_t led_id)
{
  if (!is_initialized)
  {
    return LED_STATUS_ERROR;
  }

  if (validate_led_id(led_id) != LED_STATUS_OK)
  {
    return LED_STATUS_ERROR;
  }

  HAL_GPIO_TogglePin(g_led_configs[led_id].p_gpio_port,
                     g_led_configs[led_id].gpio_pin);

  return LED_STATUS_OK;
}

led_status_t led_get_state(led_id_t led_id, led_state_t *p_state)
{
  GPIO_PinState pin_state;

  if (!is_initialized)
  {
    return LED_STATUS_ERROR;
  }

  if ((validate_led_id(led_id) != LED_STATUS_OK) || (p_state == NULL))
  {
    return LED_STATUS_ERROR;
  }

  pin_state = HAL_GPIO_ReadPin(g_led_configs[led_id].p_gpio_port,
                               g_led_configs[led_id].gpio_pin);

  // Return LED_STATE_ON if pin state matches active state
  *p_state = (pin_state == g_led_configs[led_id].active_state) ? LED_STATE_ON : LED_STATE_OFF;

  return LED_STATUS_OK;
}

/* Private definitions ----------------------------------------------- */
static led_status_t enable_gpio_clock(GPIO_TypeDef *p_gpio_port)
{
  if (p_gpio_port == GPIOA)
  {
    __HAL_RCC_GPIOA_CLK_ENABLE();
  }
  else if (p_gpio_port == GPIOB)
  {
    __HAL_RCC_GPIOB_CLK_ENABLE();
  }
  else if (p_gpio_port == GPIOC)
  {
    __HAL_RCC_GPIOC_CLK_ENABLE();
  }
  else if (p_gpio_port == GPIOD)
  {
    __HAL_RCC_GPIOD_CLK_ENABLE();
  }
  else if (p_gpio_port == GPIOE)
  {
    __HAL_RCC_GPIOE_CLK_ENABLE();
  }
  else
  {
    return LED_STATUS_ERROR;
  }

  return LED_STATUS_OK;
}

static led_status_t validate_led_id(led_id_t led_id)
{
  return (led_id < LED_ID_MAX) ? LED_STATUS_OK : LED_STATUS_ERROR;
}

/* End of file -------------------------------------------------------- */
