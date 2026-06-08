#include <stdio.h>
#include <string.h>

#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"

/* Variadic print functions - use like printf but with colored prefix */
void print_pass(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void print_fail(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

#endif //TEST_HARNESS_H
