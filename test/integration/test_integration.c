#include "einkgfx.h"
#include "data/data_source.h"
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "ui/ui_screen.h"
#include "ui/ui_factory.h"
#include "harness.h"

int main(void);

/* Test function declarations */
int test_full_pipeline_basic(void);
int test_full_pipeline_with_data_source(void);
int test_full_pipeline_scrolling(void);
int test_full_pipeline_memory_cleanup(void);
int test_full_pipeline_null_handling(void);
int test_full_pipeline_orientation(void);
int test_full_pipeline_multiple_elements(void);
int test_library_version(void);
int test_library_init_shutdown(void);
int test_pipeline_create_destroy(void);

int main(void) {
    int passed = 0;
    int failed = 0;

    if (test_full_pipeline_basic() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_full_pipeline_with_data_source() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_full_pipeline_scrolling() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_full_pipeline_memory_cleanup() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_full_pipeline_null_handling() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_full_pipeline_orientation() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_full_pipeline_multiple_elements() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_library_version() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_library_init_shutdown() == 0) {
        passed++;
    } else {
        failed++;
    }

    if (test_pipeline_create_destroy() == 0) {
        passed++;
    } else {
        failed++;
    }

    printf("\n=== Integration Tests ===\n");
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);

    if (failed > 0) {
        return 1;
    }
    return 0;
}

/* =========================================================================
 * Helper Functions
 * =========================================================================
 */

/** Helper to count non-zero pixels on canvas (approx rendering check) */
static int count_nonzero_pixels(const Canvas *c) {
    if (NULL == c || NULL == c->buf) {
        return 0;
    }
    
    int count = 0;
    for (uint32_t y = 0; y < c->height; y++) {
        for (uint32_t x = 0; x < c->width; x++) {
            if (c->buf[y * c->width + x] != 0) {
                count++;
            }
        }
    }
    return count;
}

/* =========================================================================
 * Test Implementations
 * =========================================================================
 */

int test_full_pipeline_basic(void) {
    /* Test the basic pipeline: Canvas -> Viewport -> UIScreen -> UIElement -> Render */
    Canvas *canvas = canvas_create(100, 100);
    Viewport *viewport = viewport_create(100, 100, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_full_pipeline_basic: failed to create canvas or viewport");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Create and add a title element */
    UIElement title = ui_factory_create_title("TEST TITLE", 0);
    ui_factory_add_element(&screen, title, 10);
    
    /* Pass 1: Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    /* Verify layout was calculated */
    if (screen.total_y <= 0) {
        print_fail("test_full_pipeline_basic: total_y should be > 0 after layout");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Pass 2: Render */
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    
    /* Verify something was rendered */
    int non_zero = count_nonzero_pixels(canvas);
    if (non_zero == 0) {
        print_fail("test_full_pipeline_basic: no pixels were rendered");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    return 0;
}

int test_full_pipeline_with_data_source(void) {
    /* Test the full pipeline with Static Data Source */
    Canvas *canvas = canvas_create(128, 64);
    Viewport *viewport = viewport_create(128, 64, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_full_pipeline_with_data_source: failed to create components");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Create data source */
    StaticDataSource data_source;
    static_data_source_init(&data_source);
    static_data_source_add_entry(&data_source, "Daily Agenda", "09:30 AM", 
                                  "Sync with Core Engineering");
    
    /* Manually build screen from data source */
    if (data_source.entry_count > 0) {
        const StaticDataEntry *entry = static_data_source_get_entry(&data_source, 0);
        if (NULL != entry && NULL != entry->title) {
            UIElement title = ui_factory_create_title(entry->title, 0);
            ui_factory_add_element(&screen, title, 4);
        }
        if (NULL != entry && NULL != entry->time) {
            UIElement pill = ui_factory_create_pill(entry->time, 72);
            ui_factory_add_element(&screen, pill, 4);
        }
        if (NULL != entry && NULL != entry->body) {
            UIElement text = ui_factory_create_text(entry->body, 112);
            ui_factory_add_element(&screen, text, 8);
        }
    }
    
    /* Pass 1: Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    /* Pass 2: Render */
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    
    /* Verify rendering occurred */
    int non_zero = count_nonzero_pixels(canvas);
    if (non_zero == 0) {
        print_fail("test_full_pipeline_with_data_source: no pixels were rendered");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    return 0;
}

int test_full_pipeline_scrolling(void) {
    /* Test scrolling functionality in the pipeline */
    Canvas *canvas = canvas_create(100, 64);
    Viewport *viewport = viewport_create(100, 64, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_full_pipeline_scrolling: failed to create components");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Add multiple elements to create scrollable content */
    for (int i = 0; i < 10; i++) {
        char text[32];
        snprintf(text, sizeof(text), "Item %d", i);
        UIElement text_el = ui_factory_create_text(text, 100);
        ui_factory_add_element(&screen, text_el, 0);
    }
    
    /* Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    /* Verify total_y is greater than viewport height (scrollable) */
    if (screen.total_y <= (int32_t)viewport->height) {
        print_fail("test_full_pipeline_scrolling: content should be scrollable");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Test initial render */
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    
    /* Scroll down */
    ui_screen_scroll(&screen, 20);
    
    /* Verify scroll_y changed */
    if (screen.scroll_y != 20) {
        print_fail("test_full_pipeline_scrolling: scroll_y should be 20, got %d", screen.scroll_y);
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Re-render after scroll */
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    int non_zero_after = count_nonzero_pixels(canvas);
    
    /* Verify rendering still occurs after scrolling */
    if (non_zero_after == 0) {
        print_fail("test_full_pipeline_scrolling: no pixels rendered after scroll");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Test scroll clamping to max */
    /* Note: ui_screen_scroll clamps to [0, total_y] per kanban.md */
    ui_screen_scroll(&screen, screen.total_y);
    if (screen.scroll_y != screen.total_y) {
        print_fail("test_full_pipeline_scrolling: scroll should be clamped to total_y (got %d, expected %d)",
                   screen.scroll_y, screen.total_y);
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Test scroll clamping to min (0) */
    ui_screen_scroll(&screen, -100);
    if (screen.scroll_y != 0) {
        print_fail("test_full_pipeline_scrolling: scroll should be clamped to 0");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    return 0;
}

int test_full_pipeline_memory_cleanup(void) {
    /* Test that memory is properly cleaned up */
    Canvas *canvas = canvas_create(50, 50);
    Viewport *viewport = viewport_create(50, 50, 0, 0);
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_full_pipeline_memory_cleanup: failed to create components");
        return 1;
    }
    
    /* Create and destroy multiple times to test cleanup */
    for (int i = 0; i < 5; i++) {
        Canvas *temp_canvas = canvas_create(10, 10);
        Viewport *temp_viewport = viewport_create(10, 10, 0, 0);
        
        if (NULL == temp_canvas || NULL == temp_viewport) {
            print_fail("test_full_pipeline_memory_cleanup: failed in iteration %d", i);
            canvas_destroy(&temp_canvas);
            viewport_destroy(&temp_viewport);
            canvas_destroy(&canvas);
            viewport_destroy(&viewport);
            return 1;
        }
        
        canvas_destroy(&temp_canvas);
        viewport_destroy(&temp_viewport);
    }
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    
    return 0;
}

int test_full_pipeline_null_handling(void) {
    /* Test that NULL pointers are handled gracefully */
    
    /* Test render_screen with NULL canvas */
    UIScreen screen;
    ui_screen_init(&screen);
    Viewport *viewport = viewport_create(100, 100, 0, 0);
    render_screen(NULL, viewport, &screen); /* Should not crash */
    
    /* Test render_screen with NULL viewport */
    Canvas *canvas = canvas_create(100, 100);
    render_screen(canvas, NULL, &screen); /* Should not crash */
    
    /* Test render_screen with NULL screen */
    render_screen(canvas, viewport, NULL); /* Should not crash */
    
    /* Test calculate_screen_layout with NULL */
    calculate_screen_layout(NULL, 100); /* Should not crash */
    
    /* Test ui_screen_scroll with NULL */
    ui_screen_scroll(NULL, 10); /* Should not crash */
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    
    return 0;
}

int test_full_pipeline_orientation(void) {
    /* Test rendering with different viewport orientations */
    Canvas *canvas = canvas_create(100, 100);
    Viewport *viewport = viewport_create(100, 100, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_full_pipeline_orientation: failed to create components");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Add a title element */
    UIElement title = ui_factory_create_title("ORIENTATION TEST", 0);
    ui_factory_add_element(&screen, title, 10);
    
    /* Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    /* Test PORTRAIT orientation */
    viewport_set_orientation(viewport, VIEWPORT_PORTRAIT);
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    int portrait_pixels = count_nonzero_pixels(canvas);
    
    if (portrait_pixels == 0) {
        print_fail("test_full_pipeline_orientation: no rendering in portrait mode");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Test LANDSCAPE orientation */
    viewport_set_orientation(viewport, VIEWPORT_LANDSCAPE);
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    int landscape_pixels = count_nonzero_pixels(canvas);
    
    if (landscape_pixels == 0) {
        print_fail("test_full_pipeline_orientation: no rendering in landscape mode");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    return 0;
}

int test_full_pipeline_multiple_elements(void) {
    /* Test rendering with multiple different element types */
    Canvas *canvas = canvas_create(128, 64);
    Viewport *viewport = viewport_create(128, 64, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_full_pipeline_multiple_elements: failed to create components");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Add various element types */
    UIElement title = ui_factory_create_title("MULTIPLE ELEMENTS", 0);
    ui_factory_add_element(&screen, title, 4);
    
    UIElement pill = ui_factory_create_pill("10:00 AM", 72);
    ui_factory_add_element(&screen, pill, 4);
    
    UIElement text1 = ui_factory_create_text("First line of text", 112);
    ui_factory_add_element(&screen, text1, 8);
    
    UIElement text2 = ui_factory_create_text("Second line of text that is longer", 112);
    ui_factory_add_element(&screen, text2, 8);
    
    /* Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    /* Verify we have multiple elements */
    if (screen.element_count < 4) {
        print_fail("test_full_pipeline_multiple_elements: should have 4 elements, got %d", 
                   screen.element_count);
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    /* Render */
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    
    /* Verify rendering */
    int non_zero = count_nonzero_pixels(canvas);
    if (non_zero == 0) {
        print_fail("test_full_pipeline_multiple_elements: no pixels were rendered");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        return 1;
    }
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    return 0;
}

int test_library_version(void) {
    const char *name = einkgfx_name();
    const char *version = einkgfx_version();
    
    if (NULL == name || NULL == version) {
        print_fail("test_library_version: name and version should not be NULL");
        return 1;
    }
    
    /* Verify version string is not empty */
    if (version[0] == '\0') {
        print_fail("test_library_version: version string should not be empty");
        return 1;
    }
    
    return 0;
}

int test_library_init_shutdown(void) {
    /* Test library initialization and shutdown */
    bool init_result = einkgfx_init();
    if (init_result != true) {
        print_fail("test_library_init_shutdown: init should return true");
        return 1;
    }
    
    /* Multiple init calls should be safe */
    init_result = einkgfx_init();
    if (init_result != true) {
        print_fail("test_library_init_shutdown: second init should return true");
        return 1;
    }
    
    einkgfx_shutdown();
    
    /* Multiple shutdown calls should be safe */
    einkgfx_shutdown();
    
    return 0;
}

int test_pipeline_create_destroy(void) {
    /* Test the convenience pipeline create/destroy functions */
    Canvas *canvas = NULL;
    Viewport *viewport = NULL;
    UIScreen screen;
    
    bool result = einkgfx_pipeline_create(&canvas, &viewport, &screen, 100, 100);
    if (result != true) {
        print_fail("test_pipeline_create_destroy: pipeline_create should return true");
        return 1;
    }
    
    if (NULL == canvas || NULL == viewport) {
        print_fail("test_pipeline_create_destroy: canvas and viewport should not be NULL");
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    /* Verify canvas properties */
    if (canvas->width != 100 || canvas->height != 100) {
        print_fail("test_pipeline_create_destroy: canvas dimensions incorrect");
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    /* Verify viewport properties */
    if (viewport->width != 100 || viewport->height != 100) {
        print_fail("test_pipeline_create_destroy: viewport dimensions incorrect");
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    /* Destroy pipeline */
    einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    
    /* Verify pointers are NULL after destroy */
    if (canvas != NULL || viewport != NULL) {
        print_fail("test_pipeline_create_destroy: pointers should be NULL after destroy");
        return 1;
    }
    
    return 0;
}
