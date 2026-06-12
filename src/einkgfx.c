#include "einkgfx.h"
#include <stddef.h>

/* =========================================================================
 * Library Metadata
 * =========================================================================
 */

const char* einkgfx_version(void) {
    return "0.0.0-DEV";
}

const char* einkgfx_name(void) {
    return "einkgfx";
}

/* =========================================================================
 * Library Initialization and Cleanup
 * =========================================================================
 */

bool einkgfx_init(void) {
    /* Currently no initialization needed for this library */
    /* In the future, this might initialize display hardware, etc. */
    return true;
}

void einkgfx_shutdown(void) {
    /* Currently no cleanup needed for this library */
    /* In the future, this might cleanup display hardware, etc. */
}

/* =========================================================================
 * Full Pipeline Convenience Functions
 * =========================================================================
 */

bool einkgfx_pipeline_create(Canvas **canvas_out, Viewport **viewport_out, 
                            UIScreen *screen, uint32_t width, uint32_t height) {
    if (NULL == canvas_out || NULL == viewport_out) {
        return false;
    }
    
    /* Create canvas */
    Canvas *canvas = canvas_create(width, height);
    if (NULL == canvas) {
        return false;
    }
    
    /* Create viewport */
    Viewport *viewport = viewport_create(width, height, 0, 0);
    if (NULL == viewport) {
        canvas_destroy(&canvas);
        return false;
    }
    
    /* Initialize screen (stack-allocated by caller) */
    if (NULL != screen) {
        ui_screen_init(screen);
    }
    
    *canvas_out = canvas;
    *viewport_out = viewport;
    
    return true;
}

void einkgfx_pipeline_destroy(Canvas **canvas, Viewport **viewport, UIScreen *screen) {
    if (NULL != canvas && NULL != *canvas) {
        canvas_destroy(canvas);
    }
    if (NULL != viewport && NULL != *viewport) {
        viewport_destroy(viewport);
    }
    /* Screen is stack-allocated, not destroyed */
    (void)screen; /* Suppress unused parameter warning */
}

/**
 * Helper function to build a UI screen from a static data source.
 * 
 * This creates UI elements from the data source entries and adds them
 * to the screen using the factory functions.
 * 
 * @param screen The UIScreen to populate
 * @param data_source The StaticDataSource to build from
 */
static void build_screen_from_data_source(UIScreen *screen, 
                                         const StaticDataSource *data_source) {
    if (NULL == screen || NULL == data_source) {
        return;
    }
    
    int32_t count = static_data_source_get_entry_count(data_source);
    
    for (int32_t i = 0; i < count; i++) {
        const StaticDataEntry *entry = static_data_source_get_entry(data_source, i);
        if (NULL == entry) {
            continue;
        }
        
        /* Add title if present */
        if (NULL != entry->title) {
            UIElement title_el = ui_factory_create_title(entry->title, 0);
            ui_factory_add_element(screen, title_el, 4);
        }
        
        /* Add time as a pill if present */
        if (NULL != entry->time) {
            UIElement pill_el = ui_factory_create_pill(entry->time, 72);
            ui_factory_add_element(screen, pill_el, 4);
        }
        
        /* Add body text if present */
        if (NULL != entry->body) {
            UIElement text_el = ui_factory_create_text(entry->body, 112);
            ui_factory_add_element(screen, text_el, 8);
        }
    }
}

void einkgfx_render_data_source(Canvas *c, const Viewport *v, UIScreen *screen, 
                                const StaticDataSource *data_source) {
    if (NULL == c || NULL == v || NULL == screen || NULL == data_source) {
        return;
    }
    
    /* Clear the canvas first */
    canvas_clear(c, 0);
    
    /* Build the screen from the data source */
    build_screen_from_data_source(screen, data_source);
    
    /* Pass 1: Calculate layout */
    calculate_screen_layout(screen, v->width);
    
    /* Pass 2: Render */
    render_screen(c, v, screen);
}
