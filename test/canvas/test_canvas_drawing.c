#include <stdio.h>
#include <string.h>
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "harness.h"

// // ANSI color codes
// #define RESET   "\033[0m"
// #define GREEN   "\033[32m"
// #define RED     "\033[31m"
// #define YELLOW  "\033[33m"
// #define BLUE    "\033[34m"
//
// static void print_pass(const char* msg);
// static void print_pass(const char* msg){
//     printf("%s%s%s\n", GREEN, msg, RESET);
// }
//
// static void print_fail(const char* msg);
// static void print_fail(const char* msg){
//     printf("%s%s%s\n", RED, msg, RESET);
// }
int main(void);
void create_test_harness(void);
void destroy_test_harness(void);
int test_canvas_draw(void);
int test_canvas_clear(void);

Canvas *sut;
Viewport *v;

void create_test_harness() {

    int w = 100;
    int h = 200;
    int x = 0;
    int y = 0;

    sut = canvas_create(w,h);
    if (NULL == sut) {
        print_fail("FAIL: canvas not created.\n");
        return;
    }

    v = viewport_create(w,h,x,y);
    if (NULL == v) {
        print_fail("FAIL: viewport not created.\n");
        return;
    }

}

void destroy_test_harness() {
    if (NULL != sut){
        canvas_destroy(&sut);
    }
    if (NULL != v) {
        viewport_destroy(&v);
    }
}

int test_canvas_draw() {
    create_test_harness();
    canvas_set_pixel(&*sut, &*v, 2, 2, 0xFF);

    if (0xFF == sut->buf[2*sut->width+2]
            && 0x00 == sut->buf[0]){
        destroy_test_harness();
        print_pass("PASS: canvas drawn.");
        return 0;
    }
    destroy_test_harness();
    return 1;

}

int test_canvas_clear() {
    create_test_harness();
    canvas_set_pixel(&*sut, &*v, 2, 2, 0xFF);

    if (0xFF != sut->buf[2*sut->width+2]
            && 0x00 != sut->buf[0]){
        return 1;
    }

    canvas_clear(&*sut, 0x00);

    if (0x00 == sut->buf[2*sut->width+2]
            && 0x00 == sut->buf[0]){
        destroy_test_harness();
        print_pass("PASS: canvas cleared.");
        return 0;
    }

    destroy_test_harness();
    return 1;

}

int main() {
    printf("=== Running Canvas Drawing Tests ===\n\n");

    int failed = 0;
    failed += test_canvas_draw();
    failed += test_canvas_clear();


    printf("\n=== Results ===\n");
    printf("Failed: %d\n", failed);
    printf("Total: 2\n\n");

    return failed == 0 ? 0 : 1;
}

