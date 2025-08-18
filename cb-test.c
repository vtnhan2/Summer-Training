/**
 * @file        cb-test.c
 * @brief       Unit tests for Circular Buffer API (independent from example)
 * @author      Thanh Nhan
 * @date        2025-08-16
 * @version     1.0.1
 */

/* Includes ----------------------------------------------------------- */
#include "cbuffer.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* Private defines ---------------------------------------------------- */
#define BUFFER_SIZE (16U)
#define TEST_DATA_SIZE (8U)

/* Private variables -------------------------------------------------- */
static cbuffer_t cb;
static uint8_t buffer[BUFFER_SIZE];
static uint8_t write_data[TEST_DATA_SIZE] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80};
static uint8_t read_data[TEST_DATA_SIZE];

/* Private helpers ---------------------------------------------------- */
static bool check_arrays(const uint8_t *a, const uint8_t *b, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
        if (a[i] != b[i])
            return false;
    return true;
}

/* Test prototypes ---------------------------------------------------- */
static void test_cb_init(void);
static void test_cb_clear(void);
static void test_cb_write(void);
static void test_cb_read(void);
static void test_cb_data_count(void);
static void test_cb_space_count(void);

/* Main ----------------------------------------------------------------*/
int main(void)
{
    printf("=== Circular Buffer Unit Tests ===\n");

    test_cb_init();
    test_cb_clear();
    test_cb_write();
    test_cb_read();
    test_cb_data_count();
    test_cb_space_count();

    printf("=== Tests completed! ===\n");
    return 0;
}

/* Tests --------------------------------------------------------------- */
static void test_cb_init(void)
{
    printf("\n[Test] cb_init: ");
    cb_init(&cb, buffer, BUFFER_SIZE);

    bool ok = (cb.size == BUFFER_SIZE) &&
              (cb.data == buffer) &&
              (cb.writer == 0) &&
              (cb.reader == 0) &&
              (cb.overflow == 0) &&
              (cb.active == true);

    printf("%s\n", ok ? "PASS" : "FAIL");
    if (!ok)
        printf("  ERROR: Buffer was not initialized correctly!\n");
}

static void test_cb_clear(void)
{
    printf("\n[Test] cb_clear: ");
    cb_write(&cb, write_data, 3);
    cb_clear(&cb);

    bool ok = (cb.writer == 0) &&
              (cb.reader == 0) &&
              (cb.overflow == 0) &&
              (cb.active == true);

    printf("%s\n", ok ? "PASS" : "FAIL");
    if (!ok)
        printf("  ERROR: Buffer was not cleared correctly!\n");
}

static void test_cb_write(void)
{
    printf("\n[Test] cb_write: ");
    cb_clear(&cb);
    uint32_t written = cb_write(&cb, write_data, TEST_DATA_SIZE);
    bool ok = (written == TEST_DATA_SIZE) && (cb_data_count(&cb) == TEST_DATA_SIZE);
    printf("%s\n", ok ? "PASS" : "FAIL");
    if (!ok)
        printf("  ERROR: cb_write did not write correct number of bytes!\n");
}

static void test_cb_read(void)
{
    printf("\n[Test] cb_read: ");
    cb_clear(&cb);
    cb_write(&cb, write_data, TEST_DATA_SIZE);
    memset(read_data, 0, sizeof(read_data));

    uint32_t read = cb_read(&cb, read_data, TEST_DATA_SIZE);
    bool ok = (read == TEST_DATA_SIZE) &&
              check_arrays(write_data, read_data, TEST_DATA_SIZE) &&
              (cb_data_count(&cb) == 0);

    printf("%s\n", ok ? "PASS" : "FAIL");
    if (!ok)
        printf("  ERROR: cb_read did not return correct data or count!\n");
}

static void test_cb_data_count(void)
{
    printf("\n[Test] cb_data_count: ");
    cb_clear(&cb);
    cb_write(&cb, write_data, 3);
    bool ok = (cb_data_count(&cb) == 3);
    printf("%s\n", ok ? "PASS" : "FAIL");
    if (!ok)
        printf("  ERROR: cb_data_count returned incorrect value!\n");
}

static void test_cb_space_count(void)
{
    printf("\n[Test] cb_space_count: ");
    cb_clear(&cb);
    cb_write(&cb, write_data, TEST_DATA_SIZE);

    uint32_t expect = BUFFER_SIZE - 1 - TEST_DATA_SIZE;
    bool ok = (cb_space_count(&cb) == expect);
    printf("%s\n", ok ? "PASS" : "FAIL");
    if (!ok)
        printf("  ERROR: cb_space_count returned incorrect value!\n");
}
