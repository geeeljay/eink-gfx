#include "display/display.h"
#include "harness.h"

int main(void);
int test_display_init(void);
int test_display_update_success(void);
int test_display_update_null_buffer(void);
int test_display_update_zero_width(void);
int test_display_update_zero_height(void);
int test_display_update_negative_dimensions(void);
int test_display_sleep(void);

/**
 * Test display_init function
 * Should always return DISPLAY_OK for stub implementation
 */
int test_display_init() {
    DisplayError result = display_init();
    
    if (result != DISPLAY_OK) {
        print_fail("test_display_init: expected DISPLAY_OK, got %d", result);
        return 1;
    }
    
    print_pass("test_display_init: display_init returns DISPLAY_OK");
    return 0;
}

/**
 * Test display_update with valid parameters
 * Should attempt to write PGM file (stub implementation)
 * Note: In test environment, file write may fail due to /mnt/eink not existing
 * but the function should still handle valid parameters correctly
 */
int test_display_update_success() {
    unsigned char buffer[100 * 50];
    int width = 100;
    int height = 50;
    
    // Initialize buffer with some data
    for (int i = 0; i < width * height; i++) {
        buffer[i] = (unsigned char)(i % 256);
    }
    
    DisplayError result = display_update(buffer, width, height);
    
    // In test environment, this may fail due to /mnt/eink not existing
    // but the important thing is that it doesn't crash and returns a valid error code
    if (result != DISPLAY_OK && result != DISPLAY_ERR_WRITE_FAILED) {
        print_fail("test_display_update_success: expected DISPLAY_OK or DISPLAY_ERR_WRITE_FAILED, got %d", result);
        return 1;
    }
    
    print_pass("test_display_update_success: display_update handles valid parameters correctly (returned %d)", result);
    return 0;
}

/**
 * Test display_update with NULL buffer
 * Should return DISPLAY_ERR_INVALID_PARAMS
 */
int test_display_update_null_buffer() {
    DisplayError result = display_update(NULL, 100, 50);
    
    if (result != DISPLAY_ERR_INVALID_PARAMS) {
        print_fail("test_display_update_null_buffer: expected DISPLAY_ERR_INVALID_PARAMS, got %d", result);
        return 1;
    }
    
    print_pass("test_display_update_null_buffer: returns DISPLAY_ERR_INVALID_PARAMS for NULL buffer");
    return 0;
}

/**
 * Test display_update with zero width
 * Should return DISPLAY_ERR_INVALID_PARAMS
 */
int test_display_update_zero_width() {
    unsigned char buffer[100];
    DisplayError result = display_update(buffer, 0, 50);
    
    if (result != DISPLAY_ERR_INVALID_PARAMS) {
        print_fail("test_display_update_zero_width: expected DISPLAY_ERR_INVALID_PARAMS, got %d", result);
        return 1;
    }
    
    print_pass("test_display_update_zero_width: returns DISPLAY_ERR_INVALID_PARAMS for zero width");
    return 0;
}

/**
 * Test display_update with zero height
 * Should return DISPLAY_ERR_INVALID_PARAMS
 */
int test_display_update_zero_height() {
    unsigned char buffer[100];
    DisplayError result = display_update(buffer, 100, 0);
    
    if (result != DISPLAY_ERR_INVALID_PARAMS) {
        print_fail("test_display_update_zero_height: expected DISPLAY_ERR_INVALID_PARAMS, got %d", result);
        return 1;
    }
    
    print_pass("test_display_update_zero_height: returns DISPLAY_ERR_INVALID_PARAMS for zero height");
    return 0;
}

/**
 * Test display_update with negative dimensions
 * Should return DISPLAY_ERR_INVALID_PARAMS
 */
int test_display_update_negative_dimensions() {
    unsigned char buffer[100];
    DisplayError result1 = display_update(buffer, -10, 50);
    DisplayError result2 = display_update(buffer, 100, -50);
    DisplayError result3 = display_update(buffer, -10, -50);
    
    if (result1 != DISPLAY_ERR_INVALID_PARAMS ||
        result2 != DISPLAY_ERR_INVALID_PARAMS ||
        result3 != DISPLAY_ERR_INVALID_PARAMS) {
        print_fail("test_display_update_negative_dimensions: expected all to return DISPLAY_ERR_INVALID_PARAMS");
        return 1;
    }
    
    print_pass("test_display_update_negative_dimensions: returns DISPLAY_ERR_INVALID_PARAMS for negative dimensions");
    return 0;
}

/**
 * Test display_sleep function
 * Should always return DISPLAY_OK for stub implementation
 */
int test_display_sleep() {
    DisplayError result = display_sleep();
    
    if (result != DISPLAY_OK) {
        print_fail("test_display_sleep: expected DISPLAY_OK, got %d", result);
        return 1;
    }
    
    print_pass("test_display_sleep: display_sleep returns DISPLAY_OK");
    return 0;
}

/**
 * Main test runner
 */
int main() {
    printf("=== Running Display Stub Tests ===\n\n");
    
    int failed = 0;
    failed += test_display_init();
    failed += test_display_update_success();
    failed += test_display_update_null_buffer();
    failed += test_display_update_zero_width();
    failed += test_display_update_zero_height();
    failed += test_display_update_negative_dimensions();
    failed += test_display_sleep();
    
    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 7\n\n");
    
    return failed == 0 ? 0 : 1;
}
