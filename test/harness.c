#include "harness.h"

static void print_pass(const char* msg){
    printf("%s%s%s\n", GREEN, msg, RESET);
}

static void print_fail(const char* msg){
    printf("%s%s%s\n", RED, msg, RESET);
}

