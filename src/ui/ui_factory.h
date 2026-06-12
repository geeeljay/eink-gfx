#ifndef UI_FACTORY_H
#define UI_FACTORY_H

#include "core/types.h"

/* =========================================================================
 * Factory Functions for UI Elements
 * 
 * These functions create UIElement instances with the appropriate
 * draw function pre-configured and data populated.
 * =========================================================================
 */

/**
 * Create a title element.
 * 
 * Creates a UIElement configured as a title with the specified text.
 * Titles are typically used for screen headers.
 * 
 * @param text The title text (will be copied to element data)
 * @param width The width constraint for the title (0 for auto)
 * @return A UIElement configured as a title
 */
UIElement ui_factory_create_title(const char *text, int32_t width);

/**
 * Create a pill element.
 * 
 * Creates a UIElement configured as a pill with the specified label.
 * Pills are typically used for tags or status indicators.
 * 
 * @param label The pill label text
 * @param width The width constraint for the pill (0 for auto)
 * @return A UIElement configured as a pill
 */
UIElement ui_factory_create_pill(const char *label, int32_t width);

/**
 * Create a text element.
 * 
 * Creates a UIElement configured as text with the specified body text.
 * Text elements support word wrapping based on the element width.
 * 
 * @param text The body text
 * @param width The width constraint for text wrapping (0 for viewport width)
 * @return A UIElement configured as text
 */
UIElement ui_factory_create_text(const char *text, int32_t width);

/**
 * Add an element to a screen.
 * 
 * Adds a UIElement to a UIScreen, copying the element data.
 * Returns false if the screen is full (MAX_ELEMENTS reached).
 * 
 * @param screen The UIScreen to add the element to
 * @param element The UIElement to add
 * @param local_x The x-coordinate offset for this element
 * @return true if element was added successfully, false otherwise
 */
bool ui_factory_add_element(UIScreen *screen, UIElement element, int32_t local_x);

#endif // UI_FACTORY_H
