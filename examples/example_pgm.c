#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "einkgfx.h"

/* =========================================================================
 * PGM File Output Example
 *
 * This program creates a canvas, renders content using the library's
 * rendering pipeline, and saves it as a PGM file.
 * PGM implementation based on display_stub.c
 *
 * Compile with: gcc -I../src -o example_pgm example_pgm.c ../build/libeinkgfx.a
 * Run with: ./example_pgm [output.pgm]
 * =========================================================================
 */

/**
 * Save canvas to a PGM file (P5 binary format).
 * Based on the implementation in display_stub.c
 *
 * @param canvas The canvas to save
 * @param filename The output filename
 * @return true on success, false on failure
 */
static bool save_canvas_as_pgm(const Canvas *canvas, const char *filename) {
    if (NULL == canvas || NULL == canvas->buf || NULL == filename) {
        return false;
    }

    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("Failed to open file for writing");
        return false;
    }

    /* Write PGM header (P5 = binary, width, height, max value 255) */
    fprintf(f, "P5 %d %d 255\n", canvas->width, canvas->height);

    /* Write binary pixel data */
    size_t written = fwrite(canvas->buf, 1, canvas->width * canvas->height, f);
    fclose(f);

    if (written != (size_t)(canvas->width * canvas->height)) {
        fprintf(stderr, "Failed to write complete image data\n");
        return false;
    }

    return true;
}

/**
 * Create sample content using the library's rendering pipeline.
 */
static void create_sample_content(Canvas *canvas, Viewport *viewport) {
    if (NULL == canvas || NULL == viewport) {
        return;
    }

    canvas_clear(canvas, 0);

    /* Draw some rectangles using the library primitives */
    draw_rect(canvas, viewport, 5, 5, 20, 20, 255);
    draw_rect(canvas, viewport, 40, 5, 20, 20, 128);
    draw_rect(canvas, viewport, 75, 5, 20, 20, 64);

    /* Draw outlines */
    draw_rect_outline(canvas, viewport, 5, 35, 30, 15, 255);
    draw_rect_outline(canvas, viewport, 50, 35, 30, 15, 200);

    /* Draw some "text" using mock strings */
    draw_mock_string(canvas, viewport, "PGM", 55, 10, 3);
}

/**
 * Main entry point.
 */
int main(int argc, char *argv[]) {
    const char *output_filename = "output.pgm";

    /* Parse command line arguments */
    if (argc > 1) {
        output_filename = argv[1];
    }

    printf("E-Ink Graphics Library - PGM Output Example\n");
    printf("============================================\n\n");

    /* Initialize library */
    if (einkgfx_init() != true) {
        fprintf(stderr, "Error: Failed to initialize library\n");
        return 1;
    }

    printf("Creating 128x64 canvas...\n");
    Canvas *canvas = canvas_create(500, 600);
    Viewport *viewport = viewport_create(500, 600, 0, 0);

    if (NULL == canvas || NULL == viewport) {
        fprintf(stderr, "Error: Failed to create canvas or viewport\n");
        einkgfx_shutdown();
        return 1;
    }

    /* Create content using library rendering */
    printf("Rendering sample content...\n");
    create_sample_content(canvas, viewport);

    /* Save as PGM */
    printf("Saving to '%s'...\n", output_filename);
    if (save_canvas_as_pgm(canvas, output_filename)) {
        printf("Success! PGM file saved.\n");
        printf("You can view it with: display %s (ImageMagick)\n", output_filename);
        printf("  or: eog %s (GNOME Image Viewer)\n", output_filename);
    } else {
        fprintf(stderr, "Error: Failed to save PGM file\n");
        canvas_destroy(&canvas);
        viewport_destroy(&viewport);
        einkgfx_shutdown();
        return 1;
    }

    /* Cleanup */
    canvas_destroy(&canvas);
    viewport_destroy(&viewport);
    einkgfx_shutdown();

    return 0;
}
