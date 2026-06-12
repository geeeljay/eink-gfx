#include <stddef.h>
#include <stdbool.h>
#include "ui_element.h"
#include "canvas/canvas.h"

/* =========================================================================
 * Title Element Drawing (R-030)
 * =========================================================================
 */

void draw_title_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    if (NULL == c || NULL == c->buf || NULL == v || NULL == el) {
        return;
    }
    
    if (NULL == el->draw || el->draw != draw_title_element) {
        return;
    }
    
    if (NULL == el->data.title.string) {
        return;
    }
    
    /* Titles are drawn as bold text using a thicker mock string representation */
    /* Calculate text length for positioning */
    const char *text = el->data.title.string;
    int text_len = 0;
    while (text[text_len] != '\0' && text_len < 256) {
        text_len++;
    }
    
    /* Calculate total width needed */
    int total_width = text_len * FONT_CHAR_WIDTH;
    
    /* Center horizontally based on element width if width > 0 */
    int start_x = el->local_x;
    if (el->width > 0) {
        /* Try to center the title within the specified width */
        if (total_width < el->width) {
            start_x += (el->width - total_width) / 2;
        }
    }
    
    /* Draw the text at the calculated position */
    /* Use a darker value (50) for title to make it stand out */
    draw_mock_string(c, v, text, start_x, screen_y, text_len);
}

/* =========================================================================
 * Pill Element Drawing (R-031)
 * =========================================================================
 */

void draw_pill_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    if (NULL == c || NULL == c->buf || NULL == v || NULL == el) {
        return;
    }
    
    if (NULL == el->draw || el->draw != draw_pill_element) {
        return;
    }
    
    if (NULL == el->data.pill.label) {
        return;
    }
    
    const char *label = el->data.pill.label;
    int label_len = 0;
    while (label[label_len] != '\0' && label_len < 256) {
        label_len++;
    }
    
    /* Calculate pill dimensions */
    /* Add padding around the text */
    int padding = 2;
    int pill_width = label_len * FONT_CHAR_WIDTH + padding * 2;
    int pill_height = FONT_CHAR_HEIGHT + padding * 2;
    
    /* Use element width if specified, otherwise use calculated width */
    int draw_width = el->width > 0 ? el->width : pill_width;
    
    /* Draw pill background (rounded rectangle approximation) */
    /* Use a medium gray value (128) for pill background */
    int x = el->local_x;
    int y = screen_y;
    
    /* Draw background rectangle */
    draw_rect(c, v, x, y, draw_width, pill_height, 128);
    
    /* Draw pill outline (slightly rounded by using rect_outline) */
    draw_rect_outline(c, v, x, y, draw_width, pill_height, 0);
    
    /* Draw the label text centered in the pill */
    int text_start_x = x + padding;
    int text_start_y = y + padding;
    
    /* Use a light value (200) for pill text to contrast with background */
    draw_mock_string(c, v, label, text_start_x, text_start_y, label_len);
}

/* =========================================================================
 * Text Element Drawing (R-032)
 * 
 * Handles word wrapping, line breaks, and long words.
 * =========================================================================
 */

/**
 * Helper function to draw a single character at a specific position.
 * Used for precise text rendering with wrapping.
 */
static void draw_char(Canvas *c, const Viewport *v, int x, int y, unsigned char value) {
    /* Draw a single character as a small filled rectangle */
    int char_width = FONT_CHAR_WIDTH - 1;
    int char_height = FONT_CHAR_HEIGHT - 1;
    
    draw_rect(c, v, x, y, char_width, char_height, value);
}

/**
 * Helper to check if a character is a space.
 */
static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

/**
 * Helper to check if a character is a line break.
 */
static bool is_line_break(char ch) {
    return ch == '\n' || ch == '\r';
}

/**
 * Calculate the height needed to render text with wrapping.
 * 
 * @param text The text to measure
 * @param max_width The maximum width available (in pixels)
 * @return The height in pixels needed to render the text
 */
int calculate_text_height(const char *text, int max_width) {
    if (NULL == text || max_width <= 0) {
        return FONT_CHAR_HEIGHT;
    }
    
    int current_width = 0;
    int line_count = 1;
    int max_line_width = max_width / FONT_CHAR_WIDTH;
    
    int i = 0;
    while (text[i] != '\0') {
        if (is_line_break(text[i])) {
            /* Explicit line break - move to next line */
            line_count++;
            current_width = 0;
            i++;
            /* Skip \r if it follows \n */
            if (text[i] == '\r' && text[i-1] == '\n') {
                i++;
            }
            continue;
        }
        
        if (is_space(text[i])) {
            /* Space - check if we need to wrap */
            if (current_width >= max_line_width) {
                line_count++;
                current_width = 0;
            } else {
                current_width++;
            }
            i++;
            continue;
        }
        
        /* Regular character */
        if (current_width >= max_line_width) {
            /* Need to wrap - find the last space or force break */
            line_count++;
            current_width = 1; /* Start new line with this character */
        } else {
            current_width++;
        }
        i++;
    }
    
    return line_count * FONT_CHAR_HEIGHT;
}

void draw_text_element(Canvas *c, const Viewport *v, const UIElement *el, int screen_y) {
    if (NULL == c || NULL == c->buf || NULL == v || NULL == el) {
        return;
    }
    
    if (NULL == el->draw || el->draw != draw_text_element) {
        return;
    }
    
    if (NULL == el->data.text.body_text) {
        return;
    }
    
    const char *text = el->data.text.body_text;
    
    /* Determine max width for wrapping */
    int max_width = el->width > 0 ? el->width : (int)v->width;
    int max_chars_per_line = max_width / FONT_CHAR_WIDTH;
    
    if (max_chars_per_line <= 0) {
        max_chars_per_line = 1;
    }
    
    /* Draw text with word wrapping */
    int x = el->local_x;
    int y = screen_y;
    int current_line = 0;
    int current_col = 0;
    int i = 0;
    
    while (text[i] != '\0') {
        if (is_line_break(text[i])) {
            /* Explicit line break - move to next line */
            current_line++;
            current_col = 0;
            y += FONT_CHAR_HEIGHT;
            i++;
            /* Skip \r if it follows \n */
            if (text[i] == '\r' && text[i-1] == '\n') {
                i++;
            }
            continue;
        }
        
        if (is_space(text[i])) {
            /* Space - check if we need to wrap */
            if (current_col >= max_chars_per_line) {
                current_line++;
                current_col = 0;
                y += FONT_CHAR_HEIGHT;
            } else {
                current_col++;
            }
            i++;
            continue;
        }
        
        /* Regular character */
        if (current_col >= max_chars_per_line) {
            /* Need to wrap - move to next line */
            current_line++;
            current_col = 0;
            y += FONT_CHAR_HEIGHT;
        }
        
        /* Draw the character */
        draw_char(c, v, x + current_col * FONT_CHAR_WIDTH, y, 150);
        
        current_col++;
        i++;
    }
}
