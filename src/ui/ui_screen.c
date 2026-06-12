#include <stddef.h>
#include "ui_screen.h"
#include "ui_element.h"
#include "canvas/canvas.h"

/* =========================================================================
 * Screen Initialization (R-033)
 * =========================================================================
 */

void ui_screen_init(UIScreen *screen) {
    if (NULL == screen) {
        return;
    }
    
    screen->element_count = 0;
    screen->scroll_y = 0;
    screen->total_y = 0;
    
    /* Initialize all elements to zero */
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        screen->elements[i].draw = NULL;
        screen->elements[i].local_x = 0;
        screen->elements[i].virtual_y = 0;
        screen->elements[i].width = 0;
        screen->elements[i].height = 0;
        screen->elements[i].data.title.string = NULL;
    }
}

/* =========================================================================
 * Layout Calculation (Pass 1) (R-034)
 * =========================================================================
 */

/**
 * Calculate the height of a single line of text.
 */
static int get_element_height(const UIElement *el, uint32_t viewport_width) {
    if (NULL == el) {
        return 0;
    }
    
    if (el->draw == draw_title_element || el->draw == NULL) {
        /* Title elements have a fixed height */
        return FONT_CHAR_HEIGHT;
    } else if (el->draw == draw_pill_element) {
        /* Pill elements have padding */
        return FONT_CHAR_HEIGHT + 4; /* 2 pixels padding on top and bottom */
    } else if (el->draw == draw_text_element) {
        /* Text elements need height calculation based on wrapping */
        if (el->data.text.body_text != NULL) {
            /* Declare the function prototype here since it's in ui_element.c */
            int calculate_text_height(const char *text, int max_width);
            int text_width = el->width > 0 ? el->width : (int)viewport_width;
            return calculate_text_height(el->data.text.body_text, text_width);
        }
        return FONT_CHAR_HEIGHT;
    }
    
    /* Default height */
    return FONT_CHAR_HEIGHT;
}

void calculate_screen_layout(UIScreen *screen, uint32_t viewport_width) {
    if (NULL == screen) {
        return;
    }
    
    int current_y = 0;
    
    /* Reset total_y before recalculating */
    screen->total_y = 0;
    
    for (int i = 0; i < screen->element_count; i++) {
        UIElement *el = &screen->elements[i];
        
        if (NULL == el) {
            continue;
        }
        
        /* Store the starting y position (virtual_y is world space) */
        el->virtual_y = current_y;
        
        /* Calculate element height */
        el->height = get_element_height(el, viewport_width);
        
        /* Update current_y for next element */
        current_y += el->height;
    }
    
    /* Set total_y to the total height of all elements */
    screen->total_y = current_y;
}

/* =========================================================================
 * Screen Rendering (Pass 2) (R-035)
 * =========================================================================
 */

/**
 * Check if an element is visible in the viewport.
 * 
 * An element is visible if any part of it overlaps with the viewport.
 * 
 * @param el The element to check
 * @param screen_y The screen-space y coordinate of the element
 * @param viewport_height The height of the viewport
 * @param scroll_y The current scroll offset
 * @return true if the element is visible, false otherwise
 */
static bool is_element_visible(const UIElement *el, int screen_y, 
                               uint32_t viewport_height, int scroll_y) {
    if (NULL == el) {
        return false;
    }
    
    /* Calculate element bounds in screen space */
    int element_top = screen_y - scroll_y;
    int element_bottom = screen_y + (int)el->height - scroll_y;
    
    /* Check if element overlaps with viewport */
    if (element_bottom < 0) {
        /* Element is above viewport */
        return false;
    }
    
    if (element_top >= (int)viewport_height) {
        /* Element is below viewport */
        return false;
    }
    
    /* Element is visible (at least partially) */
    return true;
}

void render_screen(Canvas *c, const Viewport *v, const UIScreen *screen) {
    if (NULL == c || NULL == c->buf || NULL == v || NULL == screen) {
        return;
    }
    
    /* Clear the canvas first */
    canvas_clear(c, 0);
    
    for (int i = 0; i < screen->element_count; i++) {
        const UIElement *el = &screen->elements[i];
        
        if (NULL == el || NULL == el->draw) {
            continue;
        }
        
        /* Check if element is visible */
        if (!is_element_visible(el, el->virtual_y, v->height, screen->scroll_y)) {
            continue;
        }
        
        /* Calculate screen-space y position (virtual_y - scroll_y) */
        int screen_y = el->virtual_y - screen->scroll_y;
        
        /* Call the element's draw function */
        el->draw(c, v, el, screen_y);
    }
    
    /* Mark canvas as dirty after rendering */
    c->dirty = true;
}

/* =========================================================================
 * Screen Scrolling (R-036)
 * =========================================================================
 */

void ui_screen_scroll(UIScreen *screen, int delta) {
    if (NULL == screen) {
        return;
    }
    
    int new_scroll_y = screen->scroll_y + delta;
    
    /* Clamp to minimum (0) */
    if (new_scroll_y < 0) {
        new_scroll_y = 0;
    }
    
    /* Clamp to maximum (total_y - viewport_height) */
    /* Note: We don't have viewport_height here, so we use total_y as the max */
    /* In practice, scroll_y should not exceed total_y */
    if (new_scroll_y > screen->total_y) {
        new_scroll_y = screen->total_y;
    }
    
    screen->scroll_y = new_scroll_y;
}
