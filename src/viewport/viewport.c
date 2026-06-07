#include <stdlib.h>
#include "viewport/viewport.h"

//Private
static const ViewportOrientation compute_viewport_orientation(
      const int width
    , const int height
) {

    if (width > height) {
        return VIEWPORT_LANDSCAPE;
    }

    return VIEWPORT_PORTRAIT;

}

Viewport* viewport_create(
      int width
    , int height
    , int x
    , int y
) {

    Viewport *self
        = malloc(sizeof(Viewport));

    if (self == NULL) {
        return NULL;
    }

    self->width = width;
    self->height = height;
    self->x = x;
    self->y = y;
    self->orientation
        = compute_viewport_orientation(width, height);

    return self;

}

char* viewport_orientation_to_str(ViewportOrientation o) {
    const char* viewport_orientation_str[] = {
        "landscape",
        "portrait"
    };

    return viewport_orientation_str[o];
}

void viewport_destroy(Viewport **v) {
    if (NULL != v && NULL != *v) {
        free(*v);
        *v = NULL;
    }
}

