# STM32F7 Microcontroller Project - AI Coding Guidelines

## Project Overview
This is an STM32F746xx embedded systems project using CubeMX-generated code. It integrates **FreeRTOS** (real-time multitasking), **LwIP** (TCP/IP networking), and **mbedTLS** (cryptography). The build system uses **GCC/ARM with Make**.

## Architecture

### Core Components
- **`Core/Src/main.c`**: Entry point. Initializes peripherals (GPIO, ADC, I2C, UART, USB), starts FreeRTOS kernel, creates default task.
- **`Core/Src/freertos.c`**: FreeRTOS configuration and task management.
- **`Drivers/STM32F7xx_HAL_Driver`**: STM32 Hardware Abstraction Layer (HAL) - handles peripheral initialization and control.
- **`LWIP/`**: TCP/IP stack configuration and Ethernet interface implementation.
- **`MBEDTLS/`**: SSL/TLS and cryptography support.
- **`Middlewares/Third_Party/FreeRTOS`**: FreeRTOS kernel source code.

### Data Flow
1. **Boot** → `main()` calls `HAL_Init()`, `SystemClock_Config()`
2. **Peripheral Setup** → `MX_*_Init()` functions configure ADC1, I2C1, UART3, USB OTG FS
3. **RTOS Initialization** → `osKernelInitialize()` starts FreeRTOS scheduler
4. **Task Execution** → `StartDefaultTask()` runs in infinite loop with LED toggling
5. **Interrupt Handling** → HAL callbacks and RTOS hooks defined in `Core/Src/stm32f7xx_it.c`

## Critical Developer Workflows

### Building
```bash
make clean    # Remove build artifacts from build/
make          # Build all: generates stm32f7.elf, .hex, .bin
make flash    # (if configured) Upload to device
```
The Makefile compiles **170+ source files** including FreeRTOS, LwIP, and mbedTLS. Output: `build/stm32f7.elf`.

### Debugging
Use the ARM Cortex-M7 debugger with the linker script `STM32F746XX_FLASH.ld`. The system uses the FreeRTOS kernel tick (1000 Hz) for timing.

### Key Configurations
- **System Clock**: PLL-based (see `SystemClock_Config()` in main.c)
- **UART3**: 115200 baud for debugging
- **FreeRTOS Heap**: 15360 bytes (`FreeRTOSConfig.h`)
- **Task Priority**: Max 56 levels, default task at `osPriorityNormal`

## Project-Specific Patterns

### CubeMX USER CODE Sections
**All application code MUST be placed between marked sections** to survive CubeMX regeneration:
```c
/* USER CODE BEGIN ... */
// Your code here
/* USER CODE END ... */
```
Examples in `main.c`: `USER CODE BEGIN Header`, `USER CODE BEGIN Includes`, `USER CODE BEGIN 0` (global code), `USER CODE BEGIN 2` (post-init), `USER CODE BEGIN 5` (task body).

### Peripheral Access Patterns
Use HAL handle structs initialized by `MX_*_Init()` functions:
```c
// ADC
extern ADC_HandleTypeDef hadc1;
HAL_ADC_Start(&hadc1);

// I2C
extern I2C_HandleTypeDef hi2c1;
HAL_I2C_Master_Transmit(&hi2c1, addr, data, len, timeout);

// UART
extern UART_HandleTypeDef huart3;
HAL_UART_Transmit(&huart3, buf, len, timeout);
```

### Task and RTOS Patterns
**This project uses CMSIS-RTOS V2 API** wrapping FreeRTOS. Always use CMSIS functions, NOT native FreeRTOS:

```c
// ✅ DO use CMSIS-RTOS V2
osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);
osDelay(timeout_ms);
osSemaphoreNew(1, 1, NULL);           // Binary semaphore
osMutexNew(NULL);                      // Mutex
osMessageQueueNew(10, sizeof(int), NULL);  // Queue

// ❌ DON'T use native FreeRTOS
xTaskCreate(...);
vTaskDelay(...);
xSemaphoreCreateBinary();
xQueueCreate(...);
```

Thread stack size in `defaultTask_attributes.stack_size = 256 * 4` bytes (words, not bytes).

## Integration Points

### FreeRTOS + Hardware
- **Tick Source**: TIM1 interrupt → `HAL_TIM_PeriodElapsedCallback()` → `HAL_IncTick()`
- **System Callbacks**: `Error_Handler()`, `assert_failed()` (USE_FULL_ASSERT)
- **Interrupt Handlers**: In `Core/Src/stm32f7xx_it.c` and `stm32f7xx_hal_msp.c` (MSP = HAL Initialization)

### LwIP + HAL
- **Ethernet Interface**: `LWIP/Target/ethernetif.c` bridges HAL ETH driver and LwIP
- **LAN8742 PHY**: `Drivers/BSP/Components/lan8742/lan8742.c` manages the PHY

### mbedTLS Integration
- Initialized early in main: `MX_MBEDTLS_Init()`
- Uses LwIP sockets: `MBEDTLS/App/net_sockets.c`
- Configuration: `MBEDTLS/App/mbedtls_config.h`

## External Dependencies
- **STM32CubeMX**: Project file `stm32f7.ioc` (auto-generates code)
- **FreeRTOS 10.2.1**: CMSIS-RTOS V2 wrapper for modern API
- **LwIP**: Full IPv4/IPv6 stack with MQTT support
- **ARM CMSIS-Core**: `Drivers/CMSIS/Core/` defines processor definitions

## Key Files Reference
| File | Purpose |
|------|---------|
| `Core/Src/main.c` | Peripheral init, main loop, task creation |
| `Core/Inc/main.h` | Pin definitions (e.g., `LD1_Pin`, `UART3`) |
| `Core/Inc/FreeRTOSConfig.h` | FreeRTOS tuning (heap, priorities, features) |
| `Makefile` | Compilation rules (GCC, includes, libraries) |
| `STM32F746XX_FLASH.ld` | Linker script (memory layout) |
| `Core/Src/stm32f7xx_it.c` | Interrupt service routines |
| `LWIP/Target/ethernetif.c` | Hardware abstraction for Ethernet |

## When Modifying Code
1. **Prefer USER CODE blocks** over editing generated code
2. **Use HAL APIs** rather than direct register access
3. **Check FreeRTOS priority** when adding tasks (ranges 0-55)
4. **Respect heap size** (15360 bytes by default)
5. **Regenerate carefully**: CubeMX will overwrite non-USER CODE sections
