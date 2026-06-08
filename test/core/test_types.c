#include "core/types.h"
#include "harness.h"

int main(void);
int test_max_elements_constant(void);
int test_font_char_constants(void);
int test_ui_element_struct_size(void);
int test_ui_element_fields(void);
int test_ui_screen_struct_size(void);
int test_ui_screen_fields(void);
int test_drawfunc_typedef(void);

/* Helper function for DrawFunc test */
static void test_draw_helper(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    (void)c; (void)v; (void)el; (void)screen_y;
}

/*
 * Test R-007: MAX_ELEMENTS constant (32 as per plan.md)
 */
int test_max_elements_constant(void) {
    if (MAX_ELEMENTS != 32) {
        print_fail("FAIL: MAX_ELEMENTS is %d, expected 32", MAX_ELEMENTS);
        return 1;
    }
    print_pass("PASS: MAX_ELEMENTS is 32");
    return 0;
}

/*
 * Test R-008: FONT_CHAR_WIDTH and FONT_CHAR_HEIGHT constants (8 each)
 */
int test_font_char_constants(void) {
    if (FONT_CHAR_WIDTH != 8) {
        print_fail("FAIL: FONT_CHAR_WIDTH is %d, expected 8", FONT_CHAR_WIDTH);
        return 1;
    }
    if (FONT_CHAR_HEIGHT != 8) {
        print_fail("FAIL: FONT_CHAR_HEIGHT is %d, expected 8", FONT_CHAR_HEIGHT);
        return 1;
    }
    print_pass("PASS: FONT_CHAR_WIDTH and FONT_CHAR_HEIGHT are both 8");
    return 0;
}

/*
 * Test R-004: UIElement struct has all required fields
 */
int test_ui_element_struct_size(void) {
    /*
     * UIElement should contain:
     * - DrawFunc draw (function pointer, typically 8 bytes on 64-bit)
     * - int32_t local_x (4 bytes)
     * - int32_t virtual_y (4 bytes)
     * - int32_t width (4 bytes)
     * - int32_t height (4 bytes)
     * - union data (largest member is const char*, typically 8 bytes)
     * 
     * Total: 8 + 4*4 + 8 = 32 bytes (with padding)
     */
    if (sizeof(UIElement) < 24) {
        print_fail("FAIL: UIElement is too small (%zu bytes)", sizeof(UIElement));
        return 1;
    }
    print_pass("PASS: UIElement size is %zu bytes", sizeof(UIElement));
    return 0;
}

/*
 * Test field offsets and existence
 */
int test_ui_element_fields(void) {
    UIElement el = {0};
    
    /* Test that we can access all fields */
    el.draw = NULL;
    el.local_x = 10;
    el.virtual_y = 20;
    el.width = 100;
    el.height = 20;
    
    /* Test union data fields */
    el.data.title.string = "test title";
    el.data.pill.label = "test pill";
    el.data.text.body_text = "test text";
    
    if (el.local_x != 10) {
        print_fail("FAIL: UIElement local_x field not working");
        return 1;
    }
    if (el.virtual_y != 20) {
        print_fail("FAIL: UIElement virtual_y field not working");
        return 1;
    }
    if (el.width != 100) {
        print_fail("FAIL: UIElement width field not working");
        return 1;
    }
    if (el.height != 20) {
        print_fail("FAIL: UIElement height field not working");
        return 1;
    }
    
    print_pass("PASS: All UIElement fields accessible");
    return 0;
}

/*
 * Test R-005: UIScreen struct has all required fields
 */
int test_ui_screen_struct_size(void) {
    /*
     * UIScreen should contain:
     * - UIElement elements[MAX_ELEMENTS] (32 * sizeof(UIElement))
     * - int32_t element_count (4 bytes)
     * - int32_t scroll_y (4 bytes)
     * - int32_t total_y (4 bytes)
     */
    size_t expected_min = MAX_ELEMENTS * sizeof(UIElement) + 12;
    if (sizeof(UIScreen) < expected_min) {
        print_fail("FAIL: UIScreen is too small (%zu bytes, expected at least %zu)", 
                   sizeof(UIScreen), expected_min);
        return 1;
    }
    print_pass("PASS: UIScreen size is %zu bytes", sizeof(UIScreen));
    return 0;
}

/*
 * Test field access
 */
int test_ui_screen_fields(void) {
    UIScreen screen = {0};
    
    /* Test that we can access all fields */
    screen.element_count = 0;
    screen.scroll_y = 0;
    screen.total_y = 0;
    
    /* Test elements array */
    if (screen.element_count != 0) {
        print_fail("FAIL: UIScreen element_count field not working");
        return 1;
    }
    
    /* Test that we can access elements array */
    screen.elements[0].local_x = 5;
    if (screen.elements[0].local_x != 5) {
        print_fail("FAIL: UIScreen elements array not working");
        return 1;
    }
    
    print_pass("PASS: All UIScreen fields accessible");
    return 0;
}

/*
 * Test R-006: DrawFunc typedef
 */
int test_drawfunc_typedef(void) {
    /* Test that DrawFunc is a valid function pointer type */
    DrawFunc func_ptr = NULL;
    
    /* Test that we can assign a function to it */
    func_ptr = test_draw_helper;
    
    if (func_ptr == NULL) {
        print_fail("FAIL: DrawFunc typedef not working");
        return 1;
    }
    
    print_pass("PASS: DrawFunc typedef works correctly");
    return 0;
}

int main() {
    printf("=== Running Core Types Tests ===\n\n");

    int failed = 0;
    failed += test_max_elements_constant();
    failed += test_font_char_constants();
    failed += test_ui_element_struct_size();
    failed += test_ui_element_fields();
    failed += test_ui_screen_struct_size();
    failed += test_ui_screen_fields();
    failed += test_drawfunc_typedef();

    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 7\n\n");

    return failed == 0 ? 0 : 1;
}
