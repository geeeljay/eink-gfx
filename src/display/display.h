#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>

// Display error codes
typedef enum {
    DISPLAY_OK,
    DISPLAY_ERR_INIT,
    DISPLAY_ERR_INVALID_PARAMS,
    DISPLAY_ERR_WRITE_FAILED,
    DISPLAY_ERR_NOT_IMPLEMENTED
} DisplayError;

// Initialize display - returns error code
DisplayError display_init(void);

// Update display with framebuffer - returns error code
DisplayError display_update(unsigned char *buf, int w, int h);

// Put display to sleep - returns error code
DisplayError display_sleep(void);

#endif
