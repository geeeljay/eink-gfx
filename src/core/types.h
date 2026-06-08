#ifndef CORE_TYPES_H
#define CORE_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/* Include Canvas and Viewport types to avoid forward declaration issues */
#include "canvas/canvas.h"
#include "viewport/viewport.h"

/*
 * Core Types for E-Ink Graphics Library
 * 
 * DIVERGENCE NOTE: Per docs/todo.md, this implementation diverges from
 * docs/plan.md in the following ways:
 * 
 * 1. Orientation Enums: plan.md specifies a shared Orientation enum with
 *    ORIENTATION_PORTRAIT and ORIENTATION_LANDSCAPE values. However, per user
 *    decision documented in todo.md Section 6.1, we use Domain-Driven Design
 *    (DDD) with compile-time safety: each class (Canvas, Viewport) has its
 *    own enum type. This prevents mixing orientations between different
 *    component types at compile time.
 *    - Canvas uses: CanvasOrientation (CANVAS_PORTRAIT, CANVAS_LANDSCAPE)
 *    - Viewport uses: ViewportOrientation (VIEWPORT_PORTRAIT, VIEWPORT_LANDSCAPE)
 * 
 * 2. Pixel Buffer Type: plan.md uses uint8_t* for pixel buffers, but
 *    docs/buffer_arch.md clarifies that unsigned char is functionally
 *    equivalent to uint8_t on ARM/embedded Linux targets and is the
 *    conventional choice for graphics programming. The existing Canvas
 *    struct in src/canvas/canvas.h uses unsigned char* buf, which is
 *    compliant with both the technical requirements and industry
 *    conventions for pixel data.
 */

/* =========================================================================
 * Constants
 * =========================================================================
 */

/** Maximum number of UI elements per screen */
#define MAX_ELEMENTS 32

/** Font character dimensions (in pixels) for monospace font */
#define FONT_CHAR_WIDTH 8
#define FONT_CHAR_HEIGHT 8

/* =========================================================================
 * Forward Declarations
 * =========================================================================
 */

struct UIElement;

/* =========================================================================
 * Function Pointer Types
 * =========================================================================
 */

/**
 * Draw function type for UI elements.
 * 
 * This is a polymorphic function pointer that allows different UI element
 * types to have different rendering behavior while being stored in a
 * unified array.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the visible region
 * @param el The UI element to draw
 * @param screen_y The y-coordinate in screen space (after scroll offset)
 */
typedef void (*DrawFunc)(Canvas *c, const Viewport *v, 
                         const struct UIElement *el, int screen_y);

/* =========================================================================
 * UI Element Types
 * =========================================================================
 */

/**
 * UIElement - Polymorphic UI component
 * 
 * Represents a single drawable element on the screen. Uses a function
 * pointer (DrawFunc) to implement different drawing behaviors for different
 * element types (title, pill, text).
 */
typedef struct UIElement {
    DrawFunc draw;      /**< Virtual method pointer for drawing */
    int32_t local_x;    /**< Offset relative to viewport horizontal origin */
    int32_t virtual_y;  /**< Calculated by layout pass (World Space) */
    int32_t width;      /**< Explicit layout bounding box constraint width */
    int32_t height;     /**< Calculated dynamically by layout pass */
    
    /**
     * Data union - holds type-specific data for different element types.
     * This allows storing different data types in a unified struct.
     */
    union {
        struct { const char *string; } title;
        struct { const char *label; } pill;
        struct { const char *body_text; } text;
    } data;
} UIElement;

/* =========================================================================
 * UI Screen Types
 * =========================================================================
 */

/**
 * UIScreen - Container for UI elements with layout and scroll management
 * 
 * Holds a collection of UIElements and manages their layout, scrolling,
 * and rendering. The screen uses a two-pass approach:
 * - Pass 1: calculate_screen_layout() - computes virtual_y and height for each element
 * - Pass 2: render_screen() - draws only visible elements with visibility culling
 */
typedef struct {
    UIElement elements[MAX_ELEMENTS];  /**< Array of UI elements */
    int32_t element_count;               /**< Number of elements currently in use */
    int32_t scroll_y;                    /**< Viewport scroll offset tracking variable */
    int32_t total_y;                     /**< Total document height computed inside Pass 1 */
} UIScreen;

#endif // CORE_TYPES_H
