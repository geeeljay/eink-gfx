#include "ui/ui_screen.h"
#include "ui/ui_factory.h"
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "harness.h"

int main(void);

/* Test function declarations */
int test_ui_screen_init(void);
int test_ui_screen_init_null(void);

int test_calculate_screen_layout_basic(void);
int test_calculate_screen_layout_null(void);
int test_calculate_screen_layout_multiple_elements(void);
int test_calculate_screen_layout_title_height(void);
int test_calculate_screen_layout_pill_height(void);
int test_calculate_screen_layout_text_height(void);

int test_render_screen_basic(void);
int test_render_screen_null_pointers(void);
int test_render_screen_visibility_culling(void);
int test_render_screen_partial_visibility(void);

int test_ui_screen_scroll_positive(void);
int test_ui_screen_scroll_negative(void);
int test_ui_screen_scroll_clamp_max(void);
int test_ui_screen_scroll_clamp_min(void);
int test_ui_screen_scroll_null(void);

/* Helper to check pixel value */
static unsigned char get_pixel(const Canvas *c, uint32_t x, uint32_t y) {
    if (NULL == c || NULL == c->buf) {
        return 0;
    }
    if (x >= c->width || y >= c->height) {
        return 0;
    }
    return c->buf[y * c->width + x];
}

/* =========================================================================
 * Screen Initialization Tests (R-033)
 * =========================================================================
 */

int test_ui_screen_init(void) {
    UIScreen screen;
    
    ui_screen_init(&screen);
    
    if (screen.element_count != 0) {
        print_fail("FAIL: ui_screen_init - element_count not zero");
        return 1;
    }
    if (screen.scroll_y != 0) {
        print_fail("FAIL: ui_screen_init - scroll_y not zero");
        return 1;
    }
    if (screen.total_y != 0) {
        print_fail("FAIL: ui_screen_init - total_y not zero");
        return 1;
    }
    
    print_pass("PASS: ui_screen_init");
    return 0;
}

int test_ui_screen_init_null(void) {
    ui_screen_init(NULL);
    print_pass("PASS: ui_screen_init NULL handled");
    return 0;
}

/* =========================================================================
 * Layout Calculation Tests (R-034)
 * =========================================================================
 */

int test_calculate_screen_layout_basic(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Add a title element */
    UIElement title = ui_factory_create_title("Test", 80);
    ui_factory_add_element(&screen, title, 0);
    
    calculate_screen_layout(&screen, 100);
    
    if (screen.total_y != FONT_CHAR_HEIGHT) {
        print_fail("FAIL: calculate_screen_layout - total_y incorrect for single title");
        return 1;
    }
    if (screen.elements[0].virtual_y != 0) {
        print_fail("FAIL: calculate_screen_layout - virtual_y not zero for first element");
        return 1;
    }
    if (screen.elements[0].height != FONT_CHAR_HEIGHT) {
        print_fail("FAIL: calculate_screen_layout - height incorrect for title");
        return 1;
    }
    
    print_pass("PASS: calculate_screen_layout basic");
    return 0;
}

int test_calculate_screen_layout_null(void) {
    calculate_screen_layout(NULL, 100);
    print_pass("PASS: calculate_screen_layout NULL handled");
    return 0;
}

int test_calculate_screen_layout_multiple_elements(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Add multiple elements */
    ui_factory_add_element(&screen, ui_factory_create_title("Title", 80), 0);
    ui_factory_add_element(&screen, ui_factory_create_pill("Pill", 50), 0);
    ui_factory_add_element(&screen, ui_factory_create_text("Text", 80), 0);
    
    calculate_screen_layout(&screen, 100);
    
    if (screen.element_count != 3) {
        print_fail("FAIL: calculate_screen_layout - element_count incorrect");
        return 1;
    }
    
    /* Check that elements have been assigned heights and virtual_y values */
    if (screen.elements[0].height <= 0) {
        print_fail("FAIL: calculate_screen_layout - first element height not set");
        return 1;
    }
    if (screen.elements[1].height <= 0) {
        print_fail("FAIL: calculate_screen_layout - second element height not set");
        return 1;
    }
    if (screen.elements[2].height <= 0) {
        print_fail("FAIL: calculate_screen_layout - third element height not set");
        return 1;
    }
    
    if (screen.total_y <= 0) {
        print_fail("FAIL: calculate_screen_layout - total_y not calculated");
        return 1;
    }
    
    print_pass("PASS: calculate_screen_layout multiple elements");
    return 0;
}

int test_calculate_screen_layout_title_height(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    ui_factory_add_element(&screen, ui_factory_create_title("Test", 80), 0);
    
    calculate_screen_layout(&screen, 100);
    
    if (screen.elements[0].height != FONT_CHAR_HEIGHT) {
        print_fail("FAIL: calculate_screen_layout - title height incorrect");
        return 1;
    }
    
    print_pass("PASS: calculate_screen_layout title height");
    return 0;
}

int test_calculate_screen_layout_pill_height(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    ui_factory_add_element(&screen, ui_factory_create_pill("Test", 50), 0);
    
    calculate_screen_layout(&screen, 100);
    
    /* Pill should have height of FONT_CHAR_HEIGHT + 4 (padding) */
    if (screen.elements[0].height != FONT_CHAR_HEIGHT + 4) {
        print_fail("FAIL: calculate_screen_layout - pill height incorrect (got %d, expected %d)",
                   screen.elements[0].height, FONT_CHAR_HEIGHT + 4);
        return 1;
    }
    
    print_pass("PASS: calculate_screen_layout pill height");
    return 0;
}

int test_calculate_screen_layout_text_height(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    ui_factory_add_element(&screen, ui_factory_create_text("Test", 80), 0);
    
    calculate_screen_layout(&screen, 100);
    
    /* Text should have at least FONT_CHAR_HEIGHT */
    if (screen.elements[0].height < FONT_CHAR_HEIGHT) {
        print_fail("FAIL: calculate_screen_layout - text height too small");
        return 1;
    }
    
    print_pass("PASS: calculate_screen_layout text height");
    return 0;
}

/* =========================================================================
 * Screen Rendering Tests (R-035)
 * =========================================================================
 */

int test_render_screen_basic(void) {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 100, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Add elements */
    ui_factory_add_element(&screen, ui_factory_create_title("Title", 80), 10);
    calculate_screen_layout(&screen, 100);
    
    /* Render */
    render_screen(c, v, &screen);
    
    /* Check that canvas is not all zeros */
    bool found_pixel = false;
    for (int y = 0; y < 100; y++) {
        for (int x = 0; x < 100; x++) {
            if (get_pixel(c, x, y) != 0) {
                found_pixel = true;
                break;
            }
        }
        if (found_pixel) break;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    
    if (!found_pixel) {
        print_fail("FAIL: render_screen - no pixels drawn");
        return 1;
    }
    
    print_pass("PASS: render_screen basic");
    return 0;
}

int test_render_screen_null_pointers(void) {
    render_screen(NULL, NULL, NULL);
    print_pass("PASS: render_screen NULL pointers handled");
    return 0;
}

int test_render_screen_visibility_culling(void) {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(50, 50, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Add elements that will be scrolled out of view */
    ui_factory_add_element(&screen, ui_factory_create_title("Title1", 80), 10);
    ui_factory_add_element(&screen, ui_factory_create_title("Title2", 80), 10);
    calculate_screen_layout(&screen, 50);
    
    /* Scroll down so first element is out of view */
    screen.scroll_y = 100;
    
    /* Render */
    render_screen(c, v, &screen);
    
    /* Check that canvas is mostly clear (elements culled) */
    int pixel_count = 0;
    for (int y = 0; y < 50; y++) {
        for (int x = 0; x < 50; x++) {
            if (get_pixel(c, x, y) != 0) {
                pixel_count++;
            }
        }
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    
    /* Should have few or no pixels if culling works */
    if (pixel_count > 100) {
        print_fail("FAIL: render_screen visibility culling - too many pixels drawn");
        return 1;
    }
    
    print_pass("PASS: render_screen visibility culling");
    return 0;
}

int test_render_screen_partial_visibility(void) {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 100, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Add a tall text element */
    ui_factory_add_element(&screen, ui_factory_create_text("Line1\nLine2\nLine3", 80), 10);
    calculate_screen_layout(&screen, 100);
    
    /* Scroll to show only middle line */
    screen.scroll_y = FONT_CHAR_HEIGHT;
    
    /* Render */
    render_screen(c, v, &screen);
    
    /* Check that some pixels were drawn in the middle of the screen */
    bool found_in_middle = false;
    for (int y = FONT_CHAR_HEIGHT; y < FONT_CHAR_HEIGHT * 2; y++) {
        for (int x = 10; x < 90; x++) {
            if (get_pixel(c, x, y) != 0) {
                found_in_middle = true;
                break;
            }
        }
        if (found_in_middle) break;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    
    if (!found_in_middle) {
        print_fail("FAIL: render_screen partial visibility - no pixels in middle");
        return 1;
    }
    
    print_pass("PASS: render_screen partial visibility");
    return 0;
}

/* =========================================================================
 * Screen Scrolling Tests (R-036)
 * =========================================================================
 */

int test_ui_screen_scroll_positive(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    screen.scroll_y = 0;
    screen.total_y = 1000; /* Set a large total_y so clamping doesn't affect */
    ui_screen_scroll(&screen, 10);
    
    if (screen.scroll_y != 10) {
        print_fail("FAIL: ui_screen_scroll positive - scroll_y is %d, expected 10", screen.scroll_y);
        return 1;
    }
    
    print_pass("PASS: ui_screen_scroll positive");
    return 0;
}

int test_ui_screen_scroll_negative(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    screen.scroll_y = 10;
    screen.total_y = 1000; /* Set a large total_y so clamping doesn't affect */
    ui_screen_scroll(&screen, -5);
    
    if (screen.scroll_y != 5) {
        print_fail("FAIL: ui_screen_scroll negative - scroll_y is %d, expected 5", screen.scroll_y);
        return 1;
    }
    
    print_pass("PASS: ui_screen_scroll negative");
    return 0;
}

int test_ui_screen_scroll_clamp_max(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    screen.total_y = 100;
    screen.scroll_y = 50;
    ui_screen_scroll(&screen, 100);
    
    if (screen.scroll_y != 100) {
        print_fail("FAIL: ui_screen_scroll clamp max - scroll_y not clamped to 100");
        return 1;
    }
    
    print_pass("PASS: ui_screen_scroll clamp max");
    return 0;
}

int test_ui_screen_scroll_clamp_min(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    screen.scroll_y = 10;
    ui_screen_scroll(&screen, -20);
    
    if (screen.scroll_y != 0) {
        print_fail("FAIL: ui_screen_scroll clamp min - scroll_y not clamped to 0");
        return 1;
    }
    
    print_pass("PASS: ui_screen_scroll clamp min");
    return 0;
}

int test_ui_screen_scroll_null(void) {
    ui_screen_scroll(NULL, 10);
    print_pass("PASS: ui_screen_scroll NULL handled");
    return 0;
}

int main(void) {
    printf("=== Running UI Screen Tests ===\n\n");

    int failed = 0;
    
    /* Screen initialization tests */
    failed += test_ui_screen_init();
    failed += test_ui_screen_init_null();
    
    /* Layout calculation tests */
    failed += test_calculate_screen_layout_basic();
    failed += test_calculate_screen_layout_null();
    failed += test_calculate_screen_layout_multiple_elements();
    failed += test_calculate_screen_layout_title_height();
    failed += test_calculate_screen_layout_pill_height();
    failed += test_calculate_screen_layout_text_height();
    
    /* Rendering tests */
    failed += test_render_screen_basic();
    failed += test_render_screen_null_pointers();
    failed += test_render_screen_visibility_culling();
    failed += test_render_screen_partial_visibility();
    
    /* Scrolling tests */
    failed += test_ui_screen_scroll_positive();
    failed += test_ui_screen_scroll_negative();
    failed += test_ui_screen_scroll_clamp_max();
    failed += test_ui_screen_scroll_clamp_min();
    failed += test_ui_screen_scroll_null();

    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 19\n\n");

    return failed == 0 ? 0 : 1;
}
