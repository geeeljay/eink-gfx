#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"

static void print_pass(const char* msg);
static void print_fail(const char* msg);

#endif //TEST_HARNESS_H
