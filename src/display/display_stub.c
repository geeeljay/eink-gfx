#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "display.h"

DisplayError display_init() {
    // No-op for stub - always succeeds
    return DISPLAY_OK;
}

DisplayError display_update(unsigned char *buf, int w, int h) {
    // log_debug("%s-%s:%d", __FILE__, __func__, __LINE__);
    if (!buf || w <= 0 || h <= 0) {
        // log_error("Invalid display parameters: buf=%p, w=%d, h=%d", (void*)buf, w, h);
        return DISPLAY_ERR_INVALID_PARAMS;
    }
    FILE *f = fopen("/mnt/eink/frame.pgm", "wb");
    if (!f) {
        // log_error("Failed to open /mnt/eink/frame.pgm for writing");
        return DISPLAY_ERR_WRITE_FAILED;
    }
    fprintf(f, "P5 %d %d 255\n", w, h);
    size_t written = fwrite(buf, 1, w * h, f);
    fclose(f);

    if (written != (size_t)(w * h)) {
        // log_error("Failed to write complete framebuffer");
        return DISPLAY_ERR_WRITE_FAILED;
    }
    return DISPLAY_OK;
}

DisplayError display_sleep() {
    // log_debug("%s-%s:%d", __FILE__, __func__, __LINE__);
    // No-op for stub - always succeeds
    return DISPLAY_OK;
}

