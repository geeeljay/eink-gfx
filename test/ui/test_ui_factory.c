#include <string.h>
#include "ui/ui_factory.h"
#include "ui/ui_element.h"
#include "ui/ui_screen.h"
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "harness.h"

int main(void);

/* Test function declarations */
int test_ui_factory_create_title(void);
int test_ui_factory_create_pill(void);
int test_ui_factory_create_text(void);

int test_ui_factory_add_element_basic(void);
int test_ui_factory_add_element_null_screen(void);
int test_ui_factory_add_element_full_screen(void);
int test_ui_factory_add_element_with_local_x(void);

/* =========================================================================
 * Factory Creation Tests (R-037, R-038, R-039)
 * =========================================================================
 */

int test_ui_factory_create_title(void) {
    UIElement el = ui_factory_create_title("Test Title", 100);
    
    if (el.draw != draw_title_element) {
        print_fail("FAIL: ui_factory_create_title - wrong draw function");
        return 1;
    }
    if (el.width != 100) {
        print_fail("FAIL: ui_factory_create_title - width not set");
        return 1;
    }
    if (el.data.title.string == NULL || strcmp(el.data.title.string, "Test Title") != 0) {
        print_fail("FAIL: ui_factory_create_title - string not set");
        return 1;
    }
    
    print_pass("PASS: ui_factory_create_title");
    return 0;
}

int test_ui_factory_create_pill(void) {
    UIElement el = ui_factory_create_pill("Test Pill", 50);
    
    if (el.draw != draw_pill_element) {
        print_fail("FAIL: ui_factory_create_pill - wrong draw function");
        return 1;
    }
    if (el.width != 50) {
        print_fail("FAIL: ui_factory_create_pill - width not set");
        return 1;
    }
    if (el.data.pill.label == NULL || strcmp(el.data.pill.label, "Test Pill") != 0) {
        print_fail("FAIL: ui_factory_create_pill - label not set");
        return 1;
    }
    
    print_pass("PASS: ui_factory_create_pill");
    return 0;
}

int test_ui_factory_create_text(void) {
    UIElement el = ui_factory_create_text("Test Text", 200);
    
    if (el.draw != draw_text_element) {
        print_fail("FAIL: ui_factory_create_text - wrong draw function");
        return 1;
    }
    if (el.width != 200) {
        print_fail("FAIL: ui_factory_create_text - width not set");
        return 1;
    }
    if (el.data.text.body_text == NULL || strcmp(el.data.text.body_text, "Test Text") != 0) {
        print_fail("FAIL: ui_factory_create_text - text not set");
        return 1;
    }
    
    print_pass("PASS: ui_factory_create_text");
    return 0;
}

/* =========================================================================
 * Element Addition Tests (R-040)
 * =========================================================================
 */

int test_ui_factory_add_element_basic(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    UIElement el = ui_factory_create_title("Test", 80);
    bool result = ui_factory_add_element(&screen, el, 10);
    
    if (!result) {
        print_fail("FAIL: ui_factory_add_element - returned false");
        return 1;
    }
    if (screen.element_count != 1) {
        print_fail("FAIL: ui_factory_add_element - element_count not 1");
        return 1;
    }
    if (screen.elements[0].local_x != 10) {
        print_fail("FAIL: ui_factory_add_element - local_x not set to 10");
        return 1;
    }
    
    print_pass("PASS: ui_factory_add_element basic");
    return 0;
}

int test_ui_factory_add_element_null_screen(void) {
    UIElement el = ui_factory_create_title("Test", 80);
    bool result = ui_factory_add_element(NULL, el, 10);
    
    if (result) {
        print_fail("FAIL: ui_factory_add_element - should return false for NULL screen");
        return 1;
    }
    
    print_pass("PASS: ui_factory_add_element NULL screen");
    return 0;
}

int test_ui_factory_add_element_full_screen(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Fill the screen with MAX_ELEMENTS */
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        UIElement el = ui_factory_create_title("Test", 80);
        if (!ui_factory_add_element(&screen, el, 10)) {
            print_fail("FAIL: ui_factory_add_element_full_screen - couldn't add all elements");
            return 1;
        }
    }
    
    /* Try to add one more - should fail */
    UIElement el = ui_factory_create_title("Extra", 80);
    bool result = ui_factory_add_element(&screen, el, 10);
    
    if (result) {
        print_fail("FAIL: ui_factory_add_element_full_screen - should fail when full");
        return 1;
    }
    
    if (screen.element_count != MAX_ELEMENTS) {
        print_fail("FAIL: ui_factory_add_element_full_screen - element_count exceeded MAX_ELEMENTS");
        return 1;
    }
    
    print_pass("PASS: ui_factory_add_element full screen");
    return 0;
}

int test_ui_factory_add_element_with_local_x(void) {
    UIScreen screen;
    ui_screen_init(&screen);
    
    /* Add elements with different local_x values */
    ui_factory_add_element(&screen, ui_factory_create_title("Title", 80), 0);
    ui_factory_add_element(&screen, ui_factory_create_pill("Pill", 50), 10);
    ui_factory_add_element(&screen, ui_factory_create_text("Text", 80), 20);
    
    if (screen.elements[0].local_x != 0) {
        print_fail("FAIL: ui_factory_add_element_with_local_x - first element local_x wrong");
        return 1;
    }
    if (screen.elements[1].local_x != 10) {
        print_fail("FAIL: ui_factory_add_element_with_local_x - second element local_x wrong");
        return 1;
    }
    if (screen.elements[2].local_x != 20) {
        print_fail("FAIL: ui_factory_add_element_with_local_x - third element local_x wrong");
        return 1;
    }
    
    print_pass("PASS: ui_factory_add_element with local_x");
    return 0;
}

int main(void) {
    printf("=== Running UI Factory Tests ===\n\n");

    int failed = 0;
    
    /* Factory creation tests */
    failed += test_ui_factory_create_title();
    failed += test_ui_factory_create_pill();
    failed += test_ui_factory_create_text();
    
    /* Element addition tests */
    failed += test_ui_factory_add_element_basic();
    failed += test_ui_factory_add_element_null_screen();
    failed += test_ui_factory_add_element_full_screen();
    failed += test_ui_factory_add_element_with_local_x();

    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 7\n\n");

    return failed == 0 ? 0 : 1;
}
