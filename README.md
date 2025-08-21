# Circular Buffer Implementation
*FETEL Group 1 - HCMUS Embedded Systems Course*

![Circular Buffer Diagram](assets/circular-buffer.jpg)

## Table of Contents
1. [Project Overview](#1-project-overview)
2. [Team Assignments](#2-team-assignments)
3. [How to Run](#3-how-to-run)
4. [File Structure](#4-file-structure)
5. [Documentation](#5-documentation)

---

## 1. Project Overview

This project implements a **Circular Buffer** (also known as Ring Buffer) data structure in C, specifically designed for embedded systems applications. A circular buffer is a fixed-size data structure that uses a single buffer as if it were connected end-to-end, creating a circular arrangement where data wraps around when reaching the buffer's end.

### What is a Circular Buffer?

A circular buffer operates on the principle of **FIFO (First In, First Out)** with two main pointers:
- **Write Pointer (Writer)**: Points to the next location where data will be written
- **Read Pointer (Reader)**: Points to the next location where data will be read

When either pointer reaches the end of the buffer, it automatically wraps around to the beginning, creating the "circular" behavior.

### Key Features

- **Fixed-size buffer**: Pre-allocated memory with no dynamic allocation during runtime
- **IRQ-safe operations**: Designed for embedded systems with interrupt-safe single reader/single writer
- **O(1) complexity**: Constant time for read/write operations regardless of buffer size
- **Memory efficient**: Utilizes a single contiguous memory block
- **Overflow protection**: Graceful handling when buffer becomes full
- **Underflow protection**: Safe reading from empty buffer
- **Space monitoring**: Real-time tracking of available space and data count

### Why Use Circular Buffers?

1. **Embedded Systems**: Perfect for microcontrollers with limited memory
2. **Real-time Applications**: Predictable performance with O(1) operations
3. **Producer-Consumer Scenarios**: Ideal for data streaming between different processes
4. **Hardware Interfaces**: Common in UART, SPI, I2C buffer implementations
5. **Audio/Video Processing**: Buffering continuous data streams

### Buffer Capacity

The effective capacity of the circular buffer is `size - 1` bytes. One slot is reserved to distinguish between a completely full buffer and a completely empty buffer (both would have `reader == writer` otherwise).

### Thread Safety

This implementation is designed for **single reader, single writer** scenarios and is safe to use in interrupt service routines (ISR) without disabling interrupts, making it suitable for embedded systems where performance is critical.

---

## 2. Team Assignments

| Member | Responsibilities | GitHub Branch | Files |
|--------|------------------|---------------|-------|
| **Diep Tran Van** | • Makefile configuration and build system<br>• Write operations (`cb_write`)<br>• Space counting (`cb_space_count`)<br>• Documentation for write functions and Makefile | `develop`, `cb-write-operations` | `Makefile`, `cbuffer.c` (write functions) |
| **Thanh Nhan Vo** | • Unit testing (`cb_test.c`)<br>• Example programs (`cb_example.c`)<br>• Main program (`cb_main.c`)<br>• Documentation for testing and examples | `cb-testing-examples` | `cb_test.c`, `cb_example.c`, `cb_main.c` |
| **Bao Khanh Thai** | • Buffer initialization (`cb_init`)<br>• Buffer management (`cb_clear`)<br>• Core infrastructure setup<br>• Documentation for init/clear functions | `cb-init-clear` | `cbuffer.c` (init/clear functions) |
| **Thi Anh Ngan Pham** | • Read operations (`cb_read`)<br>• Data counting (`cb_data_count`)<br>• Buffer monitoring functions<br>• Documentation for read functions | `cb-read-operations` | `cbuffer.c` (read functions) |

### Development Workflow
1. Each member creates their assigned feature branch from `main`
2. Implement assigned functions with proper documentation
3. Test implementations thoroughly
4. Create pull request for code review
5. Merge to `main` after team approval

---

## 3. How to Run

### Prerequisites
```bash
gcc --version    # GCC compiler required
make --version   # GNU Make required
```

### Build and Run Commands

```bash
# Build static library
make lib

# Run main program (requires cb_main.c with main function)
make run

# Run unit tests (requires cb_test.c with main function)  
make test

# Run example program (requires cb_example.c with main function)
make example

# Clean build artifacts
make clean

# Show available targets
make info
```

---

## 4. File Structure
```
├── assets/            # Image files and visual resources
│   └── circular-buffer.jpg
├── cbuffer.h          # Header file with API declarations
├── cbuffer.c          # Implementation file with function skeletons
├── cb_main.c          # Main program (optional)
├── cb_test.c          # Unit tests
├── cb_example.c       # Usage examples
├── Makefile           # Build configuration
├── .gitignore         # Git ignore rules
└── README.md          # This file
```

---

## 5. Documentation

### 5.1. Makefile Build System
**Owner: Diep Tran Van | Branch: `develop`**

### 5.2. Buffer Initialization & Management
**Owner: Bao Khanh Thai | Branch: `cb-init-clear`**

### 5.3. Write Operations & Space Management
**Owner: Diep Tran Van | Branch: `cb-write-operations`**

#### Overview
Functions responsible for writing data to the circular buffer and monitoring available space. These functions implement efficient write operations with wrap-around handling and overflow protection.

#### Flowcharts

##### Space Count Operation Flow
![Space Count Flowchart](assets/db-space-count-flow-chart.png)

##### Write Operation Flow
![Write Operation Flowchart](assets/cb_write.png)

#### Functions Implemented

##### `cb_space_count(cbuffer_t *cb)`
- **Purpose**: Calculate available free space for writing
- **Algorithm**: 
  - Computes used space: `writer >= reader ? writer - reader : (size - reader) + writer`
  - Effective capacity: `size - 1` (one slot reserved to distinguish full/empty)
  - Available space: `capacity - used`
- **Returns**: Number of bytes available for writing (0 if full or invalid)
- **Validation**: Checks for NULL pointers, active flag, and minimum buffer size

##### `cb_write(cbuffer_t *cb, void *buf, uint32_t nbyte)`
- **Purpose**: Write data to circular buffer with wrap-around support
- **Algorithm**: Two-segment write approach for optimal performance
- **Parameters**:
  - `cb`: Circular buffer instance
  - `buf`: Source data buffer
  - `nbyte`: Number of bytes to write
- **Returns**: Number of bytes actually written
- **Overflow Handling**: Tracks rejected bytes in `cb->overflow` counter

#### Two-Segment Write Strategy

**Why Two Segments Instead of Modular Division?**

The implementation uses a two-segment approach rather than modular division (`%`) for each byte write:

```c
// Segment 1: Write from current position to buffer end
for (uint32_t i = 0U; i < segment1_bytes; ++i) {
    cb->data[cb->writer + i] = src[i]; // Sequential access
}

// Segment 2: Wrap to beginning if needed  
for (uint32_t i = 0U; i < segment2_bytes; ++i) {
    cb->data[i] = src[segment1_bytes + i]; // Sequential access
}
```

**Performance Benefits:**

1. **CPU Architecture & Hardware Limitations**: 
   - **Division Unit Absence**: Most embedded processors (ARM Cortex-M0/M0+, 8-bit MCUs) lack dedicated hardware division units
   - **Software Division**: Modular operation `%` is implemented through software algorithms (repeated subtraction or bit-shifting)
   - **Cycle Cost**: Each `%` operation requires **20-40 CPU cycles** vs **1-2 cycles** for addition/comparison
   - **Loop Amplification**: In a loop writing N bytes, total cost becomes `N × (20-40)` cycles vs `N × 2` cycles

2. **CPU Pipeline & Instruction Execution**:
   - **Pipeline Stalls**: Complex division operations cause CPU pipeline stalls
   - **ALU Blocking**: Division operations block the Arithmetic Logic Unit for multiple cycles
   - **Branch Prediction**: Simple sequential loops have predictable branch patterns, improving CPU efficiency
   - **Instruction Cache**: Sequential access patterns improve instruction cache hit rates

3. **Memory Subsystem Efficiency**:
   - **Cache Line Utilization**: Sequential access maximizes cache line usage (typically 32-64 bytes)
   - **Memory Controller**: Sequential bursts are optimized by memory controllers
   - **Prefetch Efficiency**: CPU prefetch units work better with predictable access patterns

4. **Computational Complexity Analysis**:
   ```
   Modular Approach:
   - Per-byte cost: 20-40 cycles (division) + 2 cycles (memory write) = 22-42 cycles
   - Total for N bytes: N × (22-42) cycles
   
   Two-Segment Approach:
   - Setup cost: 3 calculations × 2 cycles = 6 cycles
   - Per-byte cost: 1 cycle (addition) + 2 cycles (memory write) = 3 cycles  
   - Total for N bytes: 6 + (N × 3) cycles
   
   Performance Gain: ~7-14x faster for typical embedded scenarios
   ```

**Trade-offs (Disadvantages):**

1. **Additional Variables**: Requires extra local variables:
   - `bytes_to_end`: Calculate remaining bytes to buffer end
   - `segment1_bytes`: Size of first segment  
   - `segment2_bytes`: Size of second segment
   - **Memory cost**: ~12 bytes additional stack usage

2. **Code Complexity**: Slightly more complex logic compared to single-loop approach

3. **Branch Overhead**: Potential branch misprediction when deciding segment sizes

**Computational Cost Comparison:**

```c
// Modular approach: Expensive per byte
for (uint32_t i = 0; i < bytes_to_write; i++) {
    // This line costs ~10-50 CPU cycles on embedded systems
    cb->data[(cb->writer + i) % cb->size] = src[i]; 
}

// Two-segment: Cheap calculations upfront
uint32_t bytes_to_end = cb->size - cb->writer;        // 1-2 cycles
uint32_t segment1 = MIN(bytes_to_write, bytes_to_end); // 1-2 cycles  
uint32_t segment2 = bytes_to_write - segment1;        // 1 cycle
// Then fast sequential loops with simple addition
```

**Why This Trade-off Makes Sense:**

- **One-time cost**: Extra variables are calculated once, not per byte
- **Logarithmic savings**: For large writes, the performance gain far exceeds memory overhead
- **Embedded priority**: In resource-constrained systems, CPU cycles are more precious than a few bytes of stack

This design choice prioritizes **computational efficiency** over **memory efficiency**, which is typically the right trade-off for embedded systems where processing speed often matters more than small amounts of stack memory.

### 5.4. Read Operations & Data Counting
**Owner: Thi Anh Ngan Pham | Branch: `cb-read-operations`**

### 5.5. Unit Testing
**Owner: Thanh Nhan Vo | Branch: `cb-testing-examples`**

### 5.6. Example Programs
**Owner: Thanh Nhan Vo | Branch: `cb-testing-examples`**