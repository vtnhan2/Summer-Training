
/**
 * @file        cb-main.c
 * @brief       Main program for Circular Buffer API (independent from tests)
 * @author      Thanh Nhan
 * @date        2025-08-16
 * @version     1.0.1
 */

/* Includes ----------------------------------------------------------- */
#include "cbuffer.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "cb_test.c"
#include "cb_example.c"
/* Main ----------------------------------------------------------------*/
int main(void)
{
    printf("=== Circular Buffer Tests ===\n");
    test_cb_init();
    test_cb_clear();
    test_cb_write();
    test_cb_read();
    test_cb_data_count();
    test_cb_space_count();

    printf("\n=== Example ===\n");
    run_example();

    printf("\n=== Done ===\n");
    return 0;
}