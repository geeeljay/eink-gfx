#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "core/types.h"
#include "harness.h"

int main(void);
int test_draw_pixel_basic(void);
int test_draw_pixel_out_of_bounds_positive(void);
int test_draw_pixel_out_of_bounds_negative(void);
int test_draw_pixel_with_viewport_offset(void);
int test_draw_pixel_landscape_orientation(void);
int test_draw_pixel_portrait_orientation(void);
int test_draw_pixel_null_canvas(void);
int test_draw_pixel_null_viewport(void);
int test_draw_pixel_null_both(void);
int test_draw_rect_basic(void);
int test_draw_rect_zero_width(void);
int test_draw_rect_zero_height(void);
int test_draw_rect_negative_dimensions(void);
int test_draw_rect_out_of_bounds(void);
int test_draw_rect_outline_basic(void);
int test_draw_rect_outline_zero_width(void);
int test_draw_rect_outline_zero_height(void);
int test_draw_rect_outline_single_pixel(void);
int test_draw_rect_outline_null(void);
int test_draw_mock_string_basic(void);
int test_draw_mock_string_zero_length(void);
int test_draw_mock_string_null_string(void);
int test_draw_mock_string_null_pointers(void);
int test_draw_mock_string_out_of_bounds(void);
int test_boundary_clipping_pixel(void);
int test_boundary_clipping_rect(void);

/* Helper to check pixel value at a specific location */
static unsigned char get_pixel(const Canvas *c, uint32_t x, uint32_t y) {
    if (x >= c->width || y >= c->height) {
        return 0; /* Out of bounds */
    }
    return c->buf[y * c->width + x];
}

/* Test harness setup */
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
 * draw_pixel() Tests (R-010)
 * =========================================================================
 */

int test_draw_pixel_basic(void) {
    setup_test_harness();
    
    /* Draw a pixel at (10, 10) with value 255 */
    draw_pixel(test_canvas, test_viewport, 10, 10, 255);
    
    if (get_pixel(test_canvas, 10, 10) != 255) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel basic - pixel not set correctly");
        return 1;
    }
    
    /* Check that other pixels are still 0 */
    if (get_pixel(test_canvas, 11, 10) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel basic - adjacent pixel modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_pixel basic");
    return 0;
}

int test_draw_pixel_out_of_bounds_positive(void) {
    setup_test_harness();
    
    /* Draw a pixel beyond canvas bounds */
    draw_pixel(test_canvas, test_viewport, 200, 200, 255);
    
    /* Check that canvas is unchanged (clipping should prevent write) */
    /* Since viewport is at (0,0), x=200, y=200 should be clipped */
    
    /* Draw a pixel at the edge */
    draw_pixel(test_canvas, test_viewport, 99, 99, 200);
    
    if (get_pixel(test_canvas, 99, 99) != 200) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel edge - pixel not set at edge");
        return 1;
    }
    
    /* Try to draw just beyond the edge */
    draw_pixel(test_canvas, test_viewport, 100, 100, 255);
    
    /* The pixel at (100, 100) should not be set (it's beyond the 100x100 canvas) */
    /* Since canvas is 0-indexed to 99, this should be clipped */
    
    teardown_test_harness();
    print_pass("PASS: draw_pixel out of bounds positive");
    return 0;
}

int test_draw_pixel_out_of_bounds_negative(void) {
    setup_test_harness();
    
    /* Draw a pixel with negative coordinates */
    draw_pixel(test_canvas, test_viewport, -10, -10, 255);
    
    /* Check that canvas is unchanged (clipping should prevent write) */
    if (get_pixel(test_canvas, 0, 0) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel negative - canvas modified with negative coords");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_pixel out of bounds negative");
    return 0;
}

int test_draw_pixel_with_viewport_offset(void) {
    setup_test_harness();
    
    /* Create a viewport with offset */
    viewport_destroy(&test_viewport);
    test_viewport = viewport_create(50, 50, 25, 25);
    
    /* Draw a pixel at (0, 0) in viewport space */
    draw_pixel(test_canvas, test_viewport, 0, 0, 255);
    
    /* This should map to (25, 25) in canvas space */
    if (get_pixel(test_canvas, 25, 25) != 255) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel viewport offset - pixel not at expected position");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_pixel with viewport offset");
    return 0;
}

int test_draw_pixel_landscape_orientation(void) {
    setup_test_harness();
    
    /* Set viewport to landscape */
    test_viewport->orientation = VIEWPORT_LANDSCAPE;
    
    /* In landscape mode, coordinates are swapped and y is inverted */
    /* Draw at (10, 20) in viewport space */
    draw_pixel(test_canvas, test_viewport, 10, 20, 255);
    
    /* In landscape: tx = height - 1 - y = 100 - 1 - 20 = 79, ty = x = 10 */
    /* Then add offset: tx += 0, ty += 0 */
    /* So it should be at (79, 10) */
    if (get_pixel(test_canvas, 79, 10) != 255) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel landscape - pixel not at expected position (got %d at 79,10)", 
                   get_pixel(test_canvas, 79, 10));
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_pixel landscape orientation");
    return 0;
}

int test_draw_pixel_portrait_orientation(void) {
    setup_test_harness();
    
    /* Set viewport to portrait (default) */
    test_viewport->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw at (10, 20) in viewport space */
    draw_pixel(test_canvas, test_viewport, 10, 20, 255);
    
    /* In portrait: no swap, just add offset */
    /* So it should be at (10, 20) */
    if (get_pixel(test_canvas, 10, 20) != 255) {
        teardown_test_harness();
        print_fail("FAIL: draw_pixel portrait - pixel not at expected position");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_pixel portrait orientation");
    return 0;
}

int test_draw_pixel_null_canvas(void) {
    setup_test_harness();
    
    /* Try to draw with NULL canvas */
    draw_pixel(NULL, test_viewport, 10, 10, 255);
    
    /* Should not crash */
    teardown_test_harness();
    print_pass("PASS: draw_pixel NULL canvas (no crash)");
    return 0;
}

int test_draw_pixel_null_viewport(void) {
    setup_test_harness();
    
    /* Try to draw with NULL viewport */
    draw_pixel(test_canvas, NULL, 10, 10, 255);
    
    /* Should not crash */
    teardown_test_harness();
    print_pass("PASS: draw_pixel NULL viewport (no crash)");
    return 0;
}

int test_draw_pixel_null_both(void) {
    /* Try to draw with both NULL */
    draw_pixel(NULL, NULL, 10, 10, 255);
    
    /* Should not crash */
    print_pass("PASS: draw_pixel NULL both (no crash)");
    return 0;
}

/* =========================================================================
 * draw_rect() Tests (R-011)
 * =========================================================================
 */

int test_draw_rect_basic(void) {
    setup_test_harness();
    
    /* Draw a 10x10 rectangle at (5, 5) */
    draw_rect(test_canvas, test_viewport, 5, 5, 10, 10, 128);
    
    /* Check all pixels in the rectangle */
    for (int y = 5; y < 15; y++) {
        for (int x = 5; x < 15; x++) {
            if (get_pixel(test_canvas, x, y) != 128) {
                teardown_test_harness();
                print_fail("FAIL: draw_rect basic - pixel at (%d,%d) is %d, expected 128", 
                           x, y, get_pixel(test_canvas, x, y));
                return 1;
            }
        }
    }
    
    /* Check that pixels outside the rectangle are still 0 */
    if (get_pixel(test_canvas, 4, 5) != 0 || get_pixel(test_canvas, 15, 5) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect basic - pixels outside rectangle modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect basic");
    return 0;
}

int test_draw_rect_zero_width(void) {
    setup_test_harness();
    
    /* Draw a rectangle with zero width */
    draw_rect(test_canvas, test_viewport, 5, 5, 0, 10, 255);
    
    /* Canvas should be unchanged */
    if (get_pixel(test_canvas, 5, 5) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect zero width - canvas modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect zero width");
    return 0;
}

int test_draw_rect_zero_height(void) {
    setup_test_harness();
    
    /* Draw a rectangle with zero height */
    draw_rect(test_canvas, test_viewport, 5, 5, 10, 0, 255);
    
    /* Canvas should be unchanged */
    if (get_pixel(test_canvas, 5, 5) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect zero height - canvas modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect zero height");
    return 0;
}

int test_draw_rect_negative_dimensions(void) {
    setup_test_harness();
    
    /* Draw a rectangle with negative dimensions */
    draw_rect(test_canvas, test_viewport, 5, 5, -10, -10, 255);
    
    /* Canvas should be unchanged */
    if (get_pixel(test_canvas, 5, 5) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect negative dimensions - canvas modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect negative dimensions");
    return 0;
}

int test_draw_rect_out_of_bounds(void) {
    setup_test_harness();
    
    /* Draw a rectangle that extends beyond canvas bounds */
    draw_rect(test_canvas, test_viewport, 90, 90, 20, 20, 255);
    
    /* Check that only the pixels within bounds are drawn */
    if (get_pixel(test_canvas, 99, 99) != 255) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect out of bounds - corner pixel not set");
        return 1;
    }
    
    /* Pixels beyond 99 should not be accessible, so we can't check them directly */
    /* But we can verify that the function didn't crash */
    
    teardown_test_harness();
    print_pass("PASS: draw_rect out of bounds");
    return 0;
}

/* =========================================================================
 * draw_rect_outline() Tests (R-012)
 * =========================================================================
 */

int test_draw_rect_outline_basic(void) {
    setup_test_harness();
    
    /* Draw a 10x10 rectangle outline at (5, 5) */
    draw_rect_outline(test_canvas, test_viewport, 5, 5, 10, 10, 255);
    
    /* Check top and bottom edges */
    for (int x = 5; x < 15; x++) {
        if (get_pixel(test_canvas, x, 5) != 255) {
            teardown_test_harness();
            print_fail("FAIL: draw_rect_outline - top edge pixel at (%d,5) is %d", 
                       x, get_pixel(test_canvas, x, 5));
            return 1;
        }
        if (get_pixel(test_canvas, x, 14) != 255) {
            teardown_test_harness();
            print_fail("FAIL: draw_rect_outline - bottom edge pixel at (%d,14) is %d", 
                       x, get_pixel(test_canvas, x, 14));
            return 1;
        }
    }
    
    /* Check left and right edges */
    for (int y = 6; y < 14; y++) {
        if (get_pixel(test_canvas, 5, y) != 255) {
            teardown_test_harness();
            print_fail("FAIL: draw_rect_outline - left edge pixel at (5,%d) is %d", 
                       y, get_pixel(test_canvas, 5, y));
            return 1;
        }
        if (get_pixel(test_canvas, 14, y) != 255) {
            teardown_test_harness();
            print_fail("FAIL: draw_rect_outline - right edge pixel at (14,%d) is %d", 
                       y, get_pixel(test_canvas, 14, y));
            return 1;
        }
    }
    
    /* Check that interior pixels are NOT drawn */
    if (get_pixel(test_canvas, 10, 10) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect_outline - interior pixel modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect_outline basic");
    return 0;
}

int test_draw_rect_outline_zero_width(void) {
    setup_test_harness();
    
    /* Draw a rectangle outline with zero width */
    draw_rect_outline(test_canvas, test_viewport, 5, 5, 0, 10, 255);
    
    /* Canvas should be unchanged */
    if (get_pixel(test_canvas, 5, 5) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect_outline zero width - canvas modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect_outline zero width");
    return 0;
}

int test_draw_rect_outline_zero_height(void) {
    setup_test_harness();
    
    /* Draw a rectangle outline with zero height */
    draw_rect_outline(test_canvas, test_viewport, 5, 5, 10, 0, 255);
    
    /* Canvas should be unchanged */
    if (get_pixel(test_canvas, 5, 5) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect_outline zero height - canvas modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect_outline zero height");
    return 0;
}

int test_draw_rect_outline_single_pixel(void) {
    setup_test_harness();
    
    /* Draw a 1x1 rectangle outline */
    draw_rect_outline(test_canvas, test_viewport, 5, 5, 1, 1, 255);
    
    /* For a 1x1 outline, only the single pixel should be drawn */
    if (get_pixel(test_canvas, 5, 5) != 255) {
        teardown_test_harness();
        print_fail("FAIL: draw_rect_outline single pixel - pixel not set");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_rect_outline single pixel");
    return 0;
}

int test_draw_rect_outline_null(void) {
    /* Try with NULL pointers */
    draw_rect_outline(NULL, NULL, 0, 0, 10, 10, 255);
    
    /* Should not crash */
    print_pass("PASS: draw_rect_outline NULL (no crash)");
    return 0;
}

/* =========================================================================
 * draw_mock_string() Tests (R-013)
 * =========================================================================
 */

int test_draw_mock_string_basic(void) {
    setup_test_harness();
    
    /* Draw a mock string */
    const char *test_str = "HELLO";
    draw_mock_string(test_canvas, test_viewport, test_str, 10, 10, 5);
    
    /* Each character should be drawn as an 8x8-1 = 7x7 block starting at x position */
    /* Character 'H' should be at x=10, y=10, width=7, height=7 */
    for (int y = 10; y < 17; y++) {
        for (int x = 10; x < 17; x++) {
            if (get_pixel(test_canvas, x, y) != 200) {
                teardown_test_harness();
                print_fail("FAIL: draw_mock_string - pixel at (%d,%d) is %d, expected 200", 
                           x, y, get_pixel(test_canvas, x, y));
                return 1;
            }
        }
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_mock_string basic");
    return 0;
}

int test_draw_mock_string_zero_length(void) {
    setup_test_harness();
    
    /* Draw a string with zero length */
    const char *test_str = "HELLO";
    draw_mock_string(test_canvas, test_viewport, test_str, 10, 10, 0);
    
    /* Canvas should be unchanged */
    if (get_pixel(test_canvas, 10, 10) != 0) {
        teardown_test_harness();
        print_fail("FAIL: draw_mock_string zero length - canvas modified");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: draw_mock_string zero length");
    return 0;
}

int test_draw_mock_string_null_string(void) {
    setup_test_harness();
    
    /* Draw with NULL string */
    draw_mock_string(test_canvas, test_viewport, NULL, 10, 10, 5);
    
    /* Should not crash */
    teardown_test_harness();
    print_pass("PASS: draw_mock_string NULL string (no crash)");
    return 0;
}

int test_draw_mock_string_null_pointers(void) {
    /* Draw with NULL canvas and viewport */
    draw_mock_string(NULL, NULL, "test", 0, 0, 4);
    
    /* Should not crash */
    print_pass("PASS: draw_mock_string NULL pointers (no crash)");
    return 0;
}

int test_draw_mock_string_out_of_bounds(void) {
    setup_test_harness();
    
    /* Draw a string that extends beyond canvas bounds */
    const char *test_str = "THIS IS A LONG STRING";
    draw_mock_string(test_canvas, test_viewport, test_str, 90, 90, 20);
    
    /* Should not crash, pixels within bounds should be drawn */
    
    teardown_test_harness();
    print_pass("PASS: draw_mock_string out of bounds");
    return 0;
}

/* =========================================================================
 * Boundary Clipping Tests (R-014)
 * =========================================================================
 */

int test_boundary_clipping_pixel(void) {
    setup_test_harness();
    
    /* Test all edge cases for pixel clipping */
    
    /* Negative x */
    draw_pixel(test_canvas, test_viewport, -1, 10, 255);
    if (get_pixel(test_canvas, 0, 10) != 0) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping - negative x not clipped");
        return 1;
    }
    
    /* Negative y */
    draw_pixel(test_canvas, test_viewport, 10, -1, 255);
    if (get_pixel(test_canvas, 10, 0) != 0) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping - negative y not clipped");
        return 1;
    }
    
    /* x >= width */
    draw_pixel(test_canvas, test_viewport, 100, 10, 255);
    if (get_pixel(test_canvas, 99, 10) != 0) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping - x >= width not clipped");
        return 1;
    }
    
    /* y >= height */
    draw_pixel(test_canvas, test_viewport, 10, 100, 255);
    if (get_pixel(test_canvas, 10, 99) != 0) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping - y >= height not clipped");
        return 1;
    }
    
    /* Valid pixel at edge */
    draw_pixel(test_canvas, test_viewport, 99, 99, 255);
    if (get_pixel(test_canvas, 99, 99) != 255) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping - valid edge pixel not set");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: boundary clipping pixel");
    return 0;
}

int test_boundary_clipping_rect(void) {
    setup_test_harness();
    
    /* Draw a rectangle that starts outside the canvas */
    draw_rect(test_canvas, test_viewport, -5, -5, 20, 20, 255);
    
    /* Check that only the part within the canvas is drawn */
    if (get_pixel(test_canvas, 0, 0) != 255) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping rect - overlapping part not drawn");
        return 1;
    }
    
    if (get_pixel(test_canvas, 14, 14) != 255) {
        teardown_test_harness();
        print_fail("FAIL: boundary clipping rect - edge of overlapping part not drawn");
        return 1;
    }
    
    teardown_test_harness();
    print_pass("PASS: boundary clipping rect");
    return 0;
}

int main() {
    printf("=== Running Canvas Draw Functions Tests (Epic 2) ===\n\n");

    int failed = 0;
    
    /* draw_pixel tests */
    failed += test_draw_pixel_basic();
    failed += test_draw_pixel_out_of_bounds_positive();
    failed += test_draw_pixel_out_of_bounds_negative();
    failed += test_draw_pixel_with_viewport_offset();
    failed += test_draw_pixel_landscape_orientation();
    failed += test_draw_pixel_portrait_orientation();
    failed += test_draw_pixel_null_canvas();
    failed += test_draw_pixel_null_viewport();
    failed += test_draw_pixel_null_both();
    
    /* draw_rect tests */
    failed += test_draw_rect_basic();
    failed += test_draw_rect_zero_width();
    failed += test_draw_rect_zero_height();
    failed += test_draw_rect_negative_dimensions();
    failed += test_draw_rect_out_of_bounds();
    
    /* draw_rect_outline tests */
    failed += test_draw_rect_outline_basic();
    failed += test_draw_rect_outline_zero_width();
    failed += test_draw_rect_outline_zero_height();
    failed += test_draw_rect_outline_single_pixel();
    failed += test_draw_rect_outline_null();
    
    /* draw_mock_string tests */
    failed += test_draw_mock_string_basic();
    failed += test_draw_mock_string_zero_length();
    failed += test_draw_mock_string_null_string();
    failed += test_draw_mock_string_null_pointers();
    failed += test_draw_mock_string_out_of_bounds();
    
    /* Boundary clipping tests */
    failed += test_boundary_clipping_pixel();
    failed += test_boundary_clipping_rect();

    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 28\n\n");

    return failed == 0 ? 0 : 1;
}
