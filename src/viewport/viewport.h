#include <stdint.h>

#ifndef VIEWPORT_H
#define VIEWPORT_H

typedef enum {
    VIEWPORT_LANDSCAPE,
    VIEWPORT_PORTRAIT
} ViewportOrientation;

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t x;
    uint32_t y;
    ViewportOrientation orientation;
} Viewport;

Viewport* viewport_create(uint32_t width, uint32_t height, uint32_t x, uint32_t y);
void viewport_destroy(Viewport **v);

ViewportOrientation viewport_get_orientation(const Viewport *v);
void viewport_set_orientation(Viewport *v, ViewportOrientation orientation);
char* viewport_orientation_to_str(ViewportOrientation o);

#endif //VIEWPORT_H

