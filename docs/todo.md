# Codebase Divergences from Documentation

This document tracks divergences between the current codebase and the standards defined in `docs/style.md` and the architecture proposed in `docs/plan.md`. Each item needs review to determine which approach should win.

**Update 2026-06-08:** Issues #2, #3, #4, #9 confirmed resolved and removed. Remaining issues re-indexed.
**Update 2026-06-08:** Type system issues (Section 1.1) resolved - user updated all types to use explicit width types (`uint8_t`, `uint32_t`) as per style.md.

---

## 1. Type System Divergences

### 1.1 Non-Compliant Types

| Location | Current | style.md Requirement | Severity |
|----------|---------|----------------------|----------|

**Status:** ✅ RESOLVED  **Date:** 2026-06-08  **Action:** User updated all type definitions

All type divergenes have been resolved:
- `unsigned char *buf` → `uint8_t *buf` in canvas.h and canvas.c
- `int width, height` → `uint32_t width, height` in canvas.h and canvas.c  
- `int width, height, x, y` → `uint32_t` in viewport.h and viewport.c
- All function parameters updated to match

**Note:** Per buffer_arch.md, `unsigned char` is functionally equivalent to `uint8_t` on ARM/embedded Linux, but unsigned char is idiomatic for this use and can and is indeed used.

---

## 2. Missing Architecture Components (plan.md)

The current implementation has partial pipeline architecture from plan.md:

### 2.1 Core Components Status

| Component | plan.md Requirement | Current Status | Severity |
|-----------|---------------------|----------------|----------|
| **Static Data Source** | Pointers to raw, un-allocated event data strings | **Implemented in src/data/data_source.h/c** - StaticDataSource, StaticDataEntry structs with init/add/get functions | **Low** |
| **UIScreen Context** | Linear structural layout and positioning pass | **Fully implemented in src/ui/** - UIElement, UIScreen structs, calculate_screen_layout(), render_screen() | **Low** |
| **Viewport Camera** | Transforms coordinates, handles native rotation | **Implemented** with orientation getters/setters, coordinate transformation in draw_pixel() | **Low** |
| **Canvas VRAM** | Flat, fixed-size physical pixel layout in RAM | **Implemented in canvas.c** with unsigned char* buffer, draw_pixel(), draw_rect(), draw_rect_outline(), draw_mock_string() | **Low** |
| **UIElement** | Polymorphic element with DrawFunc | **Fully implemented in src/ui/** - draw_title_element(), draw_pill_element(), draw_text_element() | **Low** |
| **Layout Engine** | Pass 1: Structural geometry calculation | **Implemented in src/ui/ui_screen.c** - calculate_screen_layout() | **Low** |
| **Rendering Pipeline** | Pass 2: Visibility culling and drawing | **Implemented in src/ui/ui_screen.c** - render_screen() with visibility culling | **Low** |
| **Scroll Controller** | `ui_screen_scroll()` with clamping | **Implemented in src/ui/ui_screen.c** with clamping to [0, total_y] | **Low** |
| **Factory Functions** | `ui_factory_create_title/pill/text()` | **Implemented in src/ui/ui_factory.c** - all three factory functions plus ui_factory_add_element() | **Low** |

**Status:** Epic 1 (Core Type System), Epic 2 (Low-Level Graphics Primitives), Epic 3 (Viewport Camera), and Epic 4 (UI System) are all complete.

---

## 3. Header Organization Issues

### 3.1 Empty/Missing Files

| Location | Issue | Severity |
|----------|-------|----------|
| `src/einkgfx.h` | Empty file, no guards | **Low** |
| `src/einkgfx.c` | Empty file | **Low** |

**Decision Needed:** Either populate these files with the main library interface or remove them.

---

## 4. Testing Coverage Gaps

### 4.1 Missing Tests

| Component | Current Tests | Missing Tests | Severity |
|-----------|---------------|---------------|----------|
| Canvas | Lifecycle + draw functions | None | **Low** |
| Viewport | Lifecycle, orientation, coordinate transform, clipping | None | **Low** |
| UIElement | None | All UIElement tests | **High** |
| UIScreen | None | Layout, scrolling, rendering | **High** |
| Integration | None | Full pipeline integration tests | **High** |

**Decision Needed:** Add comprehensive path coverage tests for all components.

---

## 5. Build System Issues

### 5.1 Compiler Flags

| Issue | style.md Requirement | Severity |
|-------|----------------------|----------|
| makefile:11 | `-Wall -Wextra -O2` | Missing `-Werror -Wstrict-prototypes -Wshadow -Wpointer-arith -fstack-protector-strong` | **High** |

**Decision Needed:** Update makefile to include all mandatory compiler flags from style.md section 1.1.

DONE!

---

## 6. Naming Convention Issues

### 6.1 Orientation Enum Naming

| Location | Current | Issue | Severity |
|----------|---------|-------|----------|
| `src/canvas/canvas.h:7-10` | `CANVAS_LANDSCAPE`, `CANVAS_PORTRAIT` | Should match plan.md: `ORIENTATION_PORTRAIT`, `ORIENTATION_LANDSCAPE` | **Medium** |
| `src/viewport/viewport.h:6-9` | `VIEWPORT_LANDSCAPE`, `VIEWPORT_PORTRAIT` | Should match plan.md | **Medium** |

**Decision Needed:** Standardize orientation enum naming across all components.

DECISION: I want to override plan.md here. I like DDD and like the compile time safety of having an enum per class. 

---

## ✅ Resolved Issues

### Resolved: NULL Comparison Style
**Status:** ✅ RESOLVED   **Date:** 2026-06-08   **Action:** User updated style.md   

Previous: style.md required `if (ptr == NULL)` format   
Current: style.md updated to accept both `if (ptr == NULL)` and `if (NULL == ptr)` (yoda-style to avoid accidental assignment)   
Code remains unchanged - now compliant with updated style guide.

---

### Resolved: Global Data in Headers
**Status:** ✅ RESOLVED   **Date:** 2026-06-08   **Action:** User moved data to .c file   

**Change:** `canvas_orientation_str` moved from `src/canvas/canvas.h:7-10` to `src/canvas/canvas.c:5-8` as `static const char*`   
**Result:** Global data now properly located in implementation file, not header. Compliant with style.md best practices.

---

### Resolved: Memory Allocation Issues
**Status:** ✅ RESOLVED   **Date:** 2026-06-08   **Action:** User fixed canvas_destroy()   

**Previous Code:**
```c
void canvas_destroy(Canvas** c) {
    if (NULL != c && NULL != *c) {
        free(*c);  // BUG: Missing free((*c)->buf)
        *c = NULL;
    }
}
```

**Current Code:**
```c
void canvas_destroy(Canvas** c) {
    if (NULL != c && NULL != *c) {
        if (NULL != c->buf) {    // FIXED: Free framebuffer first
            free(c->buf);
        }
        free(*c);
        *c = NULL;
    }
}
```

**Result:** Memory leak eliminated. Framebuffer is now properly freed before Canvas struct.

---

### Resolved: Braces on Single-Line Conditionals
**Status:** ✅ RESOLVED   **Date:** 2026-06-08   **Action:** Confirmed compliant   

**Verification:** All control flow statements in current codebase have mandatory braces as per style.md section 2.1.   
**Locations checked:**
- `src/canvas/canvas.c:10-13` - has braces ✓   
- `src/canvas/canvas.c:28-31` - has braces ✓   
- `src/canvas/canvas.c:36-38` - has braces ✓   
- `src/canvas/canvas.c:47-54` - has braces ✓   
- `src/viewport/viewport.c:10-12` - has braces ✓   
- `src/viewport/viewport.c:28-30` - has braces ✓   
- `src/viewport/viewport.c:53-56` - has braces ✓   

No issues found. Code is compliant with style.md requirement for mandatory braces on all control flow statements.

---

## Summary

**Critical Issues (Must Fix):**
- None currently

**High Priority (Should Fix):**
- None currently

**Medium Priority (Nice to Fix):**
1. Orientation enum naming consistency (DIVERGENCE: Keeping class-specific enums per user decision)
2. Header organization (einkgfx.h/c files now populated)

**Low Priority:**
- None currently

**Resolved:**
- ✅ Memory leak in canvas_destroy()
- ✅ NULL comparison style (style.md updated)
- ✅ Global data in headers
- ✅ Braces on conditionals (confirmed compliant)
- ✅ Type system non-compliance (explicit width types applied)
- ✅ Epic 1: Core Type System (UIElement, UIScreen, DrawFunc, constants)
- ✅ Epic 2: Low-Level Graphics Primitives (draw_pixel, draw_rect, draw_rect_outline, draw_mock_string, boundary clipping)
- ✅ Epic 3: Viewport Camera (coordinate transformation, rotation handling, boundary clipping, orientation getters/setters)
- ✅ Epic 4: UI System (draw_title_element, draw_pill_element, draw_text_element, calculate_screen_layout, render_screen, ui_screen_scroll, factory functions)
- ✅ Epic 5: Integration and Polish (Static Data Source, integration tests, demo program, master header)

---

*Last Updated: 2026-06-12*
*Review and update this document as decisions are made on each divergence.*

*Epic 1 (Core Type System) completed on 2026-06-12 - see kanban.md for details*
*Epic 2 (Low-Level Graphics Primitives) completed on 2026-06-12 - see kanban.md for details*
*Epic 3 (Viewport Camera) completed on 2026-06-12 - see kanban.md for details*
*Epic 4 (UI System) completed on 2026-06-12 - see kanban.md for details*
*Epic 5 (Integration and Polish) completed on 2026-06-12 - see kanban.md for details
