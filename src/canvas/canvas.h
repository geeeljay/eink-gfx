#include <stdint.h>
#include <stdbool.h>
#include <stdint.h>
#include "viewport/viewport.h"

#ifndef CANVAS_H
#define CANVAS_H

typedef enum {
    CANVAS_LANDSCAPE,
    CANVAS_PORTRAIT
} CanvasOrientation;

typedef struct {
    unsigned char *buf;
    uint32_t width;
    uint32_t height;
    CanvasOrientation orientation;
    bool dirty;
} Canvas;

Canvas* canvas_create(uint32_t width, uint32_t height);
void canvas_set_orientation(Canvas *c, CanvasOrientation orientation);
CanvasOrientation canvas_get_orientation(const Canvas *c);
const char* canvas_get_orientation_str(const Canvas *c);
void canvas_clear(Canvas *c, unsigned char color);
void canvas_set_pixel(Canvas *c, Viewport *v, uint32_t x, uint32_t y, unsigned char color);
void canvas_destroy(Canvas **c);

#endif // CANVAS_H

