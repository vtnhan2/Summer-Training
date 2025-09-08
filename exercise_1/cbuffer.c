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
 * @brief   Get number of free bytes currently available for writing.
 *
 * Computes the effective free space using the convention:
 *   - Effective capacity = size - 1 (one slot is always reserved)
 *   - FULL when (writer + 1) % size == reader
 *
 * @param   cb    Pointer to circular buffer instance.
 *
 * @return  Number of bytes available to write (0 if invalid or full).
 *
 * @note    This function is read-only on @p cb and can be called by the writer side.
 * @note    Single-writer / single-reader design; no locks are used.
 * @pre     cb_init() must have been called and @p cb->active == 1.
 */
uint32_t cb_space_count(cbuffer_t *cb)
{
    /* Validate input parameters */
    if (!cb || !cb->active || !cb->data || cb->size < 2U)
    {
        return 0U;
    }

    /* Calculate currently used bytes in buffer */
    uint32_t used;
    if (cb->writer >= cb->reader)
    {
        /* Normal case: writer ahead of reader */
        used = cb->writer - cb->reader;
    }
    else
    {
        /* Wrap-around case: writer has wrapped past reader */
        used = (cb->size - cb->reader) + cb->writer;
    }

    /* Effective capacity (one slot is reserved to distinguish full/empty). */
    const uint32_t cap = cb->size - 1U;

    /* Return available space: capacity - used (never negative) */
    return (used >= cap) ? 0U : (cap - used);
}

/**
 * @brief   Write bytes from user buffer into the circular buffer (FIFO).
 *
 * Copies up to @p nbyte bytes from @p buf into the ring buffer, advancing the
 * writer index accordingly. If there is not enough space, only the available
 * portion is written; the remaining (rejected) bytes are counted into
 * @p cb->overflow. When the buffer is FULL, no byte is written and
 * @p cb->overflow is increased by @p nbyte.
 *
 * @param   cb      Pointer to circular buffer instance.
 * @param   buf     Source buffer pointer (must be non-NULL if @p nbyte > 0).
 * @param   nbyte   Maximum number of bytes to write.
 *
 * @return  Number of bytes actually written (0 if full or invalid args).
 *
 * @note    FULL condition: (writer + 1) % size == reader (effective capacity = size - 1).
 * @note    Supports wrap-around by splitting the copy into at most two segments.
 * @warning This API assumes single-writer / single-reader usage. Do not use
 *          multiple concurrent writers without external synchronization.
 * @pre     cb_init() must have been called successfully (cb->active == 1).
 * @post    writer index is advanced by the number of bytes returned. If @p nbyte
 *          exceeds available space, (nbyte - written) is added to @p cb->overflow.
 */
uint32_t cb_write(cbuffer_t *cb, void *buf, uint32_t nbyte)
{
    /* Validate input parameters */
    if (!cb || !cb->active || !cb->data || cb->size < 2U || !buf || nbyte == 0U)
    {
        return 0U;
    }

    /* Treat user buffer as read-only internally (no API-level const) */
    const uint8_t *src = (const uint8_t *)buf;

    /* Determine how many bytes we can actually write */
    const uint32_t available_space = cb_space_count(cb);
    const uint32_t bytes_to_write = (nbyte < available_space) ? nbyte : available_space;

    /* Split write into 2 segments to handle wrap-around for better performance */

    /* Segment 1: from current writer position to end of buffer */
    const uint32_t bytes_to_end = cb->size - cb->writer;                                             /* Bytes remaining to buffer end */
    const uint32_t segment1_bytes = (bytes_to_write < bytes_to_end) ? bytes_to_write : bytes_to_end; /* Write size for segment 1 */
    for (uint32_t i = 0U; i < segment1_bytes; ++i)
    {
        cb->data[cb->writer + i] = src[i]; /* Sequential memory access - fast */
    }

    /* Segment 2: wrap to beginning of buffer if needed */
    const uint32_t segment2_bytes = bytes_to_write - segment1_bytes; /* Remaining bytes for segment 2 */
    for (uint32_t i = 0U; i < segment2_bytes; ++i)
    {
        cb->data[i] = src[segment1_bytes + i]; /* Sequential memory access - fast */
    }

    /* Update writer position (advance by total bytes written) */
    cb->writer = (cb->writer + bytes_to_write) % cb->size;

    /* Track overflow: count rejected bytes when buffer insufficient */
    if (nbyte > bytes_to_write)
    {
        cb->overflow += (nbyte - bytes_to_write);
    }

    /* Return actual bytes written */
    return bytes_to_write;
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




