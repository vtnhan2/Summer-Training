/**
 * @file       cbuffer.c
 * @copyright  Copyright (C) 2025 FETEL Group 1 - HCMUS. All rights reserved.
 * @license    Educational use only - HCMUS Embedded Systems Course
 * @version    1.0.0
 * @date       2025-08-17
 * @author     Tran Van Diep - Write operations and space management
 * @author     Thai Bao Khanh - Initialization and buffer management  
 * @author     Pham Thi Anh Ngan - Read operations and data counting
 *             
 * @brief      Circular Buffer implementation for embedded systems.
 *             IRQ-safe with single reader/single writer design.
 *             
 * @note       Capacity = size - 1 (one slot reserved to distinguish full/empty)
 * @example    cb_example.c
 *             Example program demonstrating circular buffer usage
 * @example    cb_test.c
 *             Unit test suite for validating all circular buffer functions
 */

/* Includes ----------------------------------------------------------- */
#include "cbuffer.h"

/* Private defines ---------------------------------------------------- */
/* Private enumerate/structure ---------------------------------------- */
/* Private macros ----------------------------------------------------- */
/* Public variables --------------------------------------------------- */
/* Private variables -------------------------------------------------- */
/* Private function prototypes ---------------------------------------- */
/* Function definitions ----------------------------------------------- */

/* ===== INITIALIZATION & MANAGEMENT (Owner: Thai Bao Khanh) ========= */
/**
* @brief  Initialize circular buffer with given memory buffer
 *
 * This function prepares a circular buffer instance for use by assigning it
 * to a memory buffer and setting initial parameters. The usable capacity of
 * the buffer is (size - 1) bytes, because one slot is always reserved to
 * distinguish between full and empty states.
 *
 * @param cb:    Pointer to circular buffer structure.
 * @param buf:   Pointer to memory buffer for data storage.
 * @param size:  Size of the memory buffer in bytes
 *                      (must be >= 2 and <= CB_MAX_SIZE).
 *
 * @retval None
 *
 * @note
 *   - This function must be called before any other circular buffer APIs.
 *   - If @p cb or @p buf is NULL, or if @p size is invalid, the function
 *     will return immediately without modifying the buffer.
 *   - After successful initialization, the buffer is marked as active.
 */
void cb_init(cbuffer_t *cb, void *buf, uint32_t size)
{
      /* Guard conditions */
    if ((cb == NULL) || (buf == NULL))
    {
        printf("cb/buf invalid");
        return;
    }
    if ((size < 2U) || (size > CB_MAX_SIZE))
    {   
        printf("size invalid");
        return;
    }

    /* Initialize buffer structure */
    cb->data     = (uint8_t *)buf;
    cb->size     = size;
    cb->writer   = 0U;
    cb->reader   = 0U;
    cb->overflow = 0U;
    cb->active   = true;
}

/**
 * @brief  Clear circular buffer and reset all pointers
 *
 * This function resets the internal counters (writer, reader, overflow) of
 * the circular buffer, effectively discarding all current data. The physical
 * memory contents are not erased, but are considered invalid and will be
 * overwritten by subsequent write operations.
 *
 * @param cb:  Pointer to circular buffer structure.
 *
 * @retval None
 *
 * @note
 *   - If @p cb is NULL or inactive (not initialized), the function will
 *     return immediately without making changes.
 *   - After calling this function, the buffer will be in the same state
 *     as right after initialization.
 */
void cb_clear(cbuffer_t *cb)
{
     /* Guard condition */
    if ((cb == NULL) || (cb->active == false))
    {
        return;
    }

    /* Reset counters */
    cb->writer   = 0U;
    cb->reader   = 0U;
    cb->overflow = 0U;
}

/* ===== WRITE OPERATIONS (Owner: Tran Van Diep) ==================== */
/**
 * @brief  Get available space in circular buffer
 * @param  cb: Pointer to circular buffer structure
 * @retval Number of bytes available for writing
 * @note   Maximum writable bytes = size - 1
 */
uint32_t cb_space_count(cbuffer_t *cb)
{
    // TODO: Calculate available space
    // - Handle wrap-around cases
    // - Return (size - used_space - 1)
    return 0; // Placeholder
}

/**
 * @brief  Write data to circular buffer
 * @param  cb: Pointer to circular buffer structure
 * @param  buf: Pointer to data to be written
 * @param  nbytes: Number of bytes to write
 * @retval Number of bytes actually written
 * @note   Function handles buffer overflow gracefully
 */
uint32_t cb_write(cbuffer_t *cb, void *buf, uint32_t nbytes)
{
    // TODO: Implement write operation
    // - Check available space
    // - Handle wrap-around writing
    // - Update writer pointer
    // - Update overflow counter if needed
    // - Use memcpy for data copying
    return 0; // Placeholder
}

/* ===== READ OPERATIONS (Owner: Pham Thi Anh Ngan) ================= */
/**
 * @brief  Get number of bytes available for reading
 * @param  cb: Pointer to circular buffer structure
 * @retval Number of bytes available for reading
 * @note   Returns 0 if buffer is NULL, empty, or inactive
 */
uint32_t cb_data_count(cbuffer_t *cb)
{
  // Calculate available data
  // - Handle NULL, empty, or inactive buffer cases
  // - Handle wrap-around cases when reader exceeds writer
  // - Return difference between writer and reader positions
  if ((!cb) || (cb->size == 0) || (!cb->active))
    return 0;

  if (cb->reader <= cb->writer)
  {
    return cb->writer - cb->reader;
  }
  else
  {
    return cb->writer + cb->size - cb->reader;
  }
}

/**
 * @brief  Read data from circular buffer
 * @param  cb: Pointer to circular buffer structure
 * @param  buf: Pointer to destination buffer for reading data
 * @param  nbyte: Maximum number of bytes to read
 * @retval Number of bytes successfully read
 * @note   Returns 0 if buffer is NULL, empty, or inactive
 */
uint32_t cb_read(cbuffer_t *cb, void *buf, uint32_t nbyte)
{
  // Read data from circular buffer
  // - Handle NULL, empty, or inactive buffer cases
  // - Read up to nbyte bytes or until buffer is empty
  // - Update reader position with wrap-around
  if ((!cb) || (cb->size == 0) || (!cb->active))
    return 0;

  uint32_t bytes_read = 0;
  uint8_t *dst = (uint8_t *)buf;

  while (bytes_read < nbyte)
  {
    if (cb_data_count(cb) == 0)
      break;

    uint8_t value = cb->data[cb->reader];
    cb->reader = (cb->reader + 1) % cb->size;

    if (dst != NULL)
    {
      dst[bytes_read] = value;
    }
    bytes_read++;
  }

  return bytes_read;
}

/* End of file -------------------------------------------------------- */




