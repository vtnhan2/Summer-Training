# STM32F4 LED Control with Button FSM

## Overview

This project implements a comprehensive LED control system on STM32F411CEU6 with advanced button detection using Finite State Machine (FSM). The system features a 3-layer architecture with hardware abstraction, debouncing, single/double click detection, and long press functionality.

## Features

### LED Control

- **4 LEDs**: PB13 (LED1), PB15 (LED3), PB14 (LED2), PA10 (LED4)
- **LED 4**: Blinks 5 times on startup (500ms intervals)
- **LEDs 1-3**: Controlled by button interactions with state machine

### Button Control (Pin PA0)

- **Single Click**: [000] → [001] (Only LED1 ON, works only from [000] state)
- **Double Click**: [100] → [010] → [001] → [100] (Cycle through LEDs)
- **Long Press (3s)**: Reset to [000] (All LEDs OFF)
- **Debouncing**: 50ms
- **Interrupt-based**: Immediate response with EXTI0

## Hardware Configuration

### LED Pin Mapping

| LED ID   | GPIO Port | GPIO Pin | Description  |
| -------- | --------- | -------- | ------------ |
| LED_ID_1 | GPIOB     | PIN_13   | LED 1 (PB13) |
| LED_ID_2 | GPIOB     | PIN_14   | LED 2 (PB14) |
| LED_ID_3 | GPIOB     | PIN_15   | LED 3 (PB15) |
| LED_ID_4 | GPIOA     | PIN_10   | LED 4 (PA10) |

**Note**: All LEDs are active-high (GPIO_PIN_SET = ON)

### Button Configuration

| Parameter  | Value        | Description               |
| ---------- | ------------ | ------------------------- |
| Button Pin | PA0          | GPIO Pin A0               |
| Pull-up    | Enabled      | Internal pull-up resistor |
| Interrupt  | Falling Edge | Trigger on button press   |
| Debounce   | 50ms         | Noise filtering           |
| Long Press | 3000ms       | 3-second hold detection   |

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

- **Condition**: Press and release < 3 seconds, only from [000] state
- **Action**: [000] → [001] (Only LED1 ON)
- **Note**: Single click only works when all LEDs are off

### Double Click

- **Condition**: Two quick presses within 200ms
- **Action**: Cycle through LEDs
  - [100] → [010] → [001] → [100] → ...
- **Pattern**: LED3 → LED2 → LED1 → LED3 → ...
- **Note**: Works from any state, cycles through LED3, LED2, LED1

### Long Press

- **Condition**: Hold button ≥ 3 seconds
- **Action**: Reset to [000] (All LEDs OFF)
- **Trigger**: Immediate (no need to release button)
- **Note**: Works from any state, resets click counter

## Project Architecture

This project implements a **3-layer architecture** for clean separation of concerns:

### 1. Application Layer (`main.c`)

- System initialization and configuration
- Button and LED driver initialization
- Main loop with FSM processing (10ms intervals)
- LED demonstration functions (startup blink sequence)
- Interrupt service routine handling

### 2. Driver Layer

#### LED Driver (`led_driver.h/c`)

- Hardware abstraction layer for LED control
- Board-agnostic LED operations using LED IDs
- Error handling and validation
- State management and GPIO operations
- No knowledge of specific hardware configuration

#### Button Driver (`button_driver.h/c`)

- FSM implementation with 4 states
- Interrupt handling and debouncing
- Click detection logic (single/double/long press)
- Event callback system
- Timing management using HAL_GetTick()

### 3. Hardware Layer (`board_config.h`)

- GPIO pin configurations and mappings
- LED hardware configuration array
- Board-specific settings and constants
- Active logic level definitions
- Hardware abstraction for easy porting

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

// Control LEDs (returns led_status_t)
led_status_t led_on(led_id_t led_id);
led_status_t led_off(led_id_t led_id);
led_status_t led_toggle(led_id_t led_id);

// Get LED state
led_status_t led_get_state(led_id_t led_id, led_state_t *p_state);
```

## Timing Configuration

| Parameter            | Value  | Description             |
| -------------------- | ------ | ----------------------- |
| Debounce Time        | 50ms   | Noise filtering         |
| Long Press Threshold | 3000ms | 3-second hold detection |
| Double Click Timeout | 200ms  | Time between clicks     |
| FSM Processing       | 10ms   | Main loop interval      |
| LED Blink Delay      | 500ms  | LED4 startup blink timing |
| System Clock         | 16MHz  | HSI clock frequency     |

## Usage Example

### Basic Usage

```c
// Initialize system
if (led_init() != LED_STATUS_OK) {
    // Handle initialization error
    while(1) { /* Error loop */ }
}
button_init(GPIOA, GPIO_PIN_0, button_event_handler);

// LED4 startup demonstration (5 blinks)
led_demo_basic_operations();

// Main loop
while(1) {
    button_fsm_process();         // Process button FSM
    HAL_Delay(10);               // 10ms delay
}
```

### Button Event Handling

```c
void button_event_handler(button_click_type_t click_type) {
    static uint8_t led_state = 0; // LED state: bit pattern [PB15 PB14 PB13]
    
    switch(click_type) {
        case BUTTON_SINGLE_CLICK:
            // [000] → [001] (only works from [000] state)
            if (led_state == 0) {
                led_state = 1; // 000 -> 001 (PB13 ON)
            }
            break;
            
        case BUTTON_DOUBLE_CLICK:
            // Cycle through LEDs: [100] → [010] → [001] → [100]
            switch (led_state) {
                case 4: led_state = 2; break; // [100] → [010]
                case 2: led_state = 1; break; // [010] → [001]
                case 1: led_state = 4; break; // [001] → [100]
                default: led_state = 4;       // Default to [100]
            }
            break;
            
        case BUTTON_LONG_PRESS:
            // Reset to [000] (all LEDs off)
            led_state = 0;
            break;
    }
    
    // Update physical LEDs based on led_state
    led_off(LED_ID_1); led_off(LED_ID_2); led_off(LED_ID_3);
    if (led_state & 0x01) led_on(LED_ID_1); // PB13
    if (led_state & 0x02) led_on(LED_ID_2); // PB14
    if (led_state & 0x04) led_on(LED_ID_3); // PB15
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

## Architecture Benefits

### 3-Layer Design Advantages

1. **Hardware Abstraction**: LED driver works with LED IDs, not GPIO pins
2. **Easy Porting**: Only modify `board_config.h` for different boards
3. **Clean Separation**: Each layer has single responsibility
4. **Testability**: Can mock hardware layer for unit testing
5. **Maintainability**: Changes in one layer don't affect others

### Key Design Principles

- **Single Responsibility**: Each layer handles one concern
- **Dependency Inversion**: High-level modules don't depend on low-level modules
- **Interface Segregation**: Each layer exposes only necessary interfaces
- **Open/Closed**: Open for extension (new boards), closed for modification

## Notes

- Project uses HSI clock at 16MHz
- All LEDs are active-high (GPIO_PIN_SET = ON)
- Button is active-low (GPIO_PIN_RESET = pressed) with pull-up resistor
- FSM processing must be called regularly (every 10ms)
- Interrupt priority is set to 0 (highest)
- LED4 blinks 5 times on startup as demonstration
- Single click only works from [000] state (all LEDs off)

## File Structure

```
exercise_2/
├── Core/
│   ├── Inc/
│   │   ├── board_config.h      # Hardware configuration
│   │   ├── button_driver.h     # Button driver interface
│   │   ├── led_driver.h        # LED driver interface
│   │   └── main.h              # Main application header
│   └── Src/
│       ├── button_driver.c     # Button FSM implementation
│       ├── led_driver.c        # LED driver implementation
│       └── main.c              # Main application
├── Drivers/                    # STM32 HAL drivers
├── Debug/                      # Build output files
├── asset/
│   └── FSM_flow.png           # FSM state diagram
├── ARCHITECTURE.md            # Detailed architecture documentation
└── README.md                  # This file
```

## Future Enhancements

- Multiple button support
- LED brightness control (PWM)
- Serial communication for debugging
- Configuration via external EEPROM
- Power management features
- Unit testing framework
- Configuration validation

## 🎥 Live Demo

[![STM32F4 LED Control Demo](https://img.youtube.com/vi/gY8NlKjhH6U/maxresdefault.jpg)](https://youtube.com/shorts/gY8NlKjhH6U)

_Click the image to watch the live demo on YouTube_
