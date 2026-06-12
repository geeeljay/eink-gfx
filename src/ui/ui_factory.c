#include <stddef.h>
#include "ui_factory.h"
#include "ui_element.h"

/* =========================================================================
 * Factory Functions (R-037, R-038, R-039, R-040)
 * =========================================================================
 */

UIElement ui_factory_create_title(const char *text, int32_t width) {
    UIElement el = {0};
    
    el.draw = draw_title_element;
    el.local_x = 0;
    el.virtual_y = 0;
    el.width = width;
    el.height = 0; /* Will be calculated by layout pass */
    el.data.title.string = text;
    
    return el;
}

UIElement ui_factory_create_pill(const char *label, int32_t width) {
    UIElement el = {0};
    
    el.draw = draw_pill_element;
    el.local_x = 0;
    el.virtual_y = 0;
    el.width = width;
    el.height = 0; /* Will be calculated by layout pass */
    el.data.pill.label = label;
    
    return el;
}

UIElement ui_factory_create_text(const char *text, int32_t width) {
    UIElement el = {0};
    
    el.draw = draw_text_element;
    el.local_x = 0;
    el.virtual_y = 0;
    el.width = width;
    el.height = 0; /* Will be calculated by layout pass */
    el.data.text.body_text = text;
    
    return el;
}

bool ui_factory_add_element(UIScreen *screen, UIElement element, int32_t local_x) {
    if (NULL == screen) {
        return false;
    }
    
    if (screen->element_count >= MAX_ELEMENTS) {
        /* Screen is full */
        return false;
    }
    
    /* Copy the element to the screen's array */
    screen->elements[screen->element_count] = element;
    
    /* Set the local_x position for this element */
    screen->elements[screen->element_count].local_x = local_x;
    
    /* Increment the element count */
    screen->element_count++;
    
    return true;
}
