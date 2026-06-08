#include "harness.h"
#include <stdarg.h>

void print_pass(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("%s", GREEN);
    vprintf(fmt, args);
    printf("%s\n", RESET);
    va_end(args);
}

void print_fail(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("%s", RED);
    vprintf(fmt, args);
    printf("%s\n", RESET);
    va_end(args);
}

