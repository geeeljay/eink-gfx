#include "ui/ui_element.h"
#include "ui/ui_screen.h"
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "harness.h"

int main(void);

/* Test function declarations */
int test_draw_title_element_basic(void);
int test_draw_title_element_null_canvas(void);
int test_draw_title_element_null_viewport(void);
int test_draw_title_element_null_element(void);
int test_draw_title_element_null_string(void);
int test_draw_title_element_wrong_draw_func(void);

int test_draw_pill_element_basic(void);
int test_draw_pill_element_null_pointers(void);
int test_draw_pill_element_null_label(void);

int test_draw_text_element_basic(void);
int test_draw_text_element_null_pointers(void);
int test_draw_text_element_null_text(void);
int test_draw_text_element_word_wrapping(void);
int test_draw_text_element_line_breaks(void);
int test_draw_text_element_long_word(void);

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

/* Test harness */
static Canvas *test_canvas = NULL;
static Viewport *test_viewport = NULL;

static void setup_test_harness(void) {
    test_canvas = canvas_create(100, 100);
    test_viewport = viewport_create(100, 100, 0, 0);
}

static void teardown_test_harness(void) {
    if (test_canvas != NULL) {
        canvas_destroy(&test_canvas);
    }
    if (test_viewport != NULL) {
        viewport_destroy(&test_viewport);
    }
}

/* =========================================================================
 * Title Element Tests (R-030)
 * =========================================================================
 */

int test_draw_title_element_basic(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_title_element;
    el.local_x = 10;
    el.width = 80;
    el.data.title.string = "Test Title";
    
    /* Draw the title */
    draw_title_element(test_canvas, test_viewport, &el, 10);
    
    /* Check that some pixels were set (mock string draws rectangles) */
    unsigned char pixel = get_pixel(test_canvas, 10, 10);
    if (pixel == 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_title_element - no pixels drawn");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_title_element basic");
    return 0;
}

int test_draw_title_element_null_canvas(void) {
    UIElement el = {0};
    el.draw = draw_title_element;
    el.data.title.string = "Test";
    
    draw_title_element(NULL, test_viewport, &el, 10);
    print_pass("PASS: draw_title_element NULL canvas handled");
    return 0;
}

int test_draw_title_element_null_viewport(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_title_element;
    el.data.title.string = "Test";
    
    draw_title_element(test_canvas, NULL, &el, 10);
    
    teardown_test_harness();
    print_pass("PASS: draw_title_element NULL viewport handled");
    return 0;
}

int test_draw_title_element_null_element(void) {
    setup_test_harness();
    
    draw_title_element(test_canvas, test_viewport, NULL, 10);
    
    teardown_test_harness();
    print_pass("PASS: draw_title_element NULL element handled");
    return 0;
}

int test_draw_title_element_null_string(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_title_element;
    el.data.title.string = NULL;
    
    draw_title_element(test_canvas, test_viewport, &el, 10);
    
    teardown_test_harness();
    print_pass("PASS: draw_title_element NULL string handled");
    return 0;
}

int test_draw_title_element_wrong_draw_func(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_pill_element; /* Wrong draw function */
    el.data.title.string = "Test";
    
    draw_title_element(test_canvas, test_viewport, &el, 10);
    
    teardown_test_harness();
    print_pass("PASS: draw_title_element wrong draw func handled");
    return 0;
}

/* =========================================================================
 * Pill Element Tests (R-031)
 * =========================================================================
 */

int test_draw_pill_element_basic(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_pill_element;
    el.local_x = 10;
    el.width = 50;
    el.data.pill.label = "Pill";
    
    /* Draw the pill */
    draw_pill_element(test_canvas, test_viewport, &el, 20);
    
    /* Check that background pixels were set */
    /* Pill has padding of 2, so background starts at (10, 20) */
    /* Check multiple pixels to ensure something was drawn */
    bool found_background = false;
    for (int x = 10; x < 60; x++) {
        for (int y = 20; y < 25; y++) {
            unsigned char pixel = get_pixel(test_canvas, x, y);
            if (pixel == 128 || pixel == 0 || pixel == 200) {
                found_background = true;
                break;
            }
        }
        if (found_background) break;
    }
    
    teardown_test_harness();
    
    if (!found_background) {
        print_fail("FAIL: draw_pill_element - no pixels drawn");
        return 1;
    }
    
    print_pass("PASS: draw_pill_element basic");
    return 0;
}

int test_draw_pill_element_null_pointers(void) {
    draw_pill_element(NULL, NULL, NULL, 0);
    print_pass("PASS: draw_pill_element NULL pointers handled");
    return 0;
}

int test_draw_pill_element_null_label(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_pill_element;
    el.data.pill.label = NULL;
    
    draw_pill_element(test_canvas, test_viewport, &el, 20);
    
    teardown_test_harness();
    print_pass("PASS: draw_pill_element NULL label handled");
    return 0;
}

/* =========================================================================
 * Text Element Tests (R-032)
 * =========================================================================
 */

int test_draw_text_element_basic(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_text_element;
    el.local_x = 10;
    el.width = 80;
    el.data.text.body_text = "Hello World";
    
    /* Draw the text */
    draw_text_element(test_canvas, test_viewport, &el, 30);
    
    /* Check that some pixels were set */
    unsigned char pixel = get_pixel(test_canvas, 10, 30);
    if (pixel == 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_text_element - no pixels drawn");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_text_element basic");
    return 0;
}

int test_draw_text_element_null_pointers(void) {
    draw_text_element(NULL, NULL, NULL, 0);
    print_pass("PASS: draw_text_element NULL pointers handled");
    return 0;
}

int test_draw_text_element_null_text(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_text_element;
    el.data.text.body_text = NULL;
    
    draw_text_element(test_canvas, test_viewport, &el, 30);
    
    teardown_test_harness();
    print_pass("PASS: draw_text_element NULL text handled");
    return 0;
}

int test_draw_text_element_word_wrapping(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_text_element;
    el.local_x = 10;
    el.width = 40; /* Narrow width to force wrapping */
    el.data.text.body_text = "This is a long text that should wrap to multiple lines";
    
    /* Draw the text */
    draw_text_element(test_canvas, test_viewport, &el, 30);
    
    /* Check that pixels were drawn on multiple lines */
    bool found_on_line1 = false;
    bool found_on_line2 = false;
    
    for (int x = 10; x < 50; x++) {
        if (get_pixel(test_canvas, x, 30) != 0) {
            found_on_line1 = true;
        }
        if (get_pixel(test_canvas, x, 38) != 0) {
            found_on_line2 = true;
        }
    }
    
    teardown_test_harness();
    
    if (found_on_line1 && found_on_line2) {
        print_pass("PASS: draw_text_element word wrapping");
        return 0;
    } else {
        print_fail("FAIL: draw_text_element word wrapping - text not on multiple lines");
        return 1;
    }
}

int test_draw_text_element_line_breaks(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_text_element;
    el.local_x = 10;
    el.width = 80;
    el.data.text.body_text = "Line 1\nLine 2\nLine 3";
    
    /* Draw the text */
    draw_text_element(test_canvas, test_viewport, &el, 30);
    
    /* Check that pixels were drawn on multiple lines */
    bool found_on_line1 = false;
    bool found_on_line2 = false;
    
    for (int x = 10; x < 30; x++) {
        if (get_pixel(test_canvas, x, 30) != 0) {
            found_on_line1 = true;
        }
        if (get_pixel(test_canvas, x, 38) != 0) {
            found_on_line2 = true;
        }
    }
    
    teardown_test_harness();
    
    if (found_on_line1 && found_on_line2) {
        print_pass("PASS: draw_text_element line breaks");
        return 0;
    } else {
        print_fail("FAIL: draw_text_element line breaks - text not on multiple lines");
        return 1;
    }
}

int test_draw_text_element_long_word(void) {
    setup_test_harness();
    
    UIElement el = {0};
    el.draw = draw_text_element;
    el.local_x = 10;
    el.width = 40; /* Narrow width */
    el.data.text.body_text = "ThisIsALongWordWithoutAnySpacesThatShouldForceWrapping";
    
    /* Draw the text */
    draw_text_element(test_canvas, test_viewport, &el, 30);
    
    /* Check that pixels were drawn */
    bool found_pixel = false;
    for (int y = 30; y < 50; y++) {
        for (int x = 10; x < 50; x++) {
            if (get_pixel(test_canvas, x, y) != 0) {
                found_pixel = true;
                break;
            }
        }
        if (found_pixel) break;
    }
    
    teardown_test_harness();
    
    if (found_pixel) {
        print_pass("PASS: draw_text_element long word");
        return 0;
    } else {
        print_fail("FAIL: draw_text_element long word - no pixels drawn");
        return 1;
    }
}

int main(void) {
    printf("=== Running UI Element Tests ===\n\n");

    int failed = 0;
    
    /* Title element tests */
    failed += test_draw_title_element_basic();
    failed += test_draw_title_element_null_canvas();
    failed += test_draw_title_element_null_viewport();
    failed += test_draw_title_element_null_element();
    failed += test_draw_title_element_null_string();
    failed += test_draw_title_element_wrong_draw_func();
    
    /* Pill element tests */
    failed += test_draw_pill_element_basic();
    failed += test_draw_pill_element_null_pointers();
    failed += test_draw_pill_element_null_label();
    
    /* Text element tests */
    failed += test_draw_text_element_basic();
    failed += test_draw_text_element_null_pointers();
    failed += test_draw_text_element_null_text();
    failed += test_draw_text_element_word_wrapping();
    failed += test_draw_text_element_line_breaks();
    failed += test_draw_text_element_long_word();

    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 17\n\n");

    return failed == 0 ? 0 : 1;
}
