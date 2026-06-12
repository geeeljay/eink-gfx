#include "einkgfx.h"
#include "harness.h"

int main(void);

/* Test function declarations */
int test_einkgfx_version(void);
int test_einkgfx_name(void);
int test_einkgfx_init(void);
int test_einkgfx_shutdown(void);
int test_einkgfx_init_shutdown_idempotent(void);
int test_einkgfx_pipeline_create_destroy(void);
int test_einkgfx_pipeline_create_null_params(void);
int test_einkgfx_pipeline_destroy_null_params(void);
int test_einkgfx_render_data_source_null_params(void);

/**
 * Test einkgfx_version function
 * Should return non-NULL version string
 */
int test_einkgfx_version() {
    const char* version = einkgfx_version();
    
    if (NULL == version) {
        print_fail("test_einkgfx_version: version should not be NULL");
        return 1;
    }
    
    if (version[0] == '\0') {
        print_fail("test_einkgfx_version: version string should not be empty");
        return 1;
    }
    
    print_pass("test_einkgfx_version: returns valid version string '%s'", version);
    return 0;
}

/**
 * Test einkgfx_name function
 * Should return non-NULL name string
 */
int test_einkgfx_name() {
    const char* name = einkgfx_name();
    
    if (NULL == name) {
        print_fail("test_einkgfx_name: name should not be NULL");
        return 1;
    }
    
    if (name[0] == '\0') {
        print_fail("test_einkgfx_name: name string should not be empty");
        return 1;
    }
    
    print_pass("test_einkgfx_name: returns valid name string '%s'", name);
    return 0;
}

/**
 * Test einkgfx_init function
 * Should return true
 */
int test_einkgfx_init() {
    bool result = einkgfx_init();
    
    if (result != true) {
        print_fail("test_einkgfx_init: expected true, got false");
        return 1;
    }
    
    print_pass("test_einkgfx_init: returns true");
    return 0;
}

/**
 * Test einkgfx_shutdown function
 * Should not crash (void return)
 */
int test_einkgfx_shutdown() {
    // Initialize first (shutdown may require it)
    einkgfx_init();
    
    // Shutdown should not crash
    einkgfx_shutdown();
    
    print_pass("test_einkgfx_shutdown: executes without crashing");
    return 0;
}

/**
 * Test that init and shutdown are idempotent
 * Multiple calls should be safe
 */
int test_einkgfx_init_shutdown_idempotent() {
    // Multiple init calls
    bool result1 = einkgfx_init();
    bool result2 = einkgfx_init();
    bool result3 = einkgfx_init();
    
    if (result1 != true || result2 != true || result3 != true) {
        print_fail("test_einkgfx_init_shutdown_idempotent: all init calls should return true");
        return 1;
    }
    
    // Multiple shutdown calls
    einkgfx_shutdown();
    einkgfx_shutdown();
    einkgfx_shutdown();
    
    // Should still be able to init after shutdown
    bool result4 = einkgfx_init();
    if (result4 != true) {
        print_fail("test_einkgfx_init_shutdown_idempotent: should be able to init after shutdown");
        return 1;
    }
    
    einkgfx_shutdown();
    
    print_pass("test_einkgfx_init_shutdown_idempotent: init/shutdown are idempotent");
    return 0;
}

/**
 * Test einkgfx_pipeline_create and _destroy with valid parameters
 */
int test_einkgfx_pipeline_create_destroy() {
    Canvas *canvas = NULL;
    Viewport *viewport = NULL;
    UIScreen screen;
    uint32_t width = 100;
    uint32_t height = 64;
    
    // Create pipeline
    bool result = einkgfx_pipeline_create(&canvas, &viewport, &screen, width, height);
    
    if (result != true) {
        print_fail("test_einkgfx_pipeline_create_destroy: pipeline_create should return true");
        return 1;
    }
    
    if (NULL == canvas) {
        print_fail("test_einkgfx_pipeline_create_destroy: canvas should not be NULL");
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    if (NULL == viewport) {
        print_fail("test_einkgfx_pipeline_create_destroy: viewport should not be NULL");
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    // Verify dimensions
    if (canvas->width != width || canvas->height != height) {
        print_fail("test_einkgfx_pipeline_create_destroy: canvas dimensions incorrect (got %dx%d, expected %dx%d)",
                  canvas->width, canvas->height, width, height);
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    if (viewport->width != width || viewport->height != height) {
        print_fail("test_einkgfx_pipeline_create_destroy: viewport dimensions incorrect (got %dx%d, expected %dx%d)",
                  viewport->width, viewport->height, width, height);
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
        return 1;
    }
    
    // Destroy pipeline
    einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    
    // Verify pointers are NULL after destroy
    if (canvas != NULL || viewport != NULL) {
        print_fail("test_einkgfx_pipeline_create_destroy: pointers should be NULL after destroy");
        return 1;
    }
    
    print_pass("test_einkgfx_pipeline_create_destroy: create/destroy pipeline successfully");
    return 0;
}

/**
 * Test einkgfx_pipeline_create with NULL parameters
 */
int test_einkgfx_pipeline_create_null_params() {
    Canvas *canvas = NULL;
    Viewport *viewport = NULL;
    UIScreen screen;
    
    // Test with NULL canvas_out
    bool result1 = einkgfx_pipeline_create(NULL, &viewport, &screen, 100, 64);
    if (result1 != false) {
        print_fail("test_einkgfx_pipeline_create_null_params: should return false with NULL canvas_out");
        return 1;
    }
    
    // Test with NULL viewport_out
    bool result2 = einkgfx_pipeline_create(&canvas, NULL, &screen, 100, 64);
    if (result2 != false) {
        print_fail("test_einkgfx_pipeline_create_null_params: should return false with NULL viewport_out");
        return 1;
    }
    
    // Test with NULL screen (should still work, just won't initialize it)
    bool result3 = einkgfx_pipeline_create(&canvas, &viewport, NULL, 100, 64);
    if (result3 != true) {
        print_fail("test_einkgfx_pipeline_create_null_params: should handle NULL screen");
        einkgfx_pipeline_destroy(&canvas, &viewport, NULL);
        return 1;
    }
    
    // Clean up
    einkgfx_pipeline_destroy(&canvas, &viewport, NULL);
    
    print_pass("test_einkgfx_pipeline_create_null_params: handles NULL parameters correctly");
    return 0;
}

/**
 * Test einkgfx_pipeline_destroy with NULL parameters
 */
int test_einkgfx_pipeline_destroy_null_params() {
    Canvas *canvas = NULL;
    Viewport *viewport = NULL;
    UIScreen screen;
    
    // Test with NULL canvas and viewport
    einkgfx_pipeline_destroy(NULL, NULL, &screen); /* Should not crash */
    einkgfx_pipeline_destroy(&canvas, NULL, &screen); /* Should not crash */
    einkgfx_pipeline_destroy(NULL, &viewport, &screen); /* Should not crash */
    
    // Test with NULL screen
    einkgfx_pipeline_destroy(&canvas, &viewport, NULL); /* Should not crash */
    
    print_pass("test_einkgfx_pipeline_destroy_null_params: handles NULL parameters without crashing");
    return 0;
}

/**
 * Test einkgfx_render_data_source with NULL parameters
 */
int test_einkgfx_render_data_source_null_params() {
    Canvas *canvas = canvas_create(100, 64);
    Viewport *viewport = viewport_create(100, 64, 0, 0);
    UIScreen screen;
    ui_screen_init(&screen);
    StaticDataSource data_source;
    static_data_source_init(&data_source);
    
    // Test with NULL canvas
    einkgfx_render_data_source(NULL, viewport, &screen, &data_source); /* Should not crash */
    
    // Test with NULL viewport
    einkgfx_render_data_source(canvas, NULL, &screen, &data_source); /* Should not crash */
    
    // Test with NULL screen
    einkgfx_render_data_source(canvas, viewport, NULL, &data_source); /* Should not crash */
    
    // Test with NULL data_source
    einkgfx_render_data_source(canvas, viewport, &screen, NULL); /* Should not crash */
    
    // Clean up
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    
    print_pass("test_einkgfx_render_data_source_null_params: handles NULL parameters without crashing");
    return 0;
}

/**
 * Main test runner
 */
int main() {
    printf("=== Running EinkGfx Core Tests ===\n\n");
    
    int failed = 0;
    failed += test_einkgfx_version();
    failed += test_einkgfx_name();
    failed += test_einkgfx_init();
    failed += test_einkgfx_shutdown();
    failed += test_einkgfx_init_shutdown_idempotent();
    failed += test_einkgfx_pipeline_create_destroy();
    failed += test_einkgfx_pipeline_create_null_params();
    failed += test_einkgfx_pipeline_destroy_null_params();
    failed += test_einkgfx_render_data_source_null_params();
    
    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 9\n\n");
    
    return failed == 0 ? 0 : 1;
}
