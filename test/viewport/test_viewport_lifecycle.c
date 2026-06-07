// Basic Canvas Abstraction Tests
// Tests: canvas initialization, pixel setting, text drawing, clearing

#include "viewport/viewport.h"
#include <stdio.h>
#include <string.h>

int test_viewport_create() {

    int w = 100;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    if (NULL == v) {
        printf("FAIL: viewport not created.\n");
        return 1;
    }

    printf("PASS: viewport created.\n");

    viewport_destroy(&v);
    return 0;
}

int test_viewport_destroy() {

    int w = 100;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    viewport_destroy(&v);

    if (NULL != v) {
        printf("FAIL: viewport not destroyed.\n");
        return 1;
    }

    printf("PASS: viewport destroyed.\n");

    return 0;
}

int main() {
    printf("=== Running Viewport Lifecycle Tests ===\n\n");

    int failed = 0;
    failed += test_viewport_create();
    failed += test_viewport_destroy();


    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 2\n\n");

    return failed == 0 ? 0 : 1;
}
