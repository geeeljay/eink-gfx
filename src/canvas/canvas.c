#include <stdlib.h>
#include <string.h>
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "core/types.h"


static const char *canvas_orientation_str[] = {
    "landscape",
    "portrait"
};

void
canvas_init(
    Canvas *c,
    unsigned char *buf,
    uint32_t width,
    uint32_t height
) {

    if (NULL == c) {
        return;
    }

    if (NULL == buf) {
        return;
    }

    if (0 >= width || 0 >= height) {
        return;
    }

    c->buf = buf;
    c->width = width;
    c->height = height;
    c->orientation = CANVAS_LANDSCAPE;
    c->dirty = false;

}
unsigned char *framebuf_create(
    uint32_t width,
    uint32_t height
) {

    unsigned char *framebuf
        = malloc(height * width * sizeof(unsigned char));

    if (NULL == framebuf) {
        return NULL;
    }

    return framebuf;

}

Canvas *canvas_create(uint32_t width, uint32_t height) {

    if (0 >= width || 0 >= height) {
        return NULL;
    }

    Canvas *self = malloc(sizeof(Canvas));
    if(NULL == self) {
        return NULL;
    }

    unsigned char* framebuf
        = framebuf_create(width, height);

    if (NULL == framebuf) {
        free(self);
        return NULL;
    }

    canvas_init(self, framebuf, width, height);

    return self;

}

void canvas_set_orientation(
      Canvas *c
    , CanvasOrientation orientation
) {
    if (NULL == c) {
        return;
    }
    c->orientation = orientation;
}

CanvasOrientation canvas_get_orientation(
    const Canvas *c
) {
    if(NULL == c) {
        return CANVAS_PORTRAIT;
    }
    return c->orientation;
}

const char *canvas_get_orientation_str(
    const Canvas *c
) {
    if (NULL == c) {
        return NULL;
    }
    /* Validate orientation enum range to prevent array overflow */
    if (c->orientation < CANVAS_LANDSCAPE || c->orientation >= CANVAS_ORIENTATION_COUNT) {
        return "unknown";
    }
    return canvas_orientation_str[c->orientation];
}

void canvas_clear(
      Canvas *c
    , unsigned char color
) {
    if (NULL == c || NULL == c->buf) {
        return;
    }
    memset(c->buf, color, c->width * c->height);
    c->dirty = false;
}

/* =========================================================================
 * Low-Level Graphics Primitives (Epic 2 - R-010 through R-014)
 * =========================================================================
 */

void draw_pixel(
      Canvas *c
    , const Viewport *v
    , int x
    , int y
    , unsigned char value
) {
    if (NULL == c || NULL == c->buf || NULL == v) {
        return;
    }

    int tx = x;
    int ty = y;

    // Handle Viewport Hardware Rotation natively at the pixel boundary
    if (v->orientation == VIEWPORT_LANDSCAPE) {
        tx = (int)v->height - 1 - y;
        ty = x;
    }

    // Add physical screen positioning coordinates
    tx += (int)v->x;
    ty += (int)v->y;

    // Full boundary clipping: check both lower and upper bounds
    if (tx >= 0 && tx < (int)c->width && ty >= 0 && ty < (int)c->height) {
        c->buf[ty * (int)c->width + tx] = value;
        c->dirty = true;
    }
}

void draw_rect(
      Canvas *c
    , const Viewport *v
    , int x
    , int y
    , int w
    , int h
    , unsigned char value
) {
    if (NULL == c || NULL == c->buf || NULL == v) {
        return;
    }
    if (w <= 0 || h <= 0) {
        return;
    }

    for (int sy = 0; sy < h; sy++) {
        for (int sx = 0; sx < w; sx++) {
            draw_pixel(c, v, x + sx, y + sy, value);
        }
    }
}

void draw_rect_outline(
      Canvas *c
    , const Viewport *v
    , int x
    , int y
    , int w
    , int h
    , unsigned char value
) {
    if (NULL == c || NULL == c->buf || NULL == v) {
        return;
    }
    if (w <= 0 || h <= 0) {
        return;
    }

    // Draw top and bottom edges
    for (int sx = 0; sx < w; sx++) {
        draw_pixel(c, v, x + sx, y, value);
        draw_pixel(c, v, x + sx, y + h - 1, value);
    }

    // Draw left and right edges (skip corners already drawn above)
    for (int sy = 1; sy < h - 1; sy++) {
        draw_pixel(c, v, x, y + sy, value);
        draw_pixel(c, v, x + w - 1, y + sy, value);
    }
}

void draw_mock_string(
      Canvas *c
    , const Viewport *v
    , const char *str
    , int x
    , int y
    , int len
) {
    if (NULL == c || NULL == c->buf || NULL == v || NULL == str) {
        return;
    }
    if (len <= 0) {
        return;
    }

    for (int i = 0; i < len; i++) {
        // Draw each character as a filled rectangle
        // Using FONT_CHAR_WIDTH - 1 and FONT_CHAR_HEIGHT - 1 to leave spacing
        draw_rect(
            c,
            v,
            x + (i * FONT_CHAR_WIDTH),
            y,
            FONT_CHAR_WIDTH - 1,
            FONT_CHAR_HEIGHT - 1,
            200
        );
    }
}

/* =========================================================================
 * Legacy Function (backward compatibility)
 * =========================================================================
 */

void canvas_set_pixel(
      Canvas *c
    , Viewport *v
    , uint32_t x
    , uint32_t y
    , unsigned char value
) {
    if (NULL == c || NULL == c->buf || NULL == v) {
        return;
    }

    uint32_t tx = x;
    uint32_t ty = y;

    // Handle Viewport Hardware Rotation natively at the pixel boundary
    if (v->orientation == VIEWPORT_LANDSCAPE) {
        tx = v->height - 1 - y;
        ty = x;
    }

    // Add physical screen positioning coordinates
    tx += v->x;
    ty += v->y;

    // Full boundary clipping: check upper bounds only (uint32_t is always >= 0)
    // Note: Since tx and ty are uint32_t, they cannot be negative, so we only
    // check the upper bounds. This is safe because the parameters are unsigned.
    if (tx < c->width && ty < c->height) {
        c->buf[ty * c->width + tx] = value;
        c->dirty = true;
    }
}

void canvas_destroy(
    Canvas **c
) {
    if (NULL != c && NULL != *c) {
        if (NULL != (*c)->buf) {
            free((*c)->buf);
        }
        free(*c);
        *c = NULL;
    }
}
