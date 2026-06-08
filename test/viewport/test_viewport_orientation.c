#include <stdio.h>
#include <string.h>
#include "viewport/viewport.h"

int main(void);
int test_viewport_orientation_portrait(void);
int test_viewport_orientation_landscape(void);
int test_viewport_orientation_landscape_str(void);
int test_viewport_orientation_portrait_str(void);

int test_viewport_orientation_portrait() {

    int w = 100;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    if (VIEWPORT_PORTRAIT != v->orientation) {
        printf("FAIL: viewport orientation not portrait.\n");
        return 1;
    }

    if (VIEWPORT_LANDSCAPE == v->orientation) {
        printf("FAIL: viewport orientation not portrait.\n");
        return 1;
    }

    viewport_destroy(&v);

    printf("PASS: viewport orientation portrait.\n");

    return 0;
}

int test_viewport_orientation_landscape() {

    int w = 400;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    if (VIEWPORT_LANDSCAPE != v->orientation) {
        printf("FAIL: viewport orientation not landscape.\n");
        return 1;
    }

    if (VIEWPORT_PORTRAIT == v->orientation) {
        printf("FAIL: viewport orientation not landscape.\n");
        return 1;
    }

    viewport_destroy(&v);

    printf("PASS: viewport orientation landscape.\n");

    return 0;
}

int test_viewport_orientation_landscape_str() {

    int w = 400;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    char* orientation_str
        = viewport_orientation_to_str(v->orientation);

    if (strcmp(orientation_str, "landscape") != 0) {
        printf("FAIL: viewport orientation string %s not 'landscape'.\n", orientation_str);
        return 1;
    }

    viewport_destroy(&v);

    printf("PASS: viewport orientation string landscape.\n");

    return 0;
}

int test_viewport_orientation_portrait_str() {

    int w = 100;
    int h = 200;
    int x = 0;
    int y = 0;

    Viewport *v
        = viewport_create(w,h,x,y);

    char* orientation_str
        = viewport_orientation_to_str(v->orientation);

    if (strcmp(orientation_str, "portrait") != 0) {
        printf("FAIL: viewport orientation string %s not 'portrait'.\n", orientation_str);
        return 1;
    }

    viewport_destroy(&v);

    printf("PASS: viewport orientation string portrait.\n");

    return 0;
}

int main() {
    printf("=== Running Viewport Oreintation Tests ===\n\n");

    int failed = 0;
    failed += test_viewport_orientation_portrait();
    failed += test_viewport_orientation_landscape();
    failed += test_viewport_orientation_landscape_str();
    failed += test_viewport_orientation_portrait_str();


    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 4\n\n");

    return failed == 0 ? 0 : 1;
}

