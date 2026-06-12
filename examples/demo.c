#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "einkgfx.h"

/* =========================================================================
 * E-Ink Graphics Library Demo Program
 * 
 * This program demonstrates the complete pipeline:
 * [Static Data Source] -> [UIScreen Context] -> [Viewport Camera] -> [Canvas VRAM]
 * 
 * Compile with: gcc -I../src -o demo demo.c ../build/libeinkgfx.a
 * Run with: ./demo
 * =========================================================================
 */

/**
 * Print canvas content as ASCII art to the console.
 * This is useful for visualizing the output in a terminal.
 */
static void print_canvas_as_ascii(const Canvas *c) {
    if (NULL == c || NULL == c->buf) {
        printf("Cannot print NULL canvas\n");
        return;
    }
    
    printf("Canvas (%dx%d):\n", c->width, c->height);
    printf("+");
    for (uint32_t x = 0; x < c->width; x++) {
        printf("-");
    }
    printf("+\n");
    
    for (uint32_t y = 0; y < c->height; y++) {
        printf("|");
        for (uint32_t x = 0; x < c->width; x++) {
            unsigned char pixel = c->buf[y * c->width + x];
            if (pixel == 0) {
                printf(" ");
            } else if (pixel < 85) {
                printf(".");
            } else if (pixel < 170) {
                printf("o");
            } else {
                printf("O");
            }
        }
        printf("|\n");
    }
    
    printf("+");
    for (uint32_t x = 0; x < c->width; x++) {
        printf("-");
    }
    printf("+\n");
}

/**
 * Print statistics about the rendered canvas.
 */
static void print_canvas_stats(const Canvas *c) {
    if (NULL == c || NULL == c->buf) {
        printf("Cannot compute stats for NULL canvas\n");
        return;
    }
    
    int dark = 0, mid = 0, light = 0, white = 0;
    for (uint32_t y = 0; y < c->height; y++) {
        for (uint32_t x = 0; x < c->width; x++) {
            unsigned char pixel = c->buf[y * c->width + x];
            if (pixel == 0) {
                white++;
            } else if (pixel < 85) {
                dark++;
            } else if (pixel < 170) {
                mid++;
            } else {
                light++;
            }
        }
    }
    
    int total = c->width * c->height;
    printf("Canvas Statistics:\n");
    printf("  Total pixels: %d\n", total);
    printf("  White (0):    %d (%.1f%%)\n", white, 100.0 * white / total);
    printf("  Dark (0-84):  %d (%.1f%%)\n", dark, 100.0 * dark / total);
    printf("  Mid (85-169): %d (%.1f%%)\n", mid, 100.0 * mid / total);
    printf("  Light (170+): %d (%.1f%%)\n", light, 100.0 * light / total);
}

/**
 * Create a sample static data source with daily agenda items.
 */
static void create_sample_data_source(StaticDataSource *data_source) {
    static_data_source_init(data_source);
    
    /* Add daily agenda items */
    static_data_source_add_entry(
        data_source,
        "Daily Agenda",
        NULL,
        NULL
    );
    
    static_data_source_add_entry(
        data_source,
        "Morning",
        "09:30 AM",
        "Sync with Core Engineering Team regarding memory maps and device tree bindings"
    );
    
    static_data_source_add_entry(
        data_source,
        "Afternoon",
        "02:00 PM",
        "Review device tree bindings for e-ink displays and test on hardware"
    );
    
    static_data_source_add_entry(
        data_source,
        "Evening",
        "05:00 PM",
        "Prepare documentation for next sprint planning"
    );
    
    static_data_source_add_entry(
        data_source,
        "Reminders",
        NULL,
        "Don't forget: Submit timesheet, Check email, Backup work"
    );
}

/**
 * Build a UI screen from a static data source.
 */
static void build_screen_from_data_source(UIScreen *screen, 
                                         const StaticDataSource *data_source) {
    if (NULL == screen || NULL == data_source) {
        return;
    }
    
    ui_screen_init(screen);
    
    int32_t count = static_data_source_get_entry_count(data_source);
    
    for (int32_t i = 0; i < count; i++) {
        const StaticDataEntry *entry = static_data_source_get_entry(data_source, i);
        if (NULL == entry) {
            continue;
        }
        
        /* Add title if present */
        if (NULL != entry->title) {
            UIElement title_el = ui_factory_create_title(entry->title, 0);
            ui_factory_add_element(screen, title_el, 4);
        }
        
        /* Add time as a pill if present */
        if (NULL != entry->time) {
            UIElement pill_el = ui_factory_create_pill(entry->time, 72);
            ui_factory_add_element(screen, pill_el, 4);
        }
        
        /* Add body text if present */
        if (NULL != entry->body) {
            UIElement text_el = ui_factory_create_text(entry->body, 112);
            ui_factory_add_element(screen, text_el, 8);
        }
    }
}

/**
 * Interactive demo: render and allow scrolling.
 */
static void interactive_demo(void) {
    printf("\n=== E-Ink Graphics Library - Interactive Demo ===\n\n");
    
    Canvas *canvas = canvas_create(128, 64);
    Viewport *viewport = viewport_create(128, 64, 0, 0);
    UIScreen screen;
    
    if (NULL == canvas || NULL == viewport) {
        printf("Error: Failed to create canvas or viewport\n");
        return;
    }
    
    /* Create sample data source */
    StaticDataSource data_source;
    create_sample_data_source(&data_source);
    
    /* Build screen from data source */
    build_screen_from_data_source(&screen, &data_source);
    
    /* Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    printf("Screen has %d elements, total height: %d pixels\n", 
           screen.element_count, screen.total_y);
    printf("Viewport size: %dx%d\n", viewport->width, viewport->height);
    printf("\nCommands:\n");
    printf("  [Enter] - Redraw current view\n");
    printf("  [Up Arrow] or 'w' - Scroll up\n");
    printf("  [Down Arrow] or 's' - Scroll down\n");
    printf("  [q] - Quit\n\n");
    
    int scroll_delta = 0;
    char command[8];
    
    do {
        /* Apply scroll */
        if (scroll_delta != 0) {
            ui_screen_scroll(&screen, scroll_delta);
            printf("Scroll position: %d / %d\n", screen.scroll_y, 
                   screen.total_y - (int)viewport->height);
        }
        
        /* Render */
        canvas_clear(canvas, 0);
        render_screen(canvas, viewport, &screen);
        
        /* Print canvas */
        print_canvas_as_ascii(canvas);
        print_canvas_stats(canvas);
        
        scroll_delta = 0;
        
        printf("\nEnter command: ");
        fflush(stdout);
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        if (strchr(command, '\n') == NULL) {
            /* Clear input buffer */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        
        if (command[0] == 'q' || command[0] == 'Q') {
            break;
        } else if (command[0] == 'w' || command[0] == 'W' || 
                   strcmp(command, "\x1b[A") == 0) {
            scroll_delta = -10; /* Scroll up */
        } else if (command[0] == 's' || command[0] == 'S' ||
                   strcmp(command, "\x1b[B") == 0) {
            scroll_delta = 10; /* Scroll down */
        } else if (command[0] == '\n' || command[0] == '\r') {
            scroll_delta = 0; /* Just redraw */
        } else {
            printf("Unknown command. Try 'w', 's', or 'q'\n");
        }
        
        printf("\n");
    } while (1);
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    printf("Demo complete.\n");
}

/**
 * Non-interactive demo: render all views and show statistics.
 */
static void non_interactive_demo(void) {
    printf("\n=== E-Ink Graphics Library - Non-Interactive Demo ===\n\n");
    
    Canvas *canvas = canvas_create(128, 64);
    Viewport *viewport = viewport_create(128, 64, 0, 0);
    UIScreen screen;
    
    if (NULL == canvas || NULL == viewport) {
        printf("Error: Failed to create canvas or viewport\n");
        return;
    }
    
    /* Create sample data source */
    StaticDataSource data_source;
    create_sample_data_source(&data_source);
    
    /* Build screen from data source */
    build_screen_from_data_source(&screen, &data_source);
    
    /* Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    printf("Screen Configuration:\n");
    printf("  Elements: %d\n", screen.element_count);
    printf("  Total height: %d pixels\n", screen.total_y);
    printf("  Viewport: %dx%d\n\n", viewport->width, viewport->height);
    
    /* Render at different scroll positions */
    int max_scroll = screen.total_y - (int)viewport->height;
    if (max_scroll < 0) max_scroll = 0;
    
    printf("Rendering views at different scroll positions:\n\n");
    
    for (int scroll_pos = 0; scroll_pos <= max_scroll; scroll_pos += max_scroll / 3) {
        if (scroll_pos > max_scroll) scroll_pos = max_scroll;
        
        screen.scroll_y = scroll_pos;
        
        canvas_clear(canvas, 0);
        render_screen(canvas, viewport, &screen);
        
        printf("--- Scroll position: %d / %d ---\n", scroll_pos, max_scroll);
        print_canvas_stats(canvas);
        printf("\n");
    }
    
    /* Test with landscape orientation */
    printf("\n--- Landscape Orientation ---\n");
    viewport_set_orientation(viewport, VIEWPORT_LANDSCAPE);
    screen.scroll_y = 0;
    canvas_clear(canvas, 0);
    render_screen(canvas, viewport, &screen);
    print_canvas_stats(canvas);
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    
    printf("\nDemo complete.\n");
}

/**
 * Performance test: measure rendering speed.
 */
static void performance_test(void) {
    printf("\n=== Performance Test ===\n\n");
    
    Canvas *canvas = canvas_create(128, 64);
    Viewport *viewport = viewport_create(128, 64, 0, 0);
    UIScreen screen;
    
    if (NULL == canvas || NULL == viewport) {
        printf("Error: Failed to create canvas or viewport\n");
        return;
    }
    
    /* Create sample data source */
    StaticDataSource data_source;
    create_sample_data_source(&data_source);
    
    /* Build screen from data source */
    build_screen_from_data_source(&screen, &data_source);
    
    /* Calculate layout */
    calculate_screen_layout(&screen, viewport->width);
    
    /* Warm-up */
    for (int i = 0; i < 10; i++) {
        canvas_clear(canvas, 0);
        render_screen(canvas, viewport, &screen);
    }
    
    /* Timed rendering */
    volatile int iterations = 100;
    
    printf("Rendering %d frames...\n", iterations);
    for (int i = 0; i < iterations; i++) {
        canvas_clear(canvas, 0);
        render_screen(canvas, viewport, &screen);
    }
    
    printf("Performance test complete.\n");
    
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
}

/**
 * Show library information.
 */
static void show_library_info(void) {
    printf("\n=== Library Information ===\n");
    printf("Name: %s\n", einkgfx_name());
    printf("Version: %s\n", einkgfx_version());
    printf("\nConstants:\n");
    printf("  MAX_ELEMENTS: %d\n", MAX_ELEMENTS);
    printf("  FONT_CHAR_WIDTH: %d\n", FONT_CHAR_WIDTH);
    printf("  FONT_CHAR_HEIGHT: %d\n", FONT_CHAR_HEIGHT);
    printf("  MAX_DATA_ENTRIES: %d\n", MAX_DATA_ENTRIES);
    printf("  MAX_DATA_STRING_LENGTH: %d\n", MAX_DATA_STRING_LENGTH);
}

/**
 * Main entry point.
 */
int main(int argc, char *argv[]) {
    printf("E-Ink Graphics Library Demo\n");
    printf("==============================\n\n");
    
    /* Initialize library */
    if (einkgfx_init() != true) {
        printf("Error: Failed to initialize library\n");
        return 1;
    }
    
    show_library_info();
    
    /* Check command line arguments */
    int mode = 1; /* Default: non-interactive */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--interactive") == 0 || strcmp(argv[i], "-i") == 0) {
            mode = 1; /* Interactive */
        } else if (strcmp(argv[i], "--non-interactive") == 0 || strcmp(argv[i], "-n") == 0) {
            mode = 0; /* Non-interactive */
        } else if (strcmp(argv[i], "--performance") == 0 || strcmp(argv[i], "-p") == 0) {
            mode = 2; /* Performance test */
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [OPTIONS]\n\n", argv[0]);
            printf("Options:\n");
            printf("  -i, --interactive     Run interactive demo\n");
            printf("  -n, --non-interactive Run non-interactive demo (default)\n");
            printf("  -p, --performance     Run performance test\n");
            printf("  -h, --help            Show this help message\n");
            einkgfx_shutdown();
            return 0;
        }
    }
    
    switch (mode) {
        case 0:
            non_interactive_demo();
            break;
        case 1:
            interactive_demo();
            break;
        case 2:
            performance_test();
            break;
        default:
            non_interactive_demo();
            break;
    }
    
    /* Shutdown library */
    einkgfx_shutdown();
    
    return 0;
}
