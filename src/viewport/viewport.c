#include <stdlib.h>
#include "viewport/viewport.h"

//Private
static ViewportOrientation compute_viewport_orientation(
      const uint32_t width
    , const uint32_t height
) {

    if (width > height) {
        return VIEWPORT_LANDSCAPE;
    }

    return VIEWPORT_PORTRAIT;

}

Viewport* viewport_create(
      uint32_t width
    , uint32_t height
    , uint32_t x
    , uint32_t y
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
    char* viewport_orientation_str[] = {
        "landscape",
        "portrait"
    };

    /* Validate enum range to prevent array overflow */
    if (o >= VIEWPORT_LANDSCAPE && o <= VIEWPORT_PORTRAIT) {
        return viewport_orientation_str[o];
    }
    return "unknown";
}

void viewport_destroy(Viewport **v) {
    if (NULL != v && NULL != *v) {
        free(*v);
        *v = NULL;
    }
}

ViewportOrientation viewport_get_orientation(const Viewport *v) {
    if (NULL == v) {
        return VIEWPORT_PORTRAIT;
    }
    return v->orientation;
}

void viewport_set_orientation(Viewport *v, ViewportOrientation orientation) {
    if (NULL != v) {
        v->orientation = orientation;
    }
}

