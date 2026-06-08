# Buffer Architecture: Pixel Data Representation

## Overview

This document describes the rationale for using `unsigned char` as the type for pixel buffer data in the e-ink graphics library.

## Decision: `unsigned char` for Pixel Buffers

The canvas pixel buffer (`Canvas.buf`) and all related pixel values are represented using `unsigned char` rather than `uint8_t`.

> **Note on style.md Section 3.1**: The project style guide previously recommended `uint8_t` over `unsigned char` for all 8-bit unsigned use cases. However, for embedded Linux on ARM targets (the primary platform for this library), **both types are functionally identical** — `uint8_t` is typically defined as `unsigned char` in `<stdint.h>`. The style guide's recommendation was an overgeneralization of the correct principle that explicit-width types (`int32_t`, etc.) should replace `int`/`long`. `unsigned char` does not suffer from the portability issues that affect `int`/`long`; it is consistently 8 bits on all ARM/embedded Linux platforms.

### Rationale

| Aspect | `unsigned char` | `uint8_t` | Decision |
|--------|-----------------|-----------|----------|
| **Semantics** | "byte buffer / raw memory" | "8-bit unsigned integer" | `unsigned char` better expresses intent for pixel data |
| **Graphics Convention** | Industry standard for pixel buffers | Less common for graphics | `unsigned char` aligns with graphics programming norms |
| **Standard Library** | Native `memcpy`/`memset` compatibility | May require casting | `unsigned char` works directly with standard functions |
| **Aliasing Rules** | Can legally alias any object type (C/C++ standard) | Implementation-defined | `unsigned char*` is the only type guaranteed to alias any pointer |
| **Portability** | Always available, at least 8 bits | Optional (C99/C++11), exactly 8 bits | `unsigned char` is universally supported; 8-bit assumption holds on all target platforms |
| **Interface Consistency** | Matches `display_update(unsigned char *buf, ...)` | Would require type changes throughout | Maintains consistency with display subsystem |

### Why Not `uint8_t`?

While `uint8_t` provides an explicit guarantee of exactly 8 bits, it offers no practical advantage for this use case:

1. **No size difference**: `sizeof(unsigned char)` is 1 byte on all real-world platforms
2. **No performance difference**: Both types compile to identical machine code
3. **Added complexity**: Would require changing function signatures throughout the codebase
4. **Portability concern**: `uint8_t` is technically optional in the C standard (though widely available)
5. **Semantic mismatch**: `uint8_t` suggests "numeric value" while the buffer is conceptually "raw pixels"

### Current Usage

```c
// Canvas structure
typedef struct {
    unsigned char *buf;  // Pixel buffer: 1 byte per pixel (grayscale/e-ink)
    int width;
    int height;
    CanvasOrientation orientation;
    bool dirty;
} Canvas;

// Pixel manipulation
void canvas_clear(Canvas *c, unsigned char color);
void canvas_set_pixel(Canvas *c, Viewport *v, int x, int y, unsigned char color);

// Display interface
DisplayError display_update(unsigned char *buf, int w, int h);
```

### ARM/Embedded Linux Clarification

On embedded Linux targets running on ARM (both 32-bit and 64-bit):
- `uint8_t` is **defined as** `unsigned char` in `<stdint.h>`
- Both types produce **identical machine code**
- Both occupy **exactly 1 byte**
- There is **zero performance difference**

The choice between them is therefore **stylistic, not technical**. Use `unsigned char` when:
- Working with raw memory buffers
- Needing strict aliasing compliance (C standard guarantees `unsigned char*` can alias any type)
- Interfacing with standard library functions (`memcpy`, `memset`)

Use `uint8_t` when:
- You prefer explicit "8-bit integer" semantics for readability
- Consistency with other fixed-width types in the same context

For pixel buffers specifically, `unsigned char` is the conventional choice in graphics programming.

### When to Use `uint8_t`

Consider `uint8_t` for:
- Explicit 8-bit numeric calculations where the integer semantics matter
- Code that must be portable to platforms where `char` might not be 8 bits
- Interfaces with hardware registers that require exact 8-bit types

Use `unsigned char` for:
- Raw memory buffers
- Pixel data
- Serialization/deserialization
- Any use case involving `memcpy`/`memset` or pointer aliasing

## References

- C11 Standard, Section 6.2.5 (Type compatibility and aliasing)
- C++ Standard, [basic.lval] (Strict aliasing rules, with `char*` exception)
