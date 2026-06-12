# E-Ink GFX Library - Error Handling Standards

> **Version:** 1.0  
> **Date:** 2026-06-12  
> **Status:** Draft  
> **Author:** SolnArch (Solution Architect) with input from UC-SME (Embedded C SME)

---

## Overview

This document defines the error handling standards for the E-Ink GFX Library. The goal is to provide consistent, predictable, and safe error handling across all library modules.

---

## Error Handling Principles

### 1. Consistent Return Types

All public API functions must follow these return type conventions:

| Situation | Return Type | Rationale |
|-----------|-------------|-----------|
| Operation can fail, caller needs to know | `bool` | Simple success/failure |
| Operation can fail with multiple error types | `EinkGfxError` enum | Rich error information |
| Operation cannot fail | `void` | No error possible |
| Returning data that might not exist | Pointer (NULL on error) | Common C pattern |

### 2. Error Code Enum

All modules should use the standard error code enum where appropriate:

```c
/**
 * Standard error codes for the E-Ink GFX Library
 */
typedef enum {
    EINKGFX_OK = 0,              /**< Operation succeeded */
    EINKGFX_ERR_INVALID_PARAM,   /**< Invalid parameter (NULL, out of range) */
    EINKGFX_ERR_NO_MEMORY,       /**< Memory allocation failed */
    EINKGFX_ERR_NOT_INITIALIZED, /**< Component not initialized */
    EINKGFX_ERR_ALREADY_INITIALIZED, /**< Component already initialized */
    EINKGFX_ERR_NOT_IMPLEMENTED, /**< Feature not implemented */
    EINKGFX_ERR_INTERNAL,        /**< Internal error (bug) */
    EINKGFX_ERR_OVERFLOW,        /**< Buffer or container overflow */
    EINKGFX_ERR_OUT_OF_BOUNDS,   /**< Coordinates out of bounds */
} EinkGfxError;
```

**Note:** Existing modules with their own error enums (like `DisplayError` in display.h) may continue to use them for backward compatibility.

### 3. NULL Handling Pattern

#### For Functions That Accept Pointers

```c
// Pattern 1: Silent return (for void functions where NULL is acceptable)
void my_function(MyType* obj) {
    if (NULL == obj) {
        return;  // Silent return - no error possible
    }
    // ... function body
}

// Pattern 2: Return error code
EinkGfxError my_function(MyType* obj) {
    if (NULL == obj) {
        return EINKGFX_ERR_INVALID_PARAM;
    }
    // ... function body
    return EINKGFX_OK;
}

// Pattern 3: Return boolean
bool my_function(MyType* obj) {
    if (NULL == obj) {
        return false;
    }
    // ... function body
    return true;
}
```

#### For Functions That Return Pointers

```c
// Pattern 1: Return NULL on error (caller must check)
MyType* my_function_create(params) {
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return NULL;  // Caller must check for NULL
    }
    // ... initialization
    return obj;
}

// Pattern 2: Output parameter with boolean return
bool my_function_init(MyType** obj_out) {
    if (NULL == obj_out) {
        return false;
    }
    
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return false;
    }
    
    // ... initialization
    *obj_out = obj;
    return true;
}
```

### 4. Memory Allocation

#### malloc/free Pattern

All memory allocations must validate the return value:

```c
// Pattern 1: Simple allocation
MyType* my_type_create() {
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return NULL;
    }
    // Initialize all fields
    obj->field1 = value1;
    obj->field2 = value2;
    return obj;
}

// Pattern 2: Allocation with dependent resources
MyType* my_type_create_with_resources() {
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return NULL;
    }
    
    obj->buffer = malloc(BUFFER_SIZE);
    if (NULL == obj->buffer) {
        free(obj);  // Clean up already allocated memory
        return NULL;
    }
    
    // Initialize
    return obj;
}

// Pattern 3: Destruction with NULL checks
def my_type_destroy(MyType** obj) {
    if (NULL != obj && NULL != *obj) {
        if (NULL != (*obj)->buffer) {
            free((*obj)->buffer);
        }
        free(*obj);
        *obj = NULL;  // Prevent dangling pointer
    }
}
```

### 5. Assertions

Use assertions for internal consistency checks that should never fail in production:

```c
#include <assert.h>

void internal_function(...) {
    assert(obj != NULL && "obj must not be NULL");
    assert(obj->state == STATE_INITIALIZED && "obj must be initialized");
    // ...
}
```

For embedded systems where abort() is not desirable, use a custom assertion:

```c
// In einkgfx_internal.h or similar
typedef enum {
    EINKGFX_ASSERTION_OK,
    EINKGFX_ASSERTION_FAILED
} EinkGfxAssertionResult;

#define EINKGFX_ASSERT(cond) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "Assertion failed: %s:%d: %s\n", \
                    __FILE__, __LINE__, #cond); \
            return false; \
        } \
    } while(0)
```

### 6. Bounds Checking

All array accesses and coordinate operations must include bounds checking:

```c
// Pattern 1: Array bounds checking
void set_pixel(Canvas* c, int x, int y, uint8_t value) {
    if (NULL == c || NULL == c->buf) {
        return;
    }
    
    // Check bounds
    if (x < 0 || x >= (int)c->width || y < 0 || y >= (int)c->height) {
        return;  // Or: assert and return
    }
    
    c->buf[y * c->width + x] = value;
}

// Pattern 2: Rectangle bounds checking with clamping
def draw_rect(Canvas* c, int x, int y, int w, int h, uint8_t value) {
    // Clamp rectangle to canvas bounds
    int x2 = x + w;
    int y2 = y + h;
    
    if (x >= (int)c->width || y >= (int)c->height || 
        x2 <= 0 || y2 <= 0) {
        return;  // Completely outside
    }
    
    // Clamp
    x = max(x, 0);
    y = max(y, 0);
    x2 = min(x2, (int)c->width);
    y2 = min(y2, (int)c->height);
    w = x2 - x;
    h = y2 - y;
    
    // Now draw with guaranteed bounds
    // ...
}
```

---

## Current State Audit

### Module-by-Module Analysis

#### ✅ display_stub.c - GOOD
- **Pattern:** Returns `DisplayError` enum consistently
- **NULL Checks:** Yes, in display_update()
- **Bounds Checks:** Yes, validates w, h > 0
- **Memory Safety:** No malloc/free (stub implementation)
- **Recommendation:** None - already follows good patterns

#### ⚠️ einkgfx.c - NEEDS IMPROVEMENT
- **Pattern:** Inconsistent (mix of bool, void)
- **Issues:**
  - `einkgfx_init()` returns `bool` - OK
  - `einkgfx_shutdown()` returns `void` - OK (can't fail)
  - `einkgfx_pipeline_create()` returns `bool` - OK
  - `einkgfx_pipeline_destroy()` returns `void` - OK
  - `einkgfx_render_data_source()` returns `void` - OK (caller can check canvas->dirty)
- **NULL Checks:** Yes, all functions have NULL checks
- **Recommendation:** Current state is acceptable. Consider adding return value to render_data_source to indicate success/failure.

#### ⚠️ canvas.c - NEEDS IMPROVEMENT
- **Pattern:** Mostly `void` with silent returns
- **NULL Checks:** Yes, all functions check for NULL
- **Bounds Checks:** Yes, in draw_pixel (line 123)
- **Memory Safety:** 
  - `canvas_create()` checks malloc and frees on error - GOOD
  - `framebuf_create()` checks malloc - GOOD
  - `canvas_destroy()` uses double-pointer pattern - GOOD
- **Issues:**
  - `canvas_get_orientation_str()` (line 88) does NOT check for NULL - **BUG**
  - `canvas_set_pixel()` (line 185) does NOT check c->buf - **BUG**
- **Recommendation:** Add NULL checks to canvas_get_orientation_str and canvas_set_pixel

#### ⚠️ viewport.c - NEEDS IMPROVEMENT
- **Pattern:** Mostly `void` with silent returns
- **NULL Checks:** 
  - `viewport_create()` - GOOD
  - `viewport_destroy()` - GOOD (double-pointer pattern)
  - `viewport_get_orientation()` - GOOD
  - `viewport_set_orientation()` - GOOD
  - `viewport_orientation_to_str()` (line 43) does NOT check for valid enum - **POTENTIAL BUG**
- **Bounds Checks:** No bounds checking needed (uses uint32_t)
- **Recommendation:** Add bounds check to viewport_orientation_to_str to prevent array overflow

#### ✅ data_source.c - GOOD
- **Pattern:** Mix of `bool` and returns with NULL
- **NULL Checks:** Yes, all functions have NULL checks
- **Bounds Checks:** Yes, in static_data_source_get_entry (line 54)
- **Memory Safety:** No malloc/free (uses stack-allocated structs)
- **Recommendation:** None - follows good patterns

#### ⚠️ ui_element.c - NEEDS IMPROVEMENT
- **Pattern:** `void` functions with silent returns
- **NULL Checks:** Yes, all functions check for NULL c, c->buf, v, el
- **Bounds Checks:** No explicit bounds checking in draw functions
- **Issues:**
  - `canvas_get_orientation_str()` called without NULL check (line 88) - **CALLS BUGGY FUNCTION**
  - No bounds checking on string lengths in text drawing
- **Recommendation:** Add bounds checking to text drawing functions

#### ✅ ui_factory.c - GOOD
- **Pattern:** `bool` for operations that can fail, struct return for creators
- **NULL Checks:** Yes, all functions have NULL checks
- **Memory Safety:** No malloc/free (returns stack-allocated structs)
- **Recommendation:** None - follows good patterns

#### ⚠️ ui_screen.c - NEEDS IMPROVEMENT
- **Pattern:** `void` functions with silent returns
- **NULL Checks:** Yes, most functions check for NULL
- **Issues:**
  - `get_element_height()` (line 40) returns 0 for NULL el - OK
  - `is_element_visible()` (line 115) returns false for NULL el - OK
  - `render_screen()` calls canvas_clear which may have issues - **DEPENDS ON CANVAS FIX**
- **Recommendation:** Add NULL check for el->draw in render_screen

---

## Action Items

### P0 (Critical - Must Fix)
1. **canvas.c:88** - Fix `canvas_get_orientation_str()` to check for NULL parameter
2. **canvas.c:185** - Fix `canvas_set_pixel()` to check c->buf
3. **viewport.c:43** - Fix `viewport_orientation_to_str()` to validate enum range

### P1 (Should Fix)
4. Add bounds checking to text drawing functions in ui_element.c
5. Consider adding return value to einkgfx_render_data_source()
6. Add NULL check for el->draw in render_screen()

### P2 (Nice to Have)
7. Standardize error codes across modules (use EinkGfxError enum)
8. Add error code return to all creation functions
9. Add more detailed error messages

---

## Testing Requirements

All error handling must be tested with:

1. **NULL Input Tests:** Test all parameters with NULL values
2. **Invalid Parameter Tests:** Test with out-of-range values
3. **Memory Failure Tests:** Test malloc failure scenarios (using mock allocators)
4. **Bounds Tests:** Test with out-of-bounds coordinates
5. **Edge Case Tests:** Test with zero, maximum, and boundary values

---

## Approval

| Role | Name | Date | Approved |
|------|------|------|----------|
| Solution Architect | SolnArch | 2026-06-12 | ✅ |
| Embedded C SME | UC-SME | TBD | ⬜ |
| Product Owner | ProDO | TBD | ⬜ |
