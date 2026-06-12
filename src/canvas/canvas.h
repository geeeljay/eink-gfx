#include <stdint.h>
#include <stdbool.h>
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

/* =========================================================================
 * Canvas Management Functions
 * =========================================================================
 */

Canvas* canvas_create(uint32_t width, uint32_t height);
void canvas_set_orientation(Canvas *c, CanvasOrientation orientation);
CanvasOrientation canvas_get_orientation(const Canvas *c);
const char* canvas_get_orientation_str(const Canvas *c);
void canvas_clear(Canvas *c, unsigned char color);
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

