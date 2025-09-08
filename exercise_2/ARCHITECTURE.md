# Firmware 3-Class Architecture Diagram

## Overall Structure

```
┌─────────────────────────────────────────────────────────────┐
│                    APPLICATION LAYER                        │
│                        (main.c)                            │
├─────────────────────────────────────────────────────────────┤
│  • System initialization                                    │
│  • LED driver function calls                               │
│  • LED operation demonstrations                            │
│  • Main loop management                                    │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                     DRIVER LAYER                           │
│                  (led_driver.h/c)                          │
├─────────────────────────────────────────────────────────────┤
│  • Hardware Abstraction Layer                              │
│  • LED control functions                                   │
│  • Error handling & validation                             │
│  • Uses only LED IDs                                       │
│  • No hardware configuration                               │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                    HARDWARE LAYER                          │
│                   (board_config.h)                         │
├─────────────────────────────────────────────────────────────┤
│  • GPIO pin mapping configuration                          │
│  • Logic level definitions                                 │
│  • g_led_configs array                                    │
│  • Board-specific settings                                 │
└─────────────────────────────────────────────────────────────┘
```

## Data Flow

### 1. Initialization
```
main.c → led_init() → board_config.h → GPIO Configuration
```

### 2. LED Control
```
main.c → led_on(LED_ID_1) → led_driver.c → board_config.h → GPIO Write
```

### 3. State Reading
```
main.c → led_get_state(LED_ID_1) → led_driver.c → board_config.h → GPIO Read
```

## Responsibility Separation

### Application Layer (main.c)
- **Responsibility**: Application logic, demo functions
- **Doesn't know**: GPIO configuration, pin mapping
- **Communication**: Only through LED driver API

### Driver Layer (led_driver.h/c)
- **Responsibility**: Hardware abstraction, error handling
- **Doesn't know**: Specific board configuration
- **Communication**: Uses LED IDs + reads configuration from board_config.h

### Hardware Layer (board_config.h)
- **Responsibility**: Hardware configuration, pin mapping
- **Doesn't know**: Application logic, driver implementation
- **Communication**: Declares configuration (extern) for driver layer

## Benefits of New Architecture

1. **Complete Separation**: Each layer only knows what's necessary
2. **Easy Porting**: Only change `board_config.h` for different boards
3. **Easy Testing**: Can mock `board_config.h` to test driver layer
4. **Easy Maintenance**: Configuration changes don't affect logic
5. **Reusability**: Driver layer can be used for different boards

## Example: Porting to Different Board

To port to a different board, only change `board_config.h`:

```c
// New board with 2 LEDs
#define BOARD_LED_COUNT (2)

const led_config_t g_led_configs[BOARD_LED_COUNT] =
{
  {GPIOA, GPIO_PIN_0, GPIO_PIN_SET},   // LED 1: Active High
  {GPIOA, GPIO_PIN_1, GPIO_PIN_SET}    // LED 2: Active High
};
```

**No changes needed**:
- `led_driver.h/c` - still works normally
- `main.c` - only need to adjust number of LEDs used

## Key Design Principles

### 1. Single Responsibility Principle
Each layer has one clear responsibility and doesn't interfere with others.

### 2. Dependency Inversion
High-level modules (Application) don't depend on low-level modules (Hardware).

### 3. Interface Segregation
Each layer exposes only the interfaces that other layers need.

### 4. Open/Closed Principle
Open for extension (new boards), closed for modification (existing code).

## Testing Strategy

### Unit Testing
- **Application Layer**: Mock LED driver functions
- **Driver Layer**: Mock board configuration
- **Hardware Layer**: Test configuration validation

### Integration Testing
- Test complete LED control flow
- Verify GPIO operations
- Validate error handling

### Hardware Testing
- Test on actual STM32F4 board
- Verify LED behavior
- Test different logic levels
