#include <stdint.h>

#ifndef VIEWPORT_H
#define VIEWPORT_H

/**
 * Viewport orientation modes.
 * Defines the physical orientation of the display.
 */
typedef enum {
    VIEWPORT_LANDSCAPE,    /**< Display is in landscape mode (wider than tall) */
    VIEWPORT_PORTRAIT,     /**< Display is in portrait mode (taller than wide) */
    VIEWPORT_ORIENTATION_COUNT /**< Number of valid orientation values */
} ViewportOrientation;

/**
 * Viewport structure.
 * 
 * Defines a view into the canvas with coordinate transformation.
 * The viewport acts as a "camera" that determines which part of the canvas
 * is visible and how coordinates are transformed.
 */
typedef struct {
    uint32_t width;      /**< Width of the viewport in pixels */
    uint32_t height;     /**< Height of the viewport in pixels */
    uint32_t x;          /**< X offset of viewport within canvas */
    uint32_t y;          /**< Y offset of viewport within canvas */
    ViewportOrientation orientation; /**< Physical display orientation */
} Viewport;

/**
 * Create a new viewport with the specified parameters.
 * 
 * Allocates memory for the Viewport struct and initializes its fields.
 * The orientation is automatically computed based on width vs height.
 * 
 * @param width The width of the viewport in pixels
 * @param height The height of the viewport in pixels
 * @param x The x-offset within the canvas
 * @param y The y-offset within the canvas
 * @return Pointer to the created Viewport, or NULL on allocation failure
 */
Viewport* viewport_create(uint32_t width, uint32_t height, uint32_t x, uint32_t y);

/**
 * Destroy a viewport and free its memory.
 * 
 * Frees the Viewport struct and sets the pointer to NULL.
 * 
 * @param v Pointer to the Viewport pointer to destroy (can be NULL)
 */
void viewport_destroy(Viewport **v);

/**
 * Get the current orientation of a viewport.
 * 
 * @param v The viewport to query (can be NULL)
 * @return The current orientation (VIEWPORT_PORTRAIT if v is NULL)
 */
ViewportOrientation viewport_get_orientation(const Viewport *v);

/**
 * Set the orientation of a viewport.
 * 
 * @param v The viewport to modify (can be NULL, in which case this is a no-op)
 * @param orientation The new orientation to set
 */
void viewport_set_orientation(Viewport *v, ViewportOrientation orientation);

/**
 * Get a string representation of a viewport orientation.
 * 
 * @param o The orientation value to convert
 * @return String name of the orientation, or "unknown" if invalid
 */
char* viewport_orientation_to_str(ViewportOrientation o);

#endif //VIEWPORT_H

