#ifndef VIEWPORT_H
#define VIEWPORT_H

#include <stdint.h>

typedef enum {
    VIEWPORT_LANDSCAPE,
    VIEWPORT_PORTRAIT
} ViewportOrientation;

typedef struct {
    int width;
    int height;
    int x;
    int y;
    ViewportOrientation orientation;
} Viewport;

Viewport* viewport_create(int width, int height, int x, int y);
char* viewport_orientation_to_str(ViewportOrientation o);
void viewport_destroy(Viewport **v);

#endif //VIEWPORT_H

