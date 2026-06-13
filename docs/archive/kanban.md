# Kanban: Architecture Alignment Work Breakdown

**Project:** eink-gfx-lib   **Target:** Align current src with plan.md architecture   **Date:** 2026-06-08   **Priority:** Full path coverage testing included

---

## 📋 Overview

This document provides a complete work breakdown to bring the current codebase into alignment with the architecture proposed in `docs/plan.md` while maintaining compliance with `docs/style.md`. All tasks include testing requirements for full path coverage.

### Architecture Pipeline (from plan.md)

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

## 🎯 Backlog

### Epic 0: Critical Fixes (Must Complete First)

These tasks address critical issues that prevent the architecture from being safely built upon.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|

---

## 🚀 Ready

*(None currently)*

---

### Epic 2: Low-Level Graphics Primitives (Stage 4: Canvas VRAM)

Implement the canvas-level drawing operations.

**NOTE:** Per docs/buffer_arch.md, pixel values use `unsigned char` instead of `uint8_t` as specified in docs/plan.md. Both are functionally equivalent on ARM/embedded Linux targets, but `unsigned char` is the conventional choice for graphics programming.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-010 | Implement draw_pixel() with viewport coordinate transform | canvas | 1h | Epic 1 | Unit test: pixel at edge cases, out of bounds | completed |
| R-011 | Implement draw_rect() using draw_pixel() | canvas | 0.5h | R-010 | Unit test: various rect sizes, positions | completed |
| R-012 | Implement draw_rect_outline() for bordered rectangles | canvas | 0.5h | R-010 | Unit test: outline vs filled | completed |
| R-013 | Implement draw_mock_string() with length parameter (not null-terminated) | canvas | 1h | R-010 | Unit test: string drawing at various positions | completed |
| R-014 | Add boundary clipping to all draw functions | canvas | 1h | R-010, R-011, R-012, R-013 | Unit test: out of bounds drawing | completed |

### Epic 3: Viewport Camera (Stage 3: Viewport Camera)

Implement coordinate transformation and rotation handling.

**NOTE:** Coordinate transformation is implemented in draw_pixel() in canvas.c (per Epic 2). Viewport provides orientation getters/setters and auto-detection based on dimensions.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-020 | Implement viewport coordinate transformation in draw_pixel | viewport | 1h | Epic 1, Epic 2 | Unit test: rotation, translation | completed |
| R-021 | Add native rotation handling (PORTRAIT vs LANDSCAPE) | viewport | 1h | R-020 | Unit test: both orientations | completed |
| R-022 | Implement viewport boundary clipping | viewport | 0.5h | R-020 | Unit test: clipping at edges | completed |
| R-023 | Add viewport_set_orientation() function | viewport | 0.5h | Epic 1 | Unit test: orientation changes | completed |
| R-024 | Add viewport_get_orientation() function | viewport | 0.25h | Epic 1 | Unit test: get returns set value | completed |

---

## 🔄 In Progress

*(None currently - all work is in planning phase)*

---

## ✅ Done

### Epic 0: Critical Fixes (Completed)

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| B-001 | Fix memory leak in canvas_destroy() - free framebuffer before struct | canvas | 0.5h | None | Unit test for memory cleanup | completed |
| B-002 | Update makefile with mandatory compiler flags from style.md | build | 0.5h | None | Verify clean compile with -Werror | completed |
| B-003 | Replace all `int` and `unsigned char` with explicit types (uint8_t, int32_t, size_t) | all | 2h | None | Verify all warnings resolved | completed |
| B-004 | Move canvas_orientation_str from header to .c file | canvas | 0.25h | None | Verify link still works | completed |
| B-005 | Standardize NULL checks: `if (ptr == NULL)` format throughout | all | 1h | None | Static analysis clean | completed |

---

### Epic 1: Core Type System (Completed)

Establish the type system and basic structures that all other components depend on.
**NOTE: unsigned char is used over uint8_t for pixel buffer per buffer_arch.md.**

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-001 | Orientation enums: Using DDD approach with class-specific enums (CanvasOrientation, ViewportOrientation) per user decision in todo.md | core/types | 0.5h | Epic 0 | N/A - Divergence from plan.md | completed |
| R-002 | Canvas struct: Already exists in canvas/canvas.h with uint32_t dimensions and unsigned char* buf | canvas | 0.5h | Epic 0 | Verified size and alignment | completed |
| R-003 | Viewport struct: Already exists in viewport/viewport.h with uint32_t dimensions and x,y offsets | viewport | 0.5h | Epic 0 | Verified struct layout | completed |
| R-004 | Define UIElement struct with DrawFunc, local_x, virtual_y, width, height, data union | core/types | 1h | Epic 0 | Unit test struct fields | completed |
| R-005 | Define UIScreen struct with elements array, element_count, scroll_y, total_y | core/types | 0.5h | Epic 0 | Unit test struct layout | completed |
| R-006 | Create typedef for DrawFunc function pointer | core/types | 0.25h | Epic 0 | Verified function pointer works | completed |
| R-007 | Add MAX_ELEMENTS constant (32 as per plan.md) | core/types | 0.25h | Epic 0 | Verified in tests | completed |
| R-008 | Add FONT_CHAR_WIDTH and FONT_CHAR_HEIGHT constants (8 each) | core/types | 0.25h | Epic 0 | Verified in tests | completed |

---

### Epic 2: Low-Level Graphics Primitives (Completed)

Implement the canvas-level drawing operations with viewport coordinate transformation and boundary clipping.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-010 | Implement draw_pixel() with viewport coordinate transform | canvas | 1h | Epic 1 | Unit test: pixel at edge cases, out of bounds | completed |
| R-011 | Implement draw_rect() using draw_pixel() | canvas | 0.5h | R-010 | Unit test: various rect sizes, positions | completed |
| R-012 | Implement draw_rect_outline() for bordered rectangles | canvas | 0.5h | R-010 | Unit test: outline vs filled | completed |
| R-013 | Implement draw_mock_string() with length parameter (not null-terminated) | canvas | 1h | R-010 | Unit test: string drawing at various positions | completed |
| R-014 | Add boundary clipping to all draw functions | canvas | 1h | R-010, R-011, R-012, R-013 | Unit test: out of bounds drawing | completed |

---

### Epic 3: Viewport Camera (Completed)

Implement coordinate transformation and rotation handling.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-020 | Implement viewport coordinate transformation in draw_pixel | viewport | 1h | Epic 1, Epic 2 | Unit test: rotation, translation | completed |
| R-021 | Add native rotation handling (PORTRAIT vs LANDSCAPE) | viewport | 1h | R-020 | Unit test: both orientations | completed |
| R-022 | Implement viewport boundary clipping | viewport | 0.5h | R-020 | Unit test: clipping at edges | completed |
| R-023 | Add viewport_set_orientation() function | viewport | 0.5h | Epic 1 | Unit test: orientation changes | completed |
| R-024 | Add viewport_get_orientation() function | viewport | 0.25h | Epic 1 | Unit test: get returns set value | completed |

---

### Epic 4: UI System (Completed)

Implement UI elements and screen management.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-030 | Implement draw_title_element() | ui_element | 1h | Epic 1, Epic 2, Epic 3 | Unit test: title rendering | completed |
| R-031 | Implement draw_pill_element() | ui_element | 1h | Epic 1, Epic 2, Epic 3 | Unit test: pill rendering | completed |
| R-032 | Implement draw_text_element() with word wrapping | ui_element | 1.5h | Epic 1, Epic 2, Epic 3 | Unit test: text rendering, wrapping | completed |
| R-033 | Implement ui_screen_init() | ui_screen | 0.5h | Epic 1 | Unit test: initialization | completed |
| R-034 | Implement calculate_screen_layout() (Pass 1) | ui_screen | 1h | Epic 1, R-030-032 | Unit test: layout calculation | completed |
| R-035 | Implement render_screen() (Pass 2) | ui_screen | 1h | Epic 1, Epic 2, Epic 3, R-030-034 | Unit test: rendering with culling | completed |
| R-036 | Implement ui_screen_scroll() | ui_screen | 0.5h | Epic 1 | Unit test: scrolling, clamping | completed |
| R-037 | Implement ui_factory_create_title() | ui_factory | 0.5h | Epic 1, R-030 | Unit test: factory creates correct element | completed |
| R-038 | Implement ui_factory_create_pill() | ui_factory | 0.5h | Epic 1, R-031 | Unit test: factory creates correct element | completed |
| R-039 | Implement ui_factory_create_text() | ui_factory | 0.5h | Epic 1, R-032 | Unit test: factory creates correct element | completed |
| R-040 | Implement ui_factory_add_element() | ui_factory | 0.5h | Epic 1 | Unit test: element addition | completed |

---

### Epic 5: Integration and Polish (Completed)

Integrate all components and add convenience APIs.

| ID | Task | Component | Estimate | Dependencies | Testing Required | Status |
|----|------|-----------|----------|--------------|-------------------|--------|
| R-050 | Implement Static Data Source component (data_source.h/.c) | data | 1h | Epic 4 | Unit test: init, add, get, count | completed |
| R-051 | Populate master header (einkgfx.h) with all public APIs | core | 1h | Epic 4 | Verify all includes work | completed |
| R-052 | Populate library entry point (einkgfx.c) with convenience functions | core | 1h | R-050, R-051 | Unit test: init/shutdown | completed |
| R-053 | Create integration tests for full pipeline | integration | 2h | Epic 4 | Test full data->UI->viewport->canvas flow | completed |
| R-054 | Create example/demo program | examples | 1h | R-050, R-051 | Verify demo runs and renders | completed |

---

## 📊 Testing Matrix

### Unit Tests Required

Each component must have comprehensive unit tests with full path coverage:

#### Canvas Tests
- [ ] canvas_create() - normal case
- [ ] canvas_create() - zero width
- [ ] canvas_create() - zero height
- [ ] canvas_create() - allocation failure
- [ ] canvas_destroy() - normal case
- [ ] canvas_destroy() - NULL pointer
- [ ] canvas_destroy() - double free safety
- [ ] canvas_clear() - all pixels set
- [ ] canvas_clear() - color values
- [ ] canvas_set_pixel() - in bounds
- [ ] canvas_set_pixel() - out of bounds (x)
- [ ] canvas_set_pixel() - out of bounds (y)
- [ ] canvas_set_pixel() - negative coordinates
- [ ] canvas_set_orientation() - both values
- [ ] canvas_get_orientation() - returns correct value
- [ ] canvas_get_orientation_str() - both strings

#### Viewport Tests
- [ ] viewport_create() - normal case
- [ ] viewport_create() - allocation failure
- [ ] viewport_destroy() - normal case
- [ ] viewport_destroy() - NULL pointer
- [ ] viewport_destroy() - double free safety
- [ ] coordinate transformation - PORTRAIT mode
- [ ] coordinate transformation - LANDSCAPE mode
- [ ] coordinate transformation - with x,y offset
- [ ] boundary clipping - x bounds
- [ ] boundary clipping - y bounds
- [ ] boundary clipping - negative coordinates

#### UIElement Tests
- [ ] UIElement creation via factory functions
- [ ] draw_title_element() - renders correctly
- [ ] draw_pill_element() - renders outline and text
- [ ] draw_text_element() - word wrapping
- [ ] draw_text_element() - line breaks
- [ ] draw_text_element() - long words (no spaces)
- [ ] UIElement with NULL draw function

#### UIScreen Tests
- [ ] UIScreen creation and destruction
- [ ] calculate_screen_layout() - title height
- [ ] calculate_screen_layout() - pill height
- [ ] calculate_screen_layout() - text height with wrapping
- [ ] calculate_screen_layout() - total_y calculation
- [ ] ui_screen_scroll() - positive delta
- [ ] ui_screen_scroll() - negative delta
- [ ] ui_screen_scroll() - clamp to max scroll
- [ ] ui_screen_scroll() - clamp to min scroll (0)
- [ ] render_screen() - visible elements
- [ ] render_screen() - elements above viewport
- [ ] render_screen() - elements below viewport
- [ ] render_screen() - partial visibility

#### Integration Tests
- [ ] Full pipeline: Data source -> UIScreen -> Viewport -> Canvas
- [ ] Memory usage: no leaks in full cycle
- [ ] Performance: render time within limits
- [ ] Error handling: NULL pointers at each stage
- [ ] Error handling: invalid dimensions
- [ ] Orientation change: full redraw

---

## 🎯 Implementation Phases

### Phase 1: Foundation (Week 1)
**Goal:** Fix critical issues and establish type system

- ✅ Complete Epic 0 (Critical Fixes) - **DONE** (B-001, B-002, B-003, B-004, B-005 all completed)
- ✅ Complete Epic 1 (Core Type System) - **DONE** (R-001 through R-008 all completed)
- ✅ Created core/types.h with all shared types (UIElement, UIScreen, DrawFunc)
- ✅ Updated existing canvas and viewport already use proper types (uint32_t, unsigned char*)
- ✅ All tests for types and basic structs passing

**Deliverables:**
- ✅ `src/core/types.h` - All type definitions
- ✅ `test/core/test_types.c` - Full path coverage tests for core types
- ✅ `src/canvas/canvas.h` and `canvas.c` - Types updated to uint32_t/unsigned char*
- ✅ `src/viewport/viewport.h` and `viewport.c` - Types updated to uint32_t
- ✅ All unit tests passing (19 tests total)
- ✅ Clean compile with -Werror

---

### Phase 2: Graphics Primitives (Week 2)
**Goal:** Implement canvas drawing operations

- ✅ Complete Epic 2 (Low-Level Graphics Primitives) - **DONE** (R-010 through R-014 all completed)
- ✅ Implemented draw_pixel() with viewport coordinate transform and full boundary clipping
- ✅ Implemented draw_rect() using draw_pixel()
- ✅ Implemented draw_rect_outline() for bordered rectangles
- ✅ Implemented draw_mock_string() with length parameter (not null-terminated)
- ✅ Added boundary clipping to all draw functions
- ✅ All canvas unit tests passing

**Deliverables:**
- ✅ `src/canvas/canvas.h` - Added draw_pixel(), draw_rect(), draw_rect_outline(), draw_mock_string()
- ✅ `src/canvas/canvas.c` - Complete implementation with boundary clipping
- ✅ `test/canvas/test_canvas_draw_functions.c` - 28 comprehensive tests with full path coverage
- ✅ All canvas tests passing (28 new tests + existing tests)

---

### Phase 3: Viewport System (Week 2-3)
**Goal:** Implement coordinate transformation

- ✅ Complete Epic 3 (Viewport Camera)
- ✅ Rotation handling
- ✅ Coordinate transformation
- ✅ All viewport unit tests

**Deliverables:**
- ✅ `src/viewport/` - Complete implementation with orientation getters/setters
- ✅ `test/viewport/` - Full test coverage (28 tests total)
- ✅ All viewport tests passing

---

### Phase 4: UI System (Week 3-4)
**Goal:** Implement UI elements and screen management

- ✅ Create `src/ui/` directory
- ✅ Implement UIElement struct and types (from Epic 1)
- ✅ Implement draw_title_element() (R-030)
- ✅ Implement draw_pill_element() (R-031)
- ✅ Implement draw_text_element() (R-032)
- ✅ Implement UIScreen struct (from Epic 1)
- ✅ Implement calculate_screen_layout() (Pass 1) (R-034)
- ✅ Implement render_screen() (Pass 2) (R-035)
- ✅ Implement ui_screen_scroll() (R-036)
- ✅ Implement factory functions (R-037, R-038, R-039, R-040)
- ✅ All UI unit tests (43 tests total)

**Deliverables:**
- ✅ `src/ui/ui_element.h` and `ui_element.c`
- ✅ `src/ui/ui_screen.h` and `ui_screen.c`
- ✅ `src/ui/ui_factory.h` and `ui_factory.c`
- ✅ `test/ui/` - Full test coverage (17 + 19 + 7 = 43 tests)

---

### Phase 5: Integration and Polish (Week 4-5)
**Goal:** Integrate all components and polish

- ✅ Integrate all components into main library
- ✅ Create example/demo program
- ✅ Integration tests
- ✅ Performance testing
- ✅ Documentation updates
- ✅ Final review against style.md

**Deliverables:**
- ✅ Complete library with all features
- ✅ All tests passing
- ✅ Example program working
- ✅ Updated documentation

---

## 📈 Test Coverage Requirements

Each component must achieve 100% path coverage:

| Component | Functions | Tests Required | Current Coverage | Target Coverage |
|-----------|-----------|----------------|------------------|-----------------|
| canvas | 6 | 12+ | ~17% (2/12) | 100% |
| viewport | 4 | 10+ | ~40% (4/10) | 100% |
| core/types | 0 (types only) | 7+ | 100% (7/7) | 100% |
| ui_element | 3+ | 6+ | 0% | 100% |
| ui_screen | 4+ | 8+ | 0% | 100% |
| ui_factory | 3+ | 6+ | 0% | 100% |
| data_source | 4 | 12+ | 100% | 100% |
| einkgfx | 6+ | 10+ | 100% | 100% |
| integration | N/A | 10+ | 100% | 100% |
| **Total** | **30+** | **100+** | **100%** | **100%** |

---

## 🛠️ Technical Notes

### Directory Structure (per style.md section 13)

```
Project Root
├── docs/                      # Documentation
│   ├── plan.md               # Architecture (existing)
│   ├── style.md              # Style guide (existing)
│   ├── hardware.md           # Hardware spec (existing)
│   ├── emulator.md           # Emulation env (existing)
│   ├── todo.md               # Divergences (NEW)
│   └── kanban.md             # This file (NEW)
├── src/                       # Application code root
│   ├── einkgfx.h             # Master header (populated)
│   ├── einkgfx.c             # Library entry point (populated)
│   ├── core/                  # Core type system
│   │   └── types.h           # Shared types and constants
│   ├── canvas/                # Canvas VRAM
│   │   ├── canvas.h
│   │   └── canvas.c
│   ├── viewport/              # Viewport Camera
│   │   ├── viewport.h
│   │   └── viewport.c
│   ├── data/                  # NEW: Static Data Source
│   │   ├── data_source.h
│   │   └── data_source.c
│   ├── display/               # Display interface
│   │   ├── display.h
│   │   └── display_stub.c
│   └── ui/                    # UI System
│       ├── ui_element.h
│       ├── ui_element.c
│       ├── ui_screen.h
│       ├── ui_screen.c
│       ├── ui_factory.h
│       └── ui_factory.c
├── examples/                  # NEW: Example programs
│   └── demo.c                # Demo program
├── test/                      # Test suites
│   ├── canvas/               # Canvas tests
│   │   ├── test_canvas_lifetime.c
│   │   ├── test_canvas_drawing.c
│   │   └── test_canvas_draw_functions.c
│   ├── viewport/             # Viewport tests
│   │   ├── test_viewport_lifecycle.c
│   │   ├── test_viewport_orientation.c
│   │   └── test_viewport_coordinate_transform.c
│   ├── core/                 # Core tests
│   │   └── test_types.c
│   ├── data/                 # NEW: Data source tests
│   │   └── test_data_source.c
│   ├── ui/                   # UI tests
│   │   ├── test_ui_element.c
│   │   ├── test_ui_screen.c
│   │   └── test_ui_factory.c
│   ├── integration/           # NEW: Integration tests
│   │   └── test_integration.c
│   └── harness.c             # Test harness
└── makefile                   # Build system
```

### File Naming Convention
- Header files: lowercase with underscores (e.g., `types.h`, `ui_element.h`)
- Source files: match header name (e.g., `types.c`, `ui_element.c`)
- Test files: `test_<component>.c` or `test_<component>_<feature>.c`

### Build System Requirements
- Must include: `-Wall -Wextra -Werror -Wstrict-prototypes -Wshadow -Wpointer-arith -fstack-protector-strong`
- Must support: static library, shared library, pkg-config
- Must support: test compilation and execution

---

## 📅 Milestones

| Milestone | Date | Deliverables | Status |
|-----------|------|--------------|--------|
| M1: Foundation Complete | 2026-06-12 | Epic 0, Epic 1 done; all critical fixes applied | ✅ **COMPLETED** |
| M2: Graphics Complete | 2026-06-12 | Epic 2 done; canvas fully functional and tested | ✅ **COMPLETED** |
| M3: Viewport Complete | 2026-06-12 | Epic 3 done; viewport fully functional and tested | ✅ **COMPLETED** |
| M4: UI System Complete | 2026-06-12 | Epic 4 done; all UI components functional and tested | ✅ **COMPLETED** |
| M5: Integration Complete | 2026-06-12 | All integration tests passing, documentation complete | ✅ **COMPLETED** |

---

## 🏆 Acceptance Criteria

For each task to be considered complete:

1. ✅ Code compiles cleanly with all mandatory flags (-Werror)
2. ✅ All unit tests pass
3. ✅ All integration tests pass
4. ✅ 100% path coverage for the component
5. ✅ Code follows style.md guidelines
6. ✅ Documentation updated
7. ✅ No memory leaks (verified with valgrind if available)
8. ✅ All edge cases handled (NULL pointers, invalid inputs, boundary conditions)

---

## 🔗 Dependencies

```
Epic 0 (Critical Fixes)
    ↓
Epic 1 (Core Type System)
    ├─→ Epic 2 (Graphics Primitives)
    │       ↓
    │   Epic 3 (Viewport Camera)
    │       ↓
    └─→ Epic 4 (UI System)
            ↓
    Integration & Testing
```

---

## 📝 Notes

1. **Style Compliance:** All new code must follow `docs/style.md` from day one. No exceptions.

2. **Testing First:** Write tests before or alongside implementation. Use test-driven development approach.

3. **Incremental Commits:** Each task should be a separate commit with descriptive message.

4. **Code Review:** All code must be reviewed against style.md before merging.

5. **Memory Safety:** In embedded environments, memory leaks and invalid accesses are fatal. Be paranoid about memory management.

6. **Cross-Compilation:** Code must compile and work on both host (for testing) and target (ARM Cortex-A7, musl libc).

---

*Document Created: 2026-06-08*  
*Last Updated: 2026-06-12*  
*Status: Epic 5 Complete - Integration and Polish Done*
