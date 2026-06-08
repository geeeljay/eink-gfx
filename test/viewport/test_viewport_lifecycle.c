#include "viewport/viewport.h"
#include "harness.h"

int main(void);
int test_viewport_create(void);
int test_viewport_destroy(void);

int test_viewport_create() {

    int w = 100;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    if (NULL == v) {
        print_fail("FAIL: viewport not created.");
        return 1;
    }

    print_pass("PASS: viewport created.");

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
        print_fail("FAIL: viewport not destroyed.");
        return 1;
    }

    print_pass("PASS: viewport destroyed.");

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

