#ifndef UI_ELEMENT_H
#define UI_ELEMENT_H

#include "core/types.h"

/* =========================================================================
 * UI Element Draw Functions
 * =========================================================================
 */

/**
 * Draw a title element on the canvas.
 * 
 * Renders a title element with appropriate styling. Titles are typically
 * bold/large text at the top of the screen.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the visible region
 * @param el The UI element to draw (must have data.title.string set)
 * @param screen_y The y-coordinate in screen space (after scroll offset)
 */
void draw_title_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y);

/**
 * Draw a pill element on the canvas.
 * 
 * Renders a pill-shaped element (rounded rectangle) with a label.
 * Pills are typically used for tags, badges, or status indicators.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the visible region
 * @param el The UI element to draw (must have data.pill.label set)
 * @param screen_y The y-coordinate in screen space (after scroll offset)
 */
void draw_pill_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y);

/**
 * Draw a text element on the canvas.
 * 
 * Renders a text element with word wrapping support.
 * Handles line breaks and long words without spaces.
 * 
 * @param c The canvas to draw on
 * @param v The viewport defining the visible region
 * @param el The UI element to draw (must have data.text.body_text set)
 * @param screen_y The y-coordinate in screen space (after scroll offset)
 */
void draw_text_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y);

#endif // UI_ELEMENT_H
