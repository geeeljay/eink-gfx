#include <stdlib.h>
#include <string.h>
#include "canvas/canvas.h"
#include "viewport/viewport.h"


static const char* canvas_orientation_str[] = {
    "landscape",
    "portrait"
};

void canvas_init(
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
unsigned char* framebuf_create(
    uint32_t width,
    uint32_t height
) {

    unsigned char* framebuf
        = malloc(height * width * sizeof(unsigned char));
    if (NULL == framebuf) {
        return NULL;
    }
    return framebuf;

}

Canvas* canvas_create(uint32_t width, uint32_t height) {

    if (0 >= width || 0 >= height) {
        return NULL;
    }

    Canvas* self = malloc(sizeof(Canvas));
    if(NULL == self) {
        return NULL;
    }

    unsigned char* framebuf
        = framebuf_create(width, height);
        // = malloc(height * width * sizeof(unsigned char));
    if (NULL == framebuf) {
        free(self);
        return NULL;
    }

    canvas_init(self, framebuf, width, height);

    return self;

}

CanvasOrientation canvas_get_orientation(
    const Canvas *c
) {
    if(NULL == c) {
        return CANVAS_PORTRAIT;
    }
    return c->orientation;
}

const char* canvas_get_orientation_str(const Canvas *c) {
    return canvas_orientation_str[c->orientation];
}

void canvas_clear(Canvas *c, unsigned char color) {
    if (NULL == c || NULL == c->buf) {
        return;
    }
    memset(c->buf, color, c->width * c->height);
    c->dirty = false;
}

void canvas_set_pixel(Canvas *c, Viewport *v, uint32_t x, uint32_t y, unsigned char value) {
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

    // Hard boundary clipping safety checks
    if (tx < c->width && ty < c->height) {
        c->buf[ty * c->width + tx] = value;
    }
}

void canvas_destroy(Canvas** c) {
    if (NULL != c && NULL != *c) {
        if (NULL != (*c)->buf) {
            free((*c)->buf);
        }
        free(*c);
        *c = NULL;
    }
}
