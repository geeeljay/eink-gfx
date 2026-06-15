#include <stdint.h>
#include <stdbool.h>
#include "viewport/viewport.h"

#ifndef CANVAS_H
#define CANVAS_H

/**
 * Canvas orientation modes.
 * Defines how the canvas data is laid out in memory.
 */
typedef enum {
    CANVAS_LANDSCAPE,    /**< Canvas is wider than tall */
    CANVAS_PORTRAIT,     /**< Canvas is taller than wide */
    CANVAS_ORIENTATION_COUNT /**< Number of valid orientation values */
} CanvasOrientation;

/**
 * Canvas structure.
 * 
 * Represents a drawable area with a pixel buffer.
 * The buffer is a 1D array of unsigned char values (0-255) representing pixel intensities.
 * Pixels are stored in row-major order: row 0, row 1, ..., row height-1.
 */
typedef struct {
    unsigned char *buf;      /**< Pixel buffer (row-major order) */
    uint32_t width;           /**< Width in pixels */
    uint32_t height;          /**< Height in pixels */
    CanvasOrientation orientation; /**< Current orientation */
    bool dirty;               /**< True if canvas has been modified since last clear */
} Canvas;

/* =========================================================================
 * Canvas Management Functions
 * =========================================================================
 */

/**
 * Create a new canvas with the specified dimensions.
 * 
 * Allocates memory for both the Canvas struct and its pixel buffer.
 * The buffer is initialized to zero (black).
 * 
 * @param width The width of the canvas in pixels (must be > 0)
 * @param height The height of the canvas in pixels (must be > 0)
 * @return Pointer to the created Canvas, or NULL on failure
 */
Canvas* canvas_create(uint32_t width, uint32_t height);

/**
 * Set the orientation of a canvas.
 * 
 * Changes how coordinate transformations are applied to the canvas.
 * 
 * @param c The canvas to modify (must not be NULL)
 * @param orientation The new orientation
 */
void canvas_set_orientation(Canvas *c, CanvasOrientation orientation);

/**
 * Get the current orientation of a canvas.
 * 
 * @param c The canvas to query (can be NULL)
 * @return The current orientation (CANVAS_PORTRAIT if c is NULL)
 */
CanvasOrientation canvas_get_orientation(const Canvas *c);

/**
 * Get a string representation of a canvas orientation.
 * 
 * @param c The canvas to query (can be NULL)
 * @return String name of the orientation, or NULL if c is NULL, "unknown" if invalid
 */
const char* canvas_get_orientation_str(const Canvas *c);

/**
 * Clear the canvas to a single color.
 * 
 * Sets all pixels in the canvas buffer to the specified value.
 * 
 * @param c The canvas to clear (must not be NULL, must have valid buf)
 * @param color The pixel value to set (0-255)
 */
void canvas_clear(Canvas *c, unsigned char color);

/**
 * Destroy a canvas and free its resources.
 * 
 * Frees both the pixel buffer and the Canvas struct itself.
 * Sets the pointer to NULL after freeing to prevent dangling pointer issues.
 * 
 * @param c Pointer to the Canvas pointer to destroy (can be NULL)
 */
void canvas_destroy(Canvas **c);

/* =========================================================================
 * Low-Level Graphics Primitives (Epic 2)
 * 
 * DIVERGENCE NOTE: Per docs/buffer_arch.md, pixel values use unsigned char
 * instead of uint8_t as specified in docs/plan.md. Both are functionally
 * equivalent on ARM/embedded Linux targets, but unsigned char is the
 * conventional choice for graphics programming and provides better
 * strict aliasing compliance.
 * =========================================================================
 */

/**
 * Draw a single pixel on the canvas with viewport coordinate transformation.
 * 
 * Transforms the logical coordinates (x,y) through the viewport's coordinate
 * system (including rotation) and clips to canvas boundaries.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the transformation and visible region
 * @param x The x-coordinate in viewport space (can be negative)
 * @param y The y-coordinate in viewport space (can be negative)
 * @param value The pixel value (0-255) to set
 */
void draw_pixel(Canvas *c, const Viewport *v, int x, int y, unsigned char value);

/**
 * Draw a filled rectangle on the canvas.
 * 
 * Uses draw_pixel() for each pixel in the rectangle.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the transformation and visible region
 * @param x The x-coordinate of the top-left corner in viewport space
 * @param y The y-coordinate of the top-left corner in viewport space
 * @param w The width of the rectangle in pixels
 * @param h The height of the rectangle in pixels
 * @param value The pixel value (0-255) to fill with
 */
void draw_rect(Canvas *c, const Viewport *v, int x, int y, int w, int h, unsigned char value);

/**
 * Draw a rectangle outline (border only) on the canvas.
 * 
 * Draws only the perimeter of the rectangle, leaving the interior untouched.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the transformation and visible region
 * @param x The x-coordinate of the top-left corner in viewport space
 * @param y The y-coordinate of the top-left corner in viewport space
 * @param w The width of the rectangle in pixels
 * @param h The height of the rectangle in pixels
 * @param value The pixel value (0-255) to draw the outline with
 */
void draw_rect_outline(Canvas *c, const Viewport *v, int x, int y, int w, int h, unsigned char value);

/**
 * Draw a mock string on the canvas.
 * 
 * Draws each character as a filled rectangle (mock representation).
 * This is a placeholder for actual font rendering.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the transformation and visible region
 * @param str The string to draw (not null-terminated, uses len parameter)
 * @param x The x-coordinate of the start position in viewport space
 * @param y The y-coordinate of the start position in viewport space
 * @param len The number of characters to draw from str
 */
void draw_mock_string(Canvas *c, const Viewport *v, const char *str, int x, int y, int len);

/**
 * Set a single pixel on the canvas (legacy function).
 * 
 * This function maintains backward compatibility with existing code.
 * For new code, prefer draw_pixel() which uses const Viewport*.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the transformation and visible region
 * @param x The x-coordinate in viewport space
 * @param y The y-coordinate in viewport space
 * @param color The pixel value (0-255) to set
 */
void canvas_set_pixel(Canvas *c, Viewport *v, uint32_t x, uint32_t y, unsigned char color);

#endif // CANVAS_H

