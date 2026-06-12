#ifndef EINKGFX_H
#define EINKGFX_H

/**
 * @file einkgfx.h
 * @brief Master header for E-Ink Graphics Library
 * 
 * This is the main public header file for the eink-gfx-lib library.
 * It includes all the public APIs from the various subsystems.
 * 
 * Architecture Pipeline (from docs/plan.md):
 *   [1. Static Data Source] -> [2. UIScreen Context] -> 
 *   [3. Viewport Camera] -> [4. Canvas VRAM]
 */

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Include all subsystem headers
 * =========================================================================
 */

#include "core/types.h"
#include "canvas/canvas.h"
#include "viewport/viewport.h"
#include "data/data_source.h"
#include "ui/ui_element.h"
#include "ui/ui_screen.h"
#include "ui/ui_factory.h"
#include "display/display.h"

/* =========================================================================
 * Library Version Information
 * =========================================================================
 */

/** Library version string */
extern const char* einkgfx_version(void);

/** Library name */
extern const char* einkgfx_name(void);

/* =========================================================================
 * Library Initialization and Cleanup
 * =========================================================================
 */

/**
 * Initialize the eink-gfx library.
 * 
 * This function should be called once at the start of the program.
 * It initializes any internal state and prepares the library for use.
 * 
 * @return true if initialization succeeded, false otherwise
 */
bool einkgfx_init(void);

/**
 * Shutdown the eink-gfx library.
 * 
 * This function should be called once at the end of the program.
 * It cleans up any internal state and releases resources.
 */
void einkgfx_shutdown(void);

/* =========================================================================
 * Full Pipeline Convenience Functions
 * =========================================================================
 */

/**
 * Create a complete rendering pipeline with default parameters.
 * 
 * This is a convenience function that creates a Canvas and Viewport
 * with sensible defaults for common use cases. The screen is stack-allocated
 * by the caller and passed in to be initialized.
 * 
 * @param canvas_out Pointer to store the created Canvas pointer
 * @param viewport_out Pointer to store the created Viewport pointer
 * @param screen The UIScreen to initialize (stack-allocated by caller)
 * @param width The width of the canvas/viewport
 * @param height The height of the canvas/viewport
 * @return true if all components were created successfully
 */
bool einkgfx_pipeline_create(Canvas **canvas_out, Viewport **viewport_out, 
                            UIScreen *screen, uint32_t width, uint32_t height);

/**
 * Destroy a complete rendering pipeline.
 * 
 * This is a convenience function that destroys a Canvas and Viewport
 * that were created together. The screen is stack-allocated and not destroyed.
 * 
 * @param canvas Pointer to the Canvas pointer to destroy
 * @param viewport Pointer to the Viewport pointer to destroy
 * @param screen Pointer to the UIScreen (stack-allocated, not destroyed)
 */
void einkgfx_pipeline_destroy(Canvas **canvas, Viewport **viewport, UIScreen *screen);

/**
 * Render a static data source to a canvas using the full pipeline.
 * 
 * This convenience function takes a StaticDataSource and renders it to a canvas
 * using the provided viewport. It performs both layout calculation (Pass 1) and
 * rendering (Pass 2).
 * 
 * @param c The canvas to render to
 * @param v The viewport to use for coordinate transformation
 * @param screen The UIScreen containing UI elements (built from data source)
 * @param data_source The StaticDataSource containing the data to render
 */
void einkgfx_render_data_source(Canvas *c, const Viewport *v, UIScreen *screen, 
                                const StaticDataSource *data_source);

#ifdef __cplusplus
}
#endif

#endif // EINKGFX_H
