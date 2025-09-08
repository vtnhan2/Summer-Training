# STM32F4 LED Control with Button FSM

## Overview
This project implements a comprehensive LED control system on STM32F411CEU6 with advanced button detection using Finite State Machine (FSM). The system features debouncing, single/double click detection, and long press functionality.

## Features

### LED Control
- **4 LEDs**: PB13, PB14, PB15, PA10
- **LED 4**: Continuous blinking (10 times per cycle)
- **LEDs 1-3**: Controlled by button interactions

### Button Control (Pin A0)
- **Single Click**: [000] → [001] (LED1 ON)
- **Double Click**: [100] → [010] → [001] → [100] (Cycle through LEDs)
- **Long Press (3s)**: Reset to [000] (All LEDs OFF)
- **Debouncing**: 50ms
- **Interrupt-based**: Immediate response

## Hardware Configuration

### LED Pin Mapping
| LED ID | GPIO Port | GPIO Pin | Description |
|--------|-----------|----------|-------------|
| LED_ID_1 | GPIOB | PIN_13 | LED 1 (PB13) |
| LED_ID_2 | GPIOB | PIN_14 | LED 2 (PB14) |
| LED_ID_3 | GPIOB | PIN_15 | LED 3 (PB15) |
| LED_ID_4 | GPIOA | PIN_10 | LED 4 (PA10) |

### Button Configuration
| Parameter | Value | Description |
|-----------|-------|-------------|
| Button Pin | PA0 | GPIO Pin A0 |
| Pull-up | Enabled | Internal pull-up resistor |
| Interrupt | Falling Edge | Trigger on button press |
| Debounce | 50ms | Noise filtering |
| Long Press | 3000ms | 3-second hold detection |

## FSM (Finite State Machine) Flow

![FSM Flow Diagram](asset/FSM_flow.png)

### FSM States
1. **IDLE**: Waiting for button press
2. **DEBOUNCE**: Filtering noise (50ms)
3. **PRESSED**: Button is pressed, timing duration
4. **WAIT_DOUBLE_CLICK**: Waiting for second click (200ms timeout)

### State Transitions
```
IDLE → DEBOUNCE → PRESSED → WAIT_DOUBLE_CLICK → IDLE
  ↑                                    ↓
  └─────────── (Long Press ≥3s) ───────┘
```

## Button Behavior

### Single Click
- **Condition**: Press and release < 3 seconds
- **Action**: [000] → [001] (Only LED1 ON)
- **Note**: Only works from [000] state

### Double Click
- **Condition**: Two quick presses within 200ms
- **Action**: Cycle through LEDs
  - [000] → [100] → [010] → [001] → [100] → ...
- **Pattern**: LED3 → LED2 → LED1 → LED3 → ...

### Long Press
- **Condition**: Hold button ≥ 3 seconds
- **Action**: Reset to [000] (All LEDs OFF)
- **Trigger**: Immediate (no need to release button)

## Project Architecture

### 1. Application Layer (`main.c`)
- System initialization
- Button and LED initialization
- Main loop with FSM processing
- LED demonstration functions

### 2. Driver Layer
#### LED Driver (`led_driver.h/c`)
- Hardware abstraction for LED control
- Board-agnostic LED operations
- State management

#### Button Driver (`button_driver.h/c`)
- FSM implementation
- Interrupt handling
- Click detection logic
- Event callback system

### 3. Hardware Layer (`board_config.h`)
- GPIO pin configurations
- LED hardware mapping
- Board-specific settings

## Code Structure

### Key Functions

#### Button Driver
```c
// Initialize button with callback
void button_init(GPIO_TypeDef *gpio_port, uint16_t gpio_pin, button_event_callback_t callback);

// Process FSM (call every 10ms)
void button_fsm_process(void);

// Interrupt service routine
void button_isr_handler(void);

// Event handler for LED control
void button_event_handler(button_click_type_t click_type);
```

#### LED Driver
```c
// Initialize all LEDs
led_status_t led_init(void);

// Control LEDs
void led_on(led_id_t led_id);
void led_off(led_id_t led_id);
void led_toggle(led_id_t led_id);
```

## Timing Configuration

| Parameter | Value | Description |
|-----------|-------|-------------|
| Debounce Time | 50ms | Noise filtering |
| Long Press Threshold | 3000ms | 3-second hold detection |
| Double Click Timeout | 200ms | Time between clicks |
| FSM Processing | 10ms | Main loop interval |
| LED Blink Delay | 500ms | LED4 blink timing |

## Usage Example

### Basic Usage
```c
// Initialize system
led_init();
button_init(GPIOA, GPIO_PIN_0, button_event_handler);

// Main loop
while(1) {
    led_demo_basic_operations();  // LED4 blinking
    button_fsm_process();         // Process button FSM
    HAL_Delay(10);               // 10ms delay
}
```

### Button Event Handling
```c
void button_event_handler(button_click_type_t click_type) {
    switch(click_type) {
        case BUTTON_SINGLE_CLICK:
            // [000] → [001]
            break;
        case BUTTON_DOUBLE_CLICK:
            // Cycle through LEDs
            break;
        case BUTTON_LONG_PRESS:
            // Reset to [000]
            break;
    }
}
```

## Build and Flash

1. **Open Project**: STM32CubeIDE
2. **Build**: Ctrl+B
3. **Flash**: Ctrl+F11
4. **Debug**: F11

## Hardware Requirements

- STM32F411CEU6 microcontroller
- 4 LEDs connected to PB13, PB14, PB15, PA10
- 1 Push button connected to PA0 with pull-up resistor
- Power supply (3.3V)

## Troubleshooting

### Button Not Responding
- Check PA0 connection
- Verify pull-up resistor
- Check interrupt configuration

### LEDs Not Working
- Verify GPIO pin connections
- Check power supply
- Confirm LED polarity

### Timing Issues
- Adjust timing constants in `button_driver.h`
- Check system clock configuration
- Verify HAL_Delay() accuracy

## Notes

- Project uses HSI clock at 16MHz
- All LEDs are active-high (GPIO_PIN_SET = ON)
- Button is active-low (GPIO_PIN_RESET = pressed)
- FSM processing must be called regularly (every 10ms)
- Interrupt priority is set to 0 (highest)

## Future Enhancements

- Multiple button support
- LED brightness control (PWM)
- Serial communication for debugging
- Configuration via external EEPROM
- Power management features