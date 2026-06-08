#include <stdio.h>
#include <string.h>
#include "canvas/canvas.h"

int main(void);
int test_canvas_create(void);
int test_canvas_destroy(void);
int test_canvas_0_width(void);
int test_canvas_0_height(void);

int test_canvas_create() {

    int w = 100;
    int h = 200;

    Canvas *c
        = canvas_create(w,h);

    if (NULL == c) {
        printf("FAIL: canvas not created.\n");
        return 1;
    }

    printf("PASS: canvas created.\n");

    canvas_destroy(&c);
    return 0;
}

int test_canvas_0_width() {

    int w = 0;
    int h = 200;

    Canvas *c
        = canvas_create(w,h);

    if (NULL == c) {
        canvas_destroy(&c);
        printf("PASS: canvas not created with 0 width.\n");
        return 0;
    }

    printf("FAIL: canvas created with 0 width.\n");

    canvas_destroy(&c);
    return 0;

}

int test_canvas_0_height() {

    int w = 100;
    int h = 0;

    Canvas *c
        = canvas_create(w,h);

    if (NULL == c) {
        canvas_destroy(&c);
        printf("PASS: canvas not created with 0 height.\n");
        return 0;
    }

    printf("FAIL: canvas created with 0 height.\n");

    canvas_destroy(&c);
    return 0;

}

int test_canvas_destroy() {

    int w = 100;
    int h = 200;

    Canvas *c
        = canvas_create(w,h);

    canvas_destroy(&c);

    if (NULL != c) {
        printf("FAIL: canvas not destroyed.\n");
        return 1;
    }

    printf("PASS: canvas destroyed.\n");

    return 0;
}

int main() {
    printf("=== Running Canvas Lifecycle Tests ===\n\n");

    int failed = 0;
    failed += test_canvas_create();
    failed += test_canvas_destroy();
    failed += test_canvas_0_width();
    failed += test_canvas_0_height();


    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 4\n\n");

    return failed == 0 ? 0 : 1;
}

