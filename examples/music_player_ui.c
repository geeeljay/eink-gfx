/**
 * Music Player UI Example
 * 
 * Creates a simple music player UI with:
 * - Album art placeholder (box with X)
 * - 4 control buttons (Play, Stop, Next, Previous) using pixel symbols
 * 
 * Outputs to music_player.pgm
 * 
 * Compile and run:
 *   gcc -I../src music_player_ui.c ../build/libeinkgfx.a -lm -o music_player_ui
 *   ./music_player_ui
 */

#include <stdio.h>
#include <stdlib.h>
#include "../src/einkgfx.h"

#define CANVAS_WIDTH  200
#define CANVAS_HEIGHT 200

int main(void);

/* Symbol sizes */
#define ALBUM_SIZE     80
#define BUTTON_SIZE    30
#define BUTTON_PADDING 10

/* =========================================================================
 * Draw UI Elements
 * =========================================================================
 */

/**
 * Draw album art placeholder - a box with an X in the middle
 */
static void draw_album_art(Canvas *c, const Viewport *v, int x, int y, int size) {
    /* Draw the album art box */
    draw_rect(c, v, x, y, size, size, 150);
    
    /* Draw X in the box (diagonal lines using pixels) */
    (void)size; /* Suppress unused variable warning */
    
    /* Top-left to bottom-right diagonal */
    for (int i = 0; i < size - 10; i++) {
        int px = x + i;
        int py = y + i;
        draw_pixel(c, v, px, py, 50);
    }
    
    /* Top-right to bottom-left diagonal */
    for (int i = 0; i < size - 10; i++) {
        int px = x + size - 1 - i;
        int py = y + i;
        draw_pixel(c, v, px, py, 50);
    }
}

/**
 * Draw play/pause button - triangle pointing right (>) 
 */
static void draw_play_button(Canvas *c, const Viewport *v, int x, int y, int size) {
    /* Draw button background */
    draw_rect(c, v, x, y, size, size, 180);
    
    /* Draw play triangle (>) in the center */
    int cx = x + size / 2;
    int cy = y + size / 2;
    int tri_size = size / 3;
    
    /* Create triangle with pixels */
    for (int dy = -tri_size; dy <= tri_size; dy++) {
        for (int dx = 0; dx <= tri_size; dx++) {
            /* Only draw where dy <= dx (forms right triangle) */
            if (abs(dy) <= dx) {
                draw_pixel(c, v, cx + dx, cy + dy, 255);
            }
        }
    }
}

/**
 * Draw stop button - solid square
 */
static void draw_stop_button(Canvas *c, const Viewport *v, int x, int y, int size) {
    /* Draw button background */
    draw_rect(c, v, x, y, size, size, 180);
    
    /* Draw filled square in center (slightly smaller) */
    int padding = size / 4;
    draw_rect(c, v, x + padding, y + padding, size - padding * 2, size - padding * 2, 50);
}

/**
 * Draw next button - double right chevron (>>)
 */
static void draw_next_button(Canvas *c, const Viewport *v, int x, int y, int size) {
    /* Draw button background */
    draw_rect(c, v, x, y, size, size, 180);
    
    int cx = x + size / 2;
    int cy = y + size / 2;
    int tri_size = size / 4;
    
    /* Draw first > */
    for (int dy = -tri_size; dy <= tri_size; dy++) {
        for (int dx = 0; dx <= tri_size; dx++) {
            if (abs(dy) <= dx) {
                draw_pixel(c, v, cx - tri_size + dx, cy + dy, 255);
            }
        }
    }
    
    /* Draw second > */
    for (int dy = -tri_size; dy <= tri_size; dy++) {
        for (int dx = 0; dx <= tri_size; dx++) {
            if (abs(dy) <= dx) {
                draw_pixel(c, v, cx + tri_size + dx, cy + dy, 255);
            }
        }
    }
}

/**
 * Draw previous button - double left chevron (<<)
 */
static void draw_prev_button(Canvas *c, const Viewport *v, int x, int y, int size) {
    /* Draw button background */
    draw_rect(c, v, x, y, size, size, 180);
    
    int cx = x + size / 2;
    int cy = y + size / 2;
    int tri_size = size / 4;
    
    /* Draw first < */
    for (int dy = -tri_size; dy <= tri_size; dy++) {
        for (int dx = 0; dx <= tri_size; dx++) {
            if (abs(dy) <= dx) {
                draw_pixel(c, v, cx + tri_size - dx, cy + dy, 255);
            }
        }
    }
    
    /* Draw second < */
    for (int dy = -tri_size; dy <= tri_size; dy++) {
        for (int dx = 0; dx <= tri_size; dx++) {
            if (abs(dy) <= dx) {
                draw_pixel(c, v, cx - tri_size - dx, cy + dy, 255);
            }
        }
    }
}

/* =========================================================================
 * Main
 * =========================================================================
 */

int main() {
    Canvas *canvas;
    Viewport *viewport;
    UIScreen screen;
    
    /* Create pipeline */
    if (!einkgfx_pipeline_create(&canvas, &viewport, &screen, CANVAS_WIDTH, CANVAS_HEIGHT)) {
        fprintf(stderr, "Failed to create pipeline\n");
        return 1;
    }
    
    /* Clear canvas to light gray background */
    canvas_clear(canvas, 220);
    
    /* Calculate positions */
    int album_x = (CANVAS_WIDTH - ALBUM_SIZE) / 2;
    int album_y = 20;
    
    int button_start_y = album_y + ALBUM_SIZE + 20;
    int button_width = BUTTON_SIZE;
    (void)BUTTON_SIZE; /* Suppress unused variable warning for height */
    
    /* Calculate button positions (centered) */
    int total_buttons_width = 4 * button_width + 3 * BUTTON_PADDING;
    int buttons_start_x = (CANVAS_WIDTH - total_buttons_width) / 2;
    
    /* Draw UI elements */
    
    /* 1. Album art placeholder */
    draw_album_art(canvas, viewport, album_x, album_y, ALBUM_SIZE);
    
    /* 2. Buttons (from left to right: Previous, Play, Stop, Next) */
    
    /* Previous button */
    int x = buttons_start_x;
    draw_prev_button(canvas, viewport, x, button_start_y, button_width);
    
    /* Play button */
    x += button_width + BUTTON_PADDING;
    draw_play_button(canvas, viewport, x, button_start_y, button_width);
    
    /* Stop button */
    x += button_width + BUTTON_PADDING;
    draw_stop_button(canvas, viewport, x, button_start_y, button_width);
    
    /* Next button */
    x += button_width + BUTTON_PADDING;
    draw_next_button(canvas, viewport, x, button_start_y, button_width);
    
    /* Save to PGM file */
    if (!display_update(canvas->buf, canvas->width, canvas->height)) {
        printf("Music player UI saved to /mnt/eink/frame.pgm\n");
    } else {
        /* Try to save to current directory if /mnt/eink doesn't exist */
        FILE *f = fopen("music_player.pgm", "wb");
        if (f) {
            fprintf(f, "P5 %d %d 255\n", canvas->width, canvas->height);
            fwrite(canvas->buf, 1, canvas->width * canvas->height, f);
            fclose(f);
            printf("Music player UI saved to music_player.pgm\n");
        } else {
            fprintf(stderr, "Failed to save PGM file\n");
        }
    }
    
    /* Cleanup */
    einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    
    return 0;
}
