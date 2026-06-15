#include <stdbool.h>

#ifndef DISPLAY_H
#define DISPLAY_H

/**
 * Display error codes.
 * Used by all display-related functions to report operational status.
 */
typedef enum {
    DISPLAY_OK,              /**< Operation completed successfully */
    DISPLAY_ERR_INIT,        /**< Display initialization failed */
    DISPLAY_ERR_INVALID_PARAMS, /**< Invalid parameters passed to function */
    DISPLAY_ERR_WRITE_FAILED,   /**< Failed to write display data */
    DISPLAY_ERR_NOT_IMPLEMENTED /**< Function not implemented (stub) */
} DisplayError;

/**
 * Initialize the display hardware.
 * 
 * Prepares the display for use. In the stub implementation, this is a no-op
 * that always returns success.
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
DisplayError display_init(void);

/**
 * Update the display with a new framebuffer.
 * 
 * Transmits the provided framebuffer data to the physical display.
 * In the stub implementation, this writes the data to a PGM file.
 * 
 * @param buf Pointer to the framebuffer data (must not be NULL)
 * @param w Width of the framebuffer in pixels (must be > 0)
 * @param h Height of the framebuffer in pixels (must be > 0)
 * @return DISPLAY_OK on success, error code on failure
 */
DisplayError display_update(unsigned char *buf, int w, int h);

/**
 * Put the display to sleep.
 * 
 * Puts the display in a low-power state. In the stub implementation, this is
 * a no-op that always returns success.
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
DisplayError display_sleep(void);

#endif
