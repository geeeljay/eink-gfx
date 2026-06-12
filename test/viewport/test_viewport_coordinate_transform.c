#include "viewport/viewport.h"
#include "canvas/canvas.h"
#include "harness.h"

int main(void);

/* Coordinate Transformation Tests (R-020) */
int test_coordinate_transformation_portrait(void);
int test_coordinate_transformation_landscape(void);
int test_coordinate_transformation_with_offset(void);
int test_coordinate_transformation_negative_coords(void);

/* Rotation Handling Tests (R-021) */
int test_rotation_handling_portrait_mode(void);
int test_rotation_handling_landscape_mode(void);
int test_rotation_handling_both_orientations(void);

/* Boundary Clipping Tests (R-022) */
int test_boundary_clipping_x_bounds(void);
int test_boundary_clipping_y_bounds(void);
int test_boundary_clipping_negative_coordinates(void);
int test_boundary_clipping_at_edges(void);

/* Orientation Getters/Setters Tests (R-023, R-024) */
int test_viewport_set_orientation_portrait(void);
int test_viewport_set_orientation_landscape(void);
int test_viewport_get_orientation_portrait(void);
int test_viewport_get_orientation_landscape(void);
int test_viewport_get_orientation_null(void);
int test_viewport_set_orientation_null(void);

/* Helper to get pixel value */
static unsigned char get_pixel(const Canvas *c, uint32_t x, uint32_t y) {
    if (x >= c->width || y >= c->height) {
        return 0;
    }
    return c->buf[y * c->width + x];
}

/* =========================================================================
 * Coordinate Transformation Tests (R-020)
 * =========================================================================
 */

int test_coordinate_transformation_portrait() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(50, 50, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation portrait - allocation failed");
        return 1;
    }
    
    /* Set to portrait mode explicitly */
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw a pixel at (10, 20) in viewport space */
    draw_pixel(c, v, 10, 20, 255);
    
    /* In portrait mode: tx = x + viewport.x, ty = y + viewport.y */
    /* So (10, 20) should map to (10, 20) on the canvas */
    if (get_pixel(c, 10, 20) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation portrait - pixel at (10,20) not set, got %d", 
                   get_pixel(c, 10, 20));
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: coordinate transformation portrait");
    return 0;
}

int test_coordinate_transformation_landscape() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(50, 50, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation landscape - allocation failed");
        return 1;
    }
    
    /* Set to landscape mode */
    v->orientation = VIEWPORT_LANDSCAPE;
    
    /* Draw a pixel at (10, 20) in viewport space */
    draw_pixel(c, v, 10, 20, 255);
    
    /* In landscape mode: tx = height - 1 - y, ty = x, then add viewport offset */
    /* So: tx = 50 - 1 - 20 = 29, ty = 10, then tx += 0, ty += 0 */
    /* Result: (29, 10) on canvas */
    if (get_pixel(c, 29, 10) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation landscape - pixel at (29,10) not set, got %d", 
                   get_pixel(c, 29, 10));
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: coordinate transformation landscape");
    return 0;
}

int test_coordinate_transformation_with_offset() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(50, 50, 25, 30);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation with offset - allocation failed");
        return 1;
    }
    
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw at (5, 5) in viewport space */
    draw_pixel(c, v, 5, 5, 255);
    
    /* In portrait: tx = 5 + 25 = 30, ty = 5 + 30 = 35 */
    if (get_pixel(c, 30, 35) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation with offset - pixel at (30,35) not set");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: coordinate transformation with offset");
    return 0;
}

int test_coordinate_transformation_negative_coords() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(50, 50, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation negative - allocation failed");
        return 1;
    }
    
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw with negative coordinates - should be clipped */
    draw_pixel(c, v, -10, -10, 255);
    
    /* Canvas should be unchanged */
    if (get_pixel(c, 0, 0) != 0) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: coordinate transformation negative - canvas modified");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: coordinate transformation negative coords");
    return 0;
}

/* =========================================================================
 * Rotation Handling Tests (R-021)
 * =========================================================================
 */

int test_rotation_handling_portrait_mode() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 200, 0, 0);  /* width > height = landscape by default */
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: rotation portrait mode - allocation failed");
        return 1;
    }
    
    /* Override auto-detection and set to portrait */
    viewport_set_orientation(v, VIEWPORT_PORTRAIT);
    
    if (viewport_get_orientation(v) != VIEWPORT_PORTRAIT) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: rotation portrait mode - orientation not set correctly");
        return 1;
    }
    
    /* Draw at (10, 20) */
    draw_pixel(c, v, 10, 20, 255);
    
    /* In portrait: no swap, just offset */
    if (get_pixel(c, 10, 20) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: rotation portrait mode - pixel not at (10,20)");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: rotation handling portrait mode");
    return 0;
}

int test_rotation_handling_landscape_mode() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(200, 100, 0, 0);  /* width > height = landscape by default */
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: rotation landscape mode - allocation failed");
        return 1;
    }
    
    /* Override auto-detection and set to landscape */
    viewport_set_orientation(v, VIEWPORT_LANDSCAPE);
    
    if (viewport_get_orientation(v) != VIEWPORT_LANDSCAPE) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: rotation landscape mode - orientation not set correctly");
        return 1;
    }
    
    /* Draw at (10, 20) */
    draw_pixel(c, v, 10, 20, 255);
    
    /* In landscape: tx = height - 1 - y = 100 - 1 - 20 = 79, ty = x = 10 */
    if (get_pixel(c, 79, 10) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: rotation landscape mode - pixel not at (79,10), got %d", 
                   get_pixel(c, 79, 10));
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: rotation handling landscape mode");
    return 0;
}

int test_rotation_handling_both_orientations() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(50, 50, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: rotation both orientations - allocation failed");
        return 1;
    }
    
    /* Test switching between orientations */
    
    /* Start with portrait */
    viewport_set_orientation(v, VIEWPORT_PORTRAIT);
    draw_pixel(c, v, 10, 20, 100);
    
    if (get_pixel(c, 10, 20) != 100) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: rotation both - portrait pixel not set");
        return 1;
    }
    
    /* Clear and switch to landscape */
    canvas_clear(c, 0);
    viewport_set_orientation(v, VIEWPORT_LANDSCAPE);
    draw_pixel(c, v, 10, 20, 200);
    
    /* In landscape: tx = 50 - 1 - 20 = 29, ty = 10 */
    if (get_pixel(c, 29, 10) != 200) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: rotation both - landscape pixel not set, got %d at (29,10)", 
                   get_pixel(c, 29, 10));
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: rotation handling both orientations");
    return 0;
}

/* =========================================================================
 * Boundary Clipping Tests (R-022)
 * =========================================================================
 */

int test_boundary_clipping_x_bounds() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 100, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: boundary clipping x bounds - allocation failed");
        return 1;
    }
    
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw beyond x bounds */
    draw_pixel(c, v, 150, 50, 255);
    
    /* Should be clipped - canvas unchanged */
    if (get_pixel(c, 99, 50) != 0) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping x bounds - canvas modified beyond width");
        return 1;
    }
    
    /* Draw at exact x bound */
    draw_pixel(c, v, 99, 50, 255);
    if (get_pixel(c, 99, 50) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping x bounds - edge pixel not set");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: boundary clipping x bounds");
    return 0;
}

int test_boundary_clipping_y_bounds() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 100, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: boundary clipping y bounds - allocation failed");
        return 1;
    }
    
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw beyond y bounds */
    draw_pixel(c, v, 50, 150, 255);
    
    /* Should be clipped */
    if (get_pixel(c, 50, 99) != 0) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping y bounds - canvas modified beyond height");
        return 1;
    }
    
    /* Draw at exact y bound */
    draw_pixel(c, v, 50, 99, 255);
    if (get_pixel(c, 50, 99) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping y bounds - edge pixel not set");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: boundary clipping y bounds");
    return 0;
}

int test_boundary_clipping_negative_coordinates() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 100, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: boundary clipping negative - allocation failed");
        return 1;
    }
    
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Draw with negative x */
    draw_pixel(c, v, -10, 50, 255);
    if (get_pixel(c, 0, 50) != 0) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping negative - canvas modified with negative x");
        return 1;
    }
    
    /* Draw with negative y */
    draw_pixel(c, v, 50, -10, 255);
    if (get_pixel(c, 50, 0) != 0) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping negative - canvas modified with negative y");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: boundary clipping negative coordinates");
    return 0;
}

int test_boundary_clipping_at_edges() {
    Canvas *c = canvas_create(100, 100);
    Viewport *v = viewport_create(100, 100, 0, 0);
    
    if (NULL == c || NULL == v) {
        if (c) canvas_destroy(&c);
        if (v) viewport_destroy(&v);
        print_fail("FAIL: boundary clipping at edges - allocation failed");
        return 1;
    }
    
    v->orientation = VIEWPORT_PORTRAIT;
    
    /* Test all four edges */
    draw_pixel(c, v, 0, 0, 255);
    if (get_pixel(c, 0, 0) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping edges - (0,0) not set");
        return 1;
    }
    
    draw_pixel(c, v, 99, 0, 255);
    if (get_pixel(c, 99, 0) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping edges - (99,0) not set");
        return 1;
    }
    
    draw_pixel(c, v, 0, 99, 255);
    if (get_pixel(c, 0, 99) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping edges - (0,99) not set");
        return 1;
    }
    
    draw_pixel(c, v, 99, 99, 255);
    if (get_pixel(c, 99, 99) != 255) {
        canvas_destroy(&c);
        viewport_destroy(&v);
        print_fail("FAIL: boundary clipping edges - (99,99) not set");
        return 1;
    }
    
    canvas_destroy(&c);
    viewport_destroy(&v);
    print_pass("PASS: boundary clipping at edges");
    return 0;
}

/* =========================================================================
 * Orientation Getters/Setters Tests (R-023, R-024)
 * =========================================================================
 */

int test_viewport_set_orientation_portrait() {
    Viewport *v = viewport_create(200, 100, 0, 0);
    
    if (NULL == v) {
        print_fail("FAIL: set orientation portrait - allocation failed");
        return 1;
    }
    
    /* Initially might be landscape (200 > 100) */
    viewport_set_orientation(v, VIEWPORT_PORTRAIT);
    
    if (v->orientation != VIEWPORT_PORTRAIT) {
        viewport_destroy(&v);
        print_fail("FAIL: set orientation portrait - orientation not changed");
        return 1;
    }
    
    viewport_destroy(&v);
    print_pass("PASS: viewport set orientation portrait");
    return 0;
}

int test_viewport_set_orientation_landscape() {
    Viewport *v = viewport_create(100, 200, 0, 0);
    
    if (NULL == v) {
        print_fail("FAIL: set orientation landscape - allocation failed");
        return 1;
    }
    
    /* Initially might be portrait (100 < 200) */
    viewport_set_orientation(v, VIEWPORT_LANDSCAPE);
    
    if (v->orientation != VIEWPORT_LANDSCAPE) {
        viewport_destroy(&v);
        print_fail("FAIL: set orientation landscape - orientation not changed");
        return 1;
    }
    
    viewport_destroy(&v);
    print_pass("PASS: viewport set orientation landscape");
    return 0;
}

int test_viewport_get_orientation_portrait() {
    Viewport *v = viewport_create(100, 200, 0, 0);
    
    if (NULL == v) {
        print_fail("FAIL: get orientation portrait - allocation failed");
        return 1;
    }
    
    /* Set to portrait */
    v->orientation = VIEWPORT_PORTRAIT;
    
    ViewportOrientation o = viewport_get_orientation(v);
    if (o != VIEWPORT_PORTRAIT) {
        viewport_destroy(&v);
        print_fail("FAIL: get orientation portrait - returned %d, expected %d", 
                   o, VIEWPORT_PORTRAIT);
        return 1;
    }
    
    viewport_destroy(&v);
    print_pass("PASS: viewport get orientation portrait");
    return 0;
}

int test_viewport_get_orientation_landscape() {
    Viewport *v = viewport_create(200, 100, 0, 0);
    
    if (NULL == v) {
        print_fail("FAIL: get orientation landscape - allocation failed");
        return 1;
    }
    
    /* Set to landscape */
    v->orientation = VIEWPORT_LANDSCAPE;
    
    ViewportOrientation o = viewport_get_orientation(v);
    if (o != VIEWPORT_LANDSCAPE) {
        viewport_destroy(&v);
        print_fail("FAIL: get orientation landscape - returned %d, expected %d", 
                   o, VIEWPORT_LANDSCAPE);
        return 1;
    }
    
    viewport_destroy(&v);
    print_pass("PASS: viewport get orientation landscape");
    return 0;
}

int test_viewport_get_orientation_null() {
    /* Get orientation from NULL viewport */
    ViewportOrientation o = viewport_get_orientation(NULL);
    
    /* Should return default value */
    if (o != VIEWPORT_PORTRAIT) {
        print_fail("FAIL: get orientation NULL - returned %d, expected %d", 
                   o, VIEWPORT_PORTRAIT);
        return 1;
    }
    
    print_pass("PASS: viewport get orientation NULL (no crash)");
    return 0;
}

int test_viewport_set_orientation_null() {
    /* Set orientation on NULL viewport - should not crash */
    viewport_set_orientation(NULL, VIEWPORT_LANDSCAPE);
    
    print_pass("PASS: viewport set orientation NULL (no crash)");
    return 0;
}

/* =========================================================================
 * Main Test Runner
 * =========================================================================
 */

int main() {
    printf("=== Running Viewport Coordinate Transform & Orientation Tests (Epic 3) ===\n\n");
    
    int failed = 0;
    
    /* Coordinate Transformation Tests (R-020) */
    failed += test_coordinate_transformation_portrait();
    failed += test_coordinate_transformation_landscape();
    failed += test_coordinate_transformation_with_offset();
    failed += test_coordinate_transformation_negative_coords();
    
    /* Rotation Handling Tests (R-021) */
    failed += test_rotation_handling_portrait_mode();
    failed += test_rotation_handling_landscape_mode();
    failed += test_rotation_handling_both_orientations();
    
    /* Boundary Clipping Tests (R-022) */
    failed += test_boundary_clipping_x_bounds();
    failed += test_boundary_clipping_y_bounds();
    failed += test_boundary_clipping_negative_coordinates();
    failed += test_boundary_clipping_at_edges();
    
    /* Orientation Getters/Setters Tests (R-023, R-024) */
    failed += test_viewport_set_orientation_portrait();
    failed += test_viewport_set_orientation_landscape();
    failed += test_viewport_get_orientation_portrait();
    failed += test_viewport_get_orientation_landscape();
    failed += test_viewport_get_orientation_null();
    failed += test_viewport_set_orientation_null();
    
    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 22\n\n");
    
    return failed == 0 ? 0 : 1;
}
