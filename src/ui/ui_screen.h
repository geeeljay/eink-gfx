#ifndef UI_SCREEN_H
#define UI_SCREEN_H

#include "core/types.h"

/* =========================================================================
 * UIScreen Management Functions
 * =========================================================================
 */

/**
 * Initialize a UIScreen struct.
 * 
 * Sets all fields to default values (zero).
 * 
 * @param screen The UIScreen to initialize
 */
void ui_screen_init(UIScreen *screen);

/**
 * Calculate the layout of all elements on the screen (Pass 1).
 * 
 * Computes virtual_y and height for each element based on their type
 * and content. This is the first pass of the two-pass rendering approach.
 * 
 * For title elements: height is FONT_CHAR_HEIGHT
 * For pill elements: height is FONT_CHAR_HEIGHT + padding
 * For text elements: height is calculated based on word wrapping
 * 
 * @param screen The UIScreen to calculate layout for
 * @param viewport_width The width of the viewport (used for text wrapping)
 */
void calculate_screen_layout(UIScreen *screen, uint32_t viewport_width);

/**
 * Render the screen by drawing visible elements (Pass 2).
 * 
 * Draws only elements that are visible within the viewport, taking into
 * account the scroll offset. This is the second pass of the two-pass approach.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the visible region
 * @param screen The UIScreen to render
 */
void render_screen(Canvas *c, const Viewport *v, const UIScreen *screen);

/**
 * Scroll the screen by a delta amount.
 * 
 * Adjusts the scroll_y offset, clamping it to valid range [0, total_y].
 * Positive delta scrolls down, negative delta scrolls up.
 * 
 * @param screen The UIScreen to scroll
 * @param delta The amount to scroll (can be positive or negative)
 */
void ui_screen_scroll(UIScreen *screen, int delta);

#endif // UI_SCREEN_H
