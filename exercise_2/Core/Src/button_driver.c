/**
 * @file button.c
 * @version 1.0.0
 * @date 2025-09-09
 * @author Nhan Vo
 * @author
 *
 * @brief Button control implementation with FSM and LED control
 * Implements debounce, click detection (single/double) by interrupt and timer.
 * Controls LEDs according to click types as per FSM diagram.
 */

/* Includes ----------------------------------------------------------- */
#include "button_driver.h"
#include "board_config.h"
/* Private variables -------------------------------------------------- */
static GPIO_TypeDef *button_gpio_port = NULL;
static uint16_t button_gpio_pin = 0;
static button_event_callback_t button_event_callback = NULL;

static button_state_t button_state = BUTTON_STATE_IDLE;
static uint32_t debounce_timer = 0;
static uint32_t press_time = 0;
static uint32_t release_time = 0;
static uint8_t click_count = 0;

/* Private macros ----------------------------------------------------- */
#define GET_TICK() HAL_GetTick()

/* Function definitions ----------------------------------------------- */

void button_init(GPIO_TypeDef *gpio_port, uint16_t gpio_pin, button_event_callback_t callback)
{
    button_gpio_port = gpio_port;
    button_gpio_pin = gpio_pin;
    button_event_callback = callback;
    button_state = BUTTON_STATE_IDLE;
    debounce_timer = 0;
    press_time = 0;
    release_time = 0;
    click_count = 0;
}

void button_isr_handler(void)
{
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(button_gpio_port, button_gpio_pin);
    uint32_t current_time = GET_TICK();

    switch (button_state)
    {
    case BUTTON_STATE_IDLE:
        // Button pressed (falling edge) triggers debounce
        if (pin_state == GPIO_PIN_RESET) // pressed low (pull-up resistor)
        {
            button_state = BUTTON_STATE_DEBOUNCE;
            debounce_timer = current_time;
        }
        break;

    case BUTTON_STATE_WAIT_DOUBLE_CLICK:
        // Wait for second press (falling edge)
        if (pin_state == GPIO_PIN_RESET)
        {
            button_state = BUTTON_STATE_DEBOUNCE;
            debounce_timer = current_time;
        }
        break;

    default:
        // Ignore in other states
        break;
    }
}

void button_fsm_process(void)
{
    uint32_t current_time = GET_TICK();

    switch (button_state)
    {
    case BUTTON_STATE_DEBOUNCE:
        if ((current_time - debounce_timer) >= DEBOUNCE_TIME_MS)
        {
            // Check if still pressed
            if (HAL_GPIO_ReadPin(button_gpio_port, button_gpio_pin) == GPIO_PIN_RESET)
            {
                button_state = BUTTON_STATE_PRESSED;
                press_time = current_time;
            }
            else
            {
                button_state = BUTTON_STATE_IDLE; // false trigger
            }
        }
        break;

    case BUTTON_STATE_PRESSED:
        // Check if still pressed
        if (HAL_GPIO_ReadPin(button_gpio_port, button_gpio_pin) == GPIO_PIN_RESET)
        {
            // Still pressed, check for long press
            uint32_t press_duration = current_time - press_time;

            // Check if pressed >= 300ms (3 seconds)
            if (press_duration >= RISE_TIME_THRESHOLD_MS)
            {
                // Long press detected (Hold 3s), reset click count
                click_count = 0;
                button_state = BUTTON_STATE_IDLE;
                // Trigger long press callback immediately
                if (button_event_callback != NULL)
                {
                    button_event_callback(BUTTON_LONG_PRESS);
                }
            }
        }
        else
        {
            // Button released, check press duration
            release_time = current_time;
            uint32_t press_duration = release_time - press_time;

            // Check rise_time >= 300ms
            if (press_duration >= RISE_TIME_THRESHOLD_MS)
            {
                // Long press detected (Hold 3s), reset click count
                click_count = 0;
                button_state = BUTTON_STATE_IDLE;
                // Trigger long press callback
                if (button_event_callback != NULL)
                {
                    button_event_callback(BUTTON_LONG_PRESS);
                }
            }
            else
            {
                // Short press, count click and wait double click timeout
                click_count++;
                button_state = BUTTON_STATE_WAIT_DOUBLE_CLICK;
                debounce_timer = current_time;
            }
        }
        break;

    case BUTTON_STATE_WAIT_DOUBLE_CLICK:
        // If exceeded fall_time threshold, determine single or double click
        if ((current_time - debounce_timer) >= FALL_TIME_THRESHOLD_MS)
        {
            if (click_count == 1)
            {
                if (button_event_callback != NULL)
                {
                    button_event_callback(BUTTON_SINGLE_CLICK);
                }
            }
            else if (click_count >= 2)
            {
                if (button_event_callback != NULL)
                {
                    button_event_callback(BUTTON_DOUBLE_CLICK);
                }
            }
            click_count = 0;
            button_state = BUTTON_STATE_IDLE;
        }
        break;

    case BUTTON_STATE_IDLE:
    default:
        // Nothing to do
        break;
    }
}

void button_event_handler(button_click_type_t click_type)
{
    static uint8_t led_state = 0; // LED state: bit pattern [PB15 PB14 PB13]

    switch (click_type)
    {
    case BUTTON_SINGLE_CLICK:
    {
        // Single click: [000] -> [001] (only LED1 on)
        if (led_state == 0)
        {
            led_state = 1; // 000 -> 001 (PB13 ON)
        }
        break;
    }

    case BUTTON_DOUBLE_CLICK:
    {
        // Double click: [100] -> [010] -> [001] -> [100]
        // led_state: 4=[100], 2=[010], 1=[001]
        switch (led_state)
        {
        case 4:
            led_state = 2;
            break; // [100] -> [010] (PB15 off, PB14 on)
        case 2:
            led_state = 1;
            break; // [010] -> [001] (PB14 off, PB13 on)
        case 1:
            led_state = 4;
            break; // [001] -> [100] (PB13 off, PB15 on)
        default:
            led_state = 4; // Default to [100] if in [000] state
        }
        break;
    }

    case BUTTON_LONG_PRESS:
    {
        // Long press: Reset to [000] (all LEDs off)
        led_state = 0;
        break;
    }
    }

    // Update LEDs according to led_state bits
    // led_state bit mapping: [PB15 PB14 PB13] = [bit2 bit1 bit0]
    led_off(LED_ID_1); // PB13 (bit 0)
    led_off(LED_ID_2); // PB14 (bit 1)
    led_off(LED_ID_3); // PB15 (bit 2)

    if (led_state & 0x01)
        led_on(LED_ID_1); // PB13 (bit 0) = [001]
    if (led_state & 0x02)
        led_on(LED_ID_2); // PB14 (bit 1) = [010]
    if (led_state & 0x04)
        led_on(LED_ID_3); // PB15 (bit 2) = [100]
}

/* End of file -------------------------------------------------------- */
