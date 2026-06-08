# Codebase Divergences from Documentation

This document tracks divergences between the current codebase and the standards defined in `docs/style.md` and the architecture proposed in `docs/plan.md`. Each item needs review to determine which approach should win.

**Update 2026-06-08:** Issues #2, #3, #4, #9 confirmed resolved and removed. Remaining issues re-indexed.

---

## 1. Type System Divergences

### 1.1 Non-Compliant Types

| Location | Current | style.md Requirement | Severity |
|----------|---------|----------------------|----------|
| `src/canvas/canvas.h:13` | `unsigned char *buf` | Should be `uint8_t *buf` | **High** |
| `src/canvas/canvas.h:14-15` | `int width, height` | Should be `int32_t` or `size_t` | **High** |
| `src/viewport/viewport.h:11-15` | `int width, height, x, y` | Should be `int32_t` | **High** |
| `src/canvas/canvas.c:10` | `unsigned char *buf` parameter | Should be `uint8_t *buf` | **High** |
| `src/canvas/canvas.c:11` | `int width, height` parameters | Should be `int32_t` | **High** |
| `src/viewport/viewport.c:6-7` | `const int width, height` parameters | Should be `int32_t` | **High** |
| `src/viewport/viewport.c:18-22` | `int width, height, x, y` parameters | Should be `int32_t` | **High** |

**Decision Needed:** Use explicit width types (`uint8_t`, `int32_t`, `size_t`) throughout as per style.md section 3.1.

---

## 2. Missing Architecture Components (plan.md)

The current implementation lacks the complete pipeline architecture described in plan.md:

### 2.1 Missing Core Components

| Component | plan.md Requirement | Current Status | Severity |
|-----------|---------------------|----------------|----------|
| **Static Data Source** | Pointers to raw, un-allocated event data strings | Not implemented | **High** |
| **UIScreen Context** | Linear structural layout and positioning pass | Not implemented | **High** |
| **Viewport Camera** | Transforms coordinates, handles native rotation | Partial (viewport.c exists but lacks rotation transform logic in draw operations) | **High** |
| **Canvas VRAM** | Flat, fixed-size physical pixel layout in RAM | Partial (canvas.c exists but needs integration) | **Medium** |
| **UIElement** | Polymorphic element with DrawFunc | Not implemented | **High** |
| **Layout Engine** | Pass 1: Structural geometry calculation | Not implemented | **High** |
| **Rendering Pipeline** | Pass 2: Visibility culling and drawing | Not implemented | **High** |
| **Scroll Controller** | `ui_screen_scroll()` with clamping | Not implemented | **Medium** |
| **Factory Functions** | `ui_factory_create_title/pill/text()` | Not implemented | **Medium** |

**Decision Needed:** Implement the full pipeline architecture or adapt plan.md to match current simpler approach.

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
| Canvas | Lifecycle only | Pixel setting, clearing, orientation, dirty flag | **High** |
| Viewport | Lifecycle, orientation | Coordinate transformation, clipping | **High** |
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
1. Type system non-compliance (use explicit width types)
2. Missing architecture components from plan.md
3. Incomplete test coverage
4. Missing compiler flags

**Medium Priority (Nice to Fix):**
1. Orientation enum naming consistency
2. Header organization (empty einkgfx.h/c files)

**Low Priority:**
- None currently

**Resolved:**
- ✅ Memory leak in canvas_destroy()
- ✅ NULL comparison style (style.md updated)
- ✅ Global data in headers
- ✅ Braces on conditionals (confirmed compliant)

---

*Last Updated: 2026-06-08*
*Review and update this document as decisions are made on each divergence.*
