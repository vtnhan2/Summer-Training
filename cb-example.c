/**
 * @file        cb-example.c
 * @brief       Simple Circular Buffer Example (no tests)
 * @author      Thanh Nhan
 * @date        2025-08-16
 * @version     1.0.1
 *
 * @note        Demonstrates usage of circular buffer API
 */

/* Includes ----------------------------------------------------------- */
#include "cbuffer.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* Private defines ---------------------------------------------------- */
#define BUFFER_SIZE (16U)   /*!< Size of circular buffer */
#define TEST_DATA_SIZE (8U) /*!< Test data length */

/* Private variables -------------------------------------------------- */
static cbuffer_t cb;
static uint8_t buffer[BUFFER_SIZE];
static uint8_t write_data[TEST_DATA_SIZE] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80};
static uint8_t read_data[TEST_DATA_SIZE];

/* Private function prototypes ---------------------------------------- */
static void run_example(void);

/* Function definitions ----------------------------------------------- */

/**
 * @brief  Main function
 */
int main(void)
{
    printf("=== Circular Buffer Example ===\n\n");
    run_example();
    printf("\n=== Example completed! ===\n");
    return 0;
}

/**
 * @brief  Run example usage
 */
static void run_example(void)
{
    printf("\n--- Main Example Flow ---\n");
    printf("1. Initialize buffer (size: %d)\n", BUFFER_SIZE);
    cb_init(&cb, buffer, BUFFER_SIZE);
    cb_clear(&cb);
    printf("   Available space: %lu bytes\n\n", (unsigned long)cb_space_count(&cb));

    printf("2. Write test data\n");
    uint32_t written = cb_write(&cb, write_data, TEST_DATA_SIZE);
    printf("   Written: %lu/%d bytes\n", (unsigned long)written, TEST_DATA_SIZE);
    printf("   Data in buffer: %lu bytes\n", (unsigned long)cb_data_count(&cb));
    printf("   Free space: %lu bytes\n\n", (unsigned long)cb_space_count(&cb));

    printf("3. Read data back\n");
    uint32_t read = cb_read(&cb, read_data, TEST_DATA_SIZE);
    printf("   Read: %lu bytes\n", (unsigned long)read);
    printf("   Data: ");
    for (uint32_t i = 0; i < read; i++)
        printf("0x%02X ", read_data[i]);
    printf("\n");
    printf("   Buffer now has: %lu bytes\n\n", (unsigned long)cb_data_count(&cb));

    printf("4. Test overflow (write 20 bytes to 15-byte buffer)\n");
    uint8_t large_data[20];
    for (uint32_t i = 0; i < 20; i++)
        large_data[i] = (uint8_t)(i + 1);

    written = cb_write(&cb, large_data, 20);
    printf("   Written: %lu/20 bytes\n", (unsigned long)written);
    printf("   Overflow: %lu bytes\n\n", (unsigned long)cb.overflow);
}
