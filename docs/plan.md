### **1. Core System Architecture**

The engine separates tasks into a highly efficient pipeline that avoids data duplication:

```
 [1. Static Data Source] ──► Pointers to raw, un-allocated event data strings.
         │
         ▼
 [2. UIScreen Context]   ──► Linear structural layout and positioning pass.
         │
         ▼
 [3. Viewport Camera]    ──► Transforms coordinates and handles native rotation.
         │
         ▼
 [4. Canvas VRAM]        ──► Flat, fixed-size physical pixel layout in RAM.

```

---

### **2. Complete Refined Code Pipeline**

```c
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ELEMENTS        32
#define FONT_CHAR_WIDTH     8
#define FONT_CHAR_HEIGHT    8

// --- Core Graphics Types ---

typedef enum {
    ORIENTATION_PORTRAIT,
    ORIENTATION_LANDSCAPE
} Orientation;

typedef struct {
    int width;
    int height;
    uint8_t *pixels; // Row-major physical framebuffer
} Canvas;

typedef struct {
    int x, y;              // Physical offsets on the canvas
    int width, height;     // Logical dimensions of the viewing window
    Orientation orientation; 
} Viewport;

// Forward declaration for polymorphic dispatch
struct UIElement;
typedef void (*DrawFunc)(Canvas *c, const Viewport *v, const struct UIElement *el, int screen_y);

typedef struct UIElement {
    DrawFunc draw;     // Virtual method pointer
    int local_x;       // Offset relative to viewport horizontal origin
    int virtual_y;     // Calculated by layout pass (World Space)
    int width;         // Explicit layout bounding box constraint width
    int height;        // Calculated dynamically by layout pass
    
    union {
        struct { const char *string; } title;
        struct { const char *label; } pill;
        struct { const char *body_text; } text;
    } data;
} UIElement;

typedef struct {
    UIElement elements[MAX_ELEMENTS];
    int element_count;
    int scroll_y;      // Viewport scroll offset tracking variable
    int total_y;       // Total document height computed inside Pass 1
} UIScreen;

// --- Low-Level Graphics Primitives ---

void draw_pixel(Canvas *c, const Viewport *v, int x, int y, uint8_t value) {
    int tx = x;
    int ty = y;

    // Handle Viewport Hardware Rotation natively at the pixel boundary
    if (v->orientation == ORIENTATION_LANDSCAPE) {
        tx = v->height - 1 - y;
        ty = x;
    }

    // Add physical screen positioning coordinates
    tx += v->x;
    ty += v->y;

    // Hard boundary clipping safety checks
    if (tx >= 0 && tx < c->width && ty >= 0 && ty < c->height) {
        c->pixels[ty * c->width + tx] = value;
    }
}

void draw_rect(Canvas *c, const Viewport *v, int x, int y, int w, int h, uint8_t val) {
    for (int sy = 0; sy < h; sy++) {
        for (int sx = 0; sx < w; sx++) {
            draw_pixel(c, v, x + sx, y + sy, val);
        }
    }
}

void draw_rect_outline(Canvas *c, const Viewport *v, int x, int y, int w, int h, uint8_t val) {
    for (int sx = 0; sx < w; sx++) { draw_pixel(c, v, x + sx, y, val); draw_pixel(c, v, x + sx, y + h - 1, val); }
    for (int sy = 0; sy < h; sy++) { draw_pixel(c, v, x, y + sy, val); draw_pixel(c, v, x + w - 1, y + sy, val); }
}

void draw_mock_string(Canvas *c, const Viewport *v, const char *str, int x, int y, int len) {
    for (int i = 0; i < len; i++) {
        draw_rect(c, v, x + (i * FONT_CHAR_WIDTH), y, FONT_CHAR_WIDTH - 1, FONT_CHAR_HEIGHT - 1, 200);
    }
}

// --- Text Formatting Helpers (Heap-Safe, Word-Aware) ---

// Looks backward from maximum line length constraints to isolate spaces and prevent breaking words mid-line
static int find_last_space(const char *text, int start, int max_len) {
    for (int i = start + max_len - 1; i >= start; i--) {
        if (text[i] == ' ' || text[i] == '\n') return i;
    }
    return start + max_len; // Fallback to hard break if a single word exceeds line boundary constraints
}

// --- Component Draw Behaviors (Polymorphic Identifiers) ---

static void draw_title_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    draw_mock_string(c, v, el->data.title.string, el->local_x, screen_y + 1, (int)strlen(el->data.title.string));
}

static void draw_pill_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    draw_rect_outline(c, v, el->local_x, screen_y, el->width, el->height, 255);
    draw_mock_string(c, v, el->data.pill.label, el->local_x + 4, screen_y + 3, (int)strlen(el->data.pill.label));
}

static void draw_text_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    int chars_per_line = el->width / FONT_CHAR_WIDTH;
    if (chars_per_line <= 0) chars_per_line = 1;

    const char *text = el->data.text.body_text;
    int text_len = (int)strlen(text);
    int rendered_chars = 0;
    int line_offset_y = 0;

    // Process processing loops without mutating underlying source strings or storing copies on the heap
    while (rendered_chars < text_len) {
        int end = rendered_chars + chars_per_line;
        if (end > text_len) end = text_len;

        // Perform look-ahead check for word separation boundaries
        if (end < text_len && text[end] != ' ' && text[end] != '\n') {
            end = find_last_space(text, rendered_chars, chars_per_line);
        }

        int chunk_len = end - rendered_chars;

        // Draw character segments directly into the framebuffer if they hit visible space windows
        if (screen_y + line_offset_y >= 0 && screen_y + line_offset_y < v->height) {
            draw_mock_string(c, v, text + rendered_chars, el->local_x, screen_y + line_offset_y, chunk_len);
        }

        rendered_chars = end;
        
        // Advance past space dividers at the start of upcoming line segments cleanly
        while (rendered_chars < text_len && text[rendered_chars] == ' ') {
            rendered_chars++;
        }
        line_offset_y += FONT_CHAR_HEIGHT;
    }
}

// --- Layout Engine Pipeline ---

int calculate_wrapped_text_height(const char *text, int max_width) {
    int chars_per_line = max_width / FONT_CHAR_WIDTH;
    if (chars_per_line <= 0) chars_per_line = 1;

    int text_len = (int)strlen(text);
    int lines = 0;
    int index = 0;

    while (index < text_len) {
        int end = index + chars_per_line;
        if (end > text_len) end = text_len;

        if (end < text_len && text[end] != ' ' && text[end] != '\n') {
            end = find_last_space(text, index, chars_per_line);
        }
        index = end;
        while (index < text_len && text[index] == ' ') index++;
        lines++;
    }
    return lines * FONT_CHAR_HEIGHT;
}

// Pass 1: Structural Geometry Calculation Pipeline
void calculate_screen_layout(UIScreen *screen) {
    int cursor_y = 0;
    int spacing = 6; 

    for (int i = 0; i < screen->element_count; i++) {
        UIElement *el = &screen->elements[i];
        el->virtual_y = cursor_y;

        if (el->draw == draw_title_element) {
            el->height = FONT_CHAR_HEIGHT + 2;
        } else if (el->draw == draw_pill_element) {
            el->height = FONT_CHAR_HEIGHT + 6;
        } else if (el->draw == draw_text_element) {
            el->height = calculate_wrapped_text_height(el->data.text.body_text, el->width);
        }
        cursor_y += el->height + spacing;
    }
    screen->total_y = cursor_y;
}

// Pass 2: Rendering with Linear Visibility Culling Dispatches
void render_screen(const UIScreen *screen, const Viewport *v, Canvas *canvas) {
    for (int i = 0; i < screen->element_count; i++) {
        const UIElement *el = &screen->elements[i];
        int screen_y = el->virtual_y - screen->scroll_y;
        
        // Early Out Execution Checks
        if (screen_y + el->height < 0) continue; 
        if (screen_y >= v->height) break;        

        if (el->draw != NULL) {
            el->draw(canvas, v, el, screen_y);
        }
    }
}

// --- Encapsulated Navigation Logic ---

void ui_screen_scroll(UIScreen *screen, int delta_y, int viewport_height) {
    screen->scroll_y += delta_y;
    int max_scroll = screen->total_y - viewport_height;
    if (max_scroll < 0) max_scroll = 0;
    
    // Clamp values securely to maintain operational boundary rules
    if (screen->scroll_y < 0) screen->scroll_y = 0;
    if (screen->scroll_y > max_scroll) screen->scroll_y = max_scroll;
}

// --- UI Element Component Factory ---

static UIElement* allocate_next_element(UIScreen *screen) {
    if (screen->element_count >= MAX_ELEMENTS) return NULL; // Standard safety guard
    return &screen->elements[screen->element_count++];
}

UIElement* ui_factory_create_title(UIScreen *screen, int local_x, const char *text) {
    UIElement *el = allocate_next_element(screen);
    if (!el) return NULL;
    el->draw = draw_title_element;
    el->local_x = local_x;
    el->data.title.string = text; // Points directly to persistent data segment strings
    return el;
}

UIElement* ui_factory_create_pill(UIScreen *screen, int local_x, int fixed_width, const char *label) {
    UIElement *el = allocate_next_element(screen);
    if (!el) return NULL;
    el->draw = draw_pill_element;
    el->local_x = local_x;
    el->width = fixed_width;
    el->data.pill.label = label;
    return el;
}

UIElement* ui_factory_create_text(UIScreen *screen, int local_x, int constraint_width, const char *body) {
    UIElement *el = allocate_next_element(screen);
    if (!el) return NULL;
    el->draw = draw_text_element;
    el->local_x = local_x;
    el->width = constraint_width;
    el->data.text.body_text = body;
    return el;
}

// --- System Entry Context ---

int main(void) {
    // Allocation of local hardware frame configuration (128x64 display size)
    Canvas hardware_canvas = {128, 64, calloc(128 * 64, sizeof(uint8_t))};
    Viewport camera = {0, 0, 128, 64, ORIENTATION_PORTRAIT};

    UIScreen agenda_screen = {0};

    // Declarative assembly using direct pointers to clean immutable data strings
    ui_factory_create_title(&agenda_screen, 4, "DAILY AGENDA");
    ui_factory_create_pill(&agenda_screen, 4, 72, "09:30 AM");
    ui_factory_create_text(&agenda_screen, 8, 112, "Sync with Core Engineering Team regarding memory maps.");
    ui_factory_create_pill(&agenda_screen, 4, 72, "14:00 PM");
    ui_factory_create_text(&agenda_screen, 8, 112, "Review device tree bindings for e-ink displays.");

    // Execute Layout Engine Pass 1
    calculate_screen_layout(&agenda_screen);

    // Apply structured scrolling shift safely via helper abstractions
    ui_screen_scroll(&agenda_screen, 24, camera.height);

    // Render elements through viewport boundaries directly to Canvas
    render_screen(&agenda_screen, &camera, &hardware_canvas);

    // Cleanup
    free(hardware_canvas.pixels);
    return 0;
}

```

---

### **3. Engineering Enhancements Added**

1. **Word Boundary Protection:** The system now parses text without slicing strings on the heap. It uses `find_last_space()` to locate valid line breaks on-the-fly, preventing truncated words while using zero runtime memory allocations.
2. **Abstracted Scroll Controller:** The new `ui_screen_scroll()` wrapper isolates the bounding constraints of your layouts from your hardware setup. It guarantees that the viewport window will never over-scroll into dead regions, even if content height is lower than viewport constraints.
3. **Optimized Pointer-Passing Interface:** Notice how `draw_mock_string()` was redesigned. Instead of passing an extracted string buffer slice requiring a null terminator `\0`, it now accepts a **direct index offset pointer and length count** (`const char *str, int len`). This entirely eliminates the need for volatile local `strncpy()` or `chunk[32]` data copies on the stack.
