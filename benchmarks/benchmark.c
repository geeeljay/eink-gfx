/**
 * Performance benchmarks for eink-gfx-lib
 * 
 * Run with: make -C benchmarks
 * Or: gcc -O2 -I../src -o benchmark benchmark.c ../build/libeinkgfx.a -lm && ./benchmark
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/einkgfx.h"

/* =========================================================================
 * Benchmark Configuration
 * =========================================================================
 */

#define BENCHMARK_ITERATIONS 1000
#define CANVAS_WIDTH 800
#define CANVAS_HEIGHT 600

/* =========================================================================
 * Timing Utilities
 * =========================================================================
 */

typedef struct {
    const char *name;
    double time_seconds;
} BenchmarkResult;

static double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1000000000.0;
}

/* =========================================================================
 * Individual Benchmarks
 * =========================================================================
 */

static double benchmark_canvas_create_destroy() {
    double start = get_time_seconds();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        Canvas *c = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
        canvas_destroy(&c);
    }
    
    return get_time_seconds() - start;
}

static double benchmark_canvas_clear() {
    Canvas *c = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    if (!c) return -1.0;
    
    double start = get_time_seconds();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        canvas_clear(c, 0);
    }
    
    double elapsed = get_time_seconds() - start;
    canvas_destroy(&c);
    return elapsed;
}

static double benchmark_draw_pixel() {
    Canvas *c = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    Viewport *v = viewport_create(CANVAS_WIDTH, CANVAS_HEIGHT, 0, 0);
    if (!c || !v) { canvas_destroy(&c); viewport_destroy(&v); return -1.0; }
    
    double start = get_time_seconds();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        int x = rand() % CANVAS_WIDTH;
        int y = rand() % CANVAS_HEIGHT;
        draw_pixel(c, v, x, y, (unsigned char)(rand() % 256));
    }
    
    double elapsed = get_time_seconds() - start;
    canvas_destroy(&c);
    viewport_destroy(&v);
    return elapsed;
}

static double benchmark_draw_rect() {
    Canvas *c = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    Viewport *v = viewport_create(CANVAS_WIDTH, CANVAS_HEIGHT, 0, 0);
    if (!c || !v) { canvas_destroy(&c); viewport_destroy(&v); return -1.0; }
    
    double start = get_time_seconds();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        int x = rand() % (CANVAS_WIDTH - 100);
        int y = rand() % (CANVAS_HEIGHT - 100);
        int w = 50 + rand() % 50;
        int h = 50 + rand() % 50;
        draw_rect(c, v, x, y, w, h, (unsigned char)(rand() % 256));
    }
    
    double elapsed = get_time_seconds() - start;
    canvas_destroy(&c);
    viewport_destroy(&v);
    return elapsed;
}

static double benchmark_pipeline_create_destroy() {
    double start = get_time_seconds();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        Canvas *canvas;
        Viewport *viewport;
        UIScreen screen;
        einkgfx_pipeline_create(&canvas, &viewport, &screen, CANVAS_WIDTH, CANVAS_HEIGHT);
        einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    }
    
    return get_time_seconds() - start;
}

static double benchmark_viewport_create_destroy() {
    double start = get_time_seconds();
    
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        Viewport *v = viewport_create(CANVAS_WIDTH, CANVAS_HEIGHT, 0, 0);
        viewport_destroy(&v);
    }
    
    return get_time_seconds() - start;
}

/* =========================================================================
 * Benchmark Runner
 * =========================================================================
 */

static void print_result(const char *name, double time_seconds, int iterations) {
    double per_call = time_seconds / (double)iterations * 1000000.0; // microseconds
    printf("%-40s: %8.3f s total, %8.2f us/call\n", name, time_seconds, per_call);
}

static void print_header() {
    printf("\n");
    printf("================================================================\n");
    printf("  E-Ink GFX Library Performance Benchmarks\n");
    printf("================================================================\n");
    printf("  Iterations: %d\n", BENCHMARK_ITERATIONS);
    printf("  Canvas Size: %d x %d\n", CANVAS_WIDTH, CANVAS_HEIGHT);
    printf("================================================================\n");
    printf("%-40s %18s %15s\n", "Benchmark", "Total (s)", "Per Call (us)");
    printf("----------------------------------------------------------------\n");
}

static void print_footer() {
    printf("================================================================\n");
    printf("\n");
}

int main() {
    printf("E-Ink GFX Library - Performance Benchmarks\n");
    printf("==========================================\n\n");
    
    /* Seed random number generator */
    srand((unsigned int)time(NULL));
    
    print_header();
    
    /* Run benchmarks */
    BenchmarkResult results[] = {
        {"Canvas create/destroy", benchmark_canvas_create_destroy()},
        {"Canvas clear", benchmark_canvas_clear()},
        {"Draw pixel (random)", benchmark_draw_pixel()},
        {"Draw rect (random)", benchmark_draw_rect()},
        {"Viewport create/destroy", benchmark_viewport_create_destroy()},
        {"Pipeline create/destroy", benchmark_pipeline_create_destroy()},
    };
    
    for (int i = 0; i < (int)(sizeof(results) / sizeof(results[0])); i++) {
        if (results[i].time_seconds >= 0) {
            print_result(results[i].name, results[i].time_seconds, BENCHMARK_ITERATIONS);
        }
    }
    
    print_footer();
    
    return 0;
}
