# E-Ink GFX Library - Codebase Improvement Plan

> **Version:** 1.0  
> **Date:** 2026-06-12  
> **Status:** Draft  
> **Author:** ProDO (Product Owner) with input from SolnArch (Solution Architect) and UC-SME (Embedded C SME)

---

## Executive Summary

This document outlines a comprehensive plan to improve the E-Ink GFX Library codebase quality, maintainability, and test coverage. The plan is structured using the **Product Owner** mindset for prioritization, **Solution Architect** principles for design, and **Embedded C SME** expertise for implementation.

### Current State Assessment

| Metric | Current | Target | Gap |
|--------|---------|--------|-----|
| **Test Coverage** | ~70% (estimated) | ≥90% | 20% |
| **Code Quality** | Good | Excellent | Medium |
| **Documentation** | Partial | Complete | High |
| **Build System** | Basic Makefile | Modern CMake + Make | Medium |
| **Continuous Integration** | None | GitHub Actions | High |
| **Memory Safety** | Basic | Robust | Medium |
| **Error Handling** | Inconsistent | Consistent | Medium |

**Strengths:**
- ✅ Clean architecture (Canvas → Viewport → UI Screen → Data Source)
- ✅ Good separation of concerns
- ✅ Existing test infrastructure (harness, integration tests)
- ✅ Well-structured project layout
- ✅ Comprehensive type system (types.h)

**Weaknesses:**
- ⚠️ No unit tests for `display_stub.c`
- ⚠️ No dedicated unit tests for `einkgfx.c`
- ⚠️ Inconsistent error handling patterns
- ⚠️ Limited memory safety guarantees
- ⚠️ No CI/CD pipeline
- ⚠️ Documentation gaps (API reference)

---

## Guiding Principles

### From ProDO (Product Owner)
1. **Outcome > Output**: Focus on measurable improvements in quality and maintainability
2. **Prioritize Ruthlessly**: Not all improvements are equal; focus on highest impact
3. **Iterative Delivery**: Deliver improvements in small, testable increments
4. **Stakeholder Value**: Every change must deliver value to users or developers

### From SolnArch (Solution Architect)
1. **SOLID Principles**: Maintain and improve code structure
2. **Design for Testability**: Make code easier to test
3. **Separation of Concerns**: Keep modules independent and focused
4. **Technical Debt Management**: Address debt strategically, not all at once

### From UC-SME (Embedded C SME)
1. **Resource Awareness**: Every byte and cycle matters
2. **Determinism**: Avoid non-deterministic behavior
3. **Safety First**: No crashes, no memory corruption
4. **Embedded Best Practices**: Follow MISRA-C where appropriate

---

## Improvement Areas & Prioritization

### Priority 1: Critical Gaps (Must Have - P0)

These items address critical gaps that could cause bugs or maintainability issues.

#### 1.1 Unit Tests for Untested Modules

**Rationale (ProDO):** 
- Display module has 0% test coverage
- einkgfx.c has only integration tests, no unit tests
- These are core components that could have hidden bugs

**Design (SolnArch):**
- Create mockable interfaces for hardware dependencies
- Use dependency injection for testability
- Follow existing test patterns from harness.c

**Implementation (UC-SME):**
- Test display_stub.c error handling
- Test einkgfx.c pipeline functions in isolation
- Verify memory management

**Tasks:**
- [ ] Create `test/display/test_display_stub.c`
- [ ] Create `test/core/test_einkgfx.c`
- [ ] Add display stub tests to makefile

**Estimate:** 2-3 days
**Impact:** High (prevents regressions in core functionality)
**Risk:** Low

#### 1.2 Error Handling Consistency

**Rationale (ProDO):**
- Inconsistent error handling makes API unpredictable
- Some functions return bool, others void, some have no error checking

**Design (SolnArch):**
- Define consistent error handling pattern
- Use return codes for recoverable errors
- Use assertions for programming errors
- Document error conditions

**Implementation (UC-SME):**
- Audit all public functions for error handling
- Standardize on return types
- Add NULL checks consistently

**Tasks:**
- [ ] Audit all public API functions
- [ ] Define error handling standards
- [ ] Update functions to follow standards
- [ ] Add error handling tests

**Estimate:** 3-4 days
**Impact:** High (improves reliability)
**Risk:** Medium (API changes)

#### 1.3 Memory Safety Improvements

**Rationale (ProDO):**
- Current code uses malloc/free which can fail
- No bounds checking on array access
- Potential for memory leaks

**Design (SolnArch):**
- Add static analysis to build pipeline
- Implement defensive programming patterns
- Add memory safety checks

**Implementation (UC-SME):**
- Add bounds checking to all array accesses
- Use static allocation where possible (embedded best practice)
- Add memory leak detection in tests
- Validate all malloc returns

**Tasks:**
- [ ] Add bounds checking to canvas and viewport operations
- [ ] Validate all malloc/free calls
- [ ] Add memory leak detection to test harness
- [ ] Add static analysis (Cppcheck) to CI

**Estimate:** 4-5 days
**Impact:** High (prevents crashes and security issues)
**Risk:** Low

### Priority 2: Quality Improvements (Should Have - P1)

These items improve code quality and developer experience.

#### 2.1 Complete Test Coverage

**Rationale (ProDO):**
- Current coverage is ~70%
- Need ≥90% for production readiness

**Design (SolnArch):**
- Identify coverage gaps
- Add missing edge case tests
- Improve test quality (not just quantity)

**Implementation (UC-SME):**
- Run coverage analysis (gcov/lcov)
- Add tests for edge cases
- Add negative tests (invalid inputs)

**Tasks:**
- [ ] Set up gcov/lcov for coverage measurement
- [ ] Run initial coverage analysis
- [ ] Add tests for uncovered code paths
- [ ] Add negative tests for all public functions

**Estimate:** 5-7 days
**Impact:** High (improves reliability)
**Risk:** Low

#### 2.2 API Documentation

**Rationale (ProDO):**
- Missing comprehensive API documentation
- Makes library harder to use

**Design (SolnArch):**
- Use Doxygen-style comments
- Document all public functions
- Include examples where appropriate

**Implementation (UC-SME):**
- Add detailed function documentation
- Document parameters, return values, side effects
- Create usage examples

**Tasks:**
- [ ] Document all public API functions in headers
- [ ] Add module-level documentation
- [ ] Create API usage examples
- [ ] Set up Doxygen for documentation generation

**Estimate:** 3-4 days
**Impact:** Medium (improves developer experience)
**Risk:** Low

#### 2.3 Build System Modernization

**Rationale (ProDO):**
- Current makefile is basic
- No dependency management
- Hard to extend

**Design (SolnArch):**
- Support both Make and CMake
- Add cross-compilation support
- Improve build configuration

**Implementation (UC-SME):**
- Enhance existing makefile
- Add CMakeLists.txt for modern builds
- Add build flags for warnings-as-errors
- Support embedded toolchains

**Tasks:**
- [ ] Enhance makefile with better dependency tracking
- [ ] Create CMakeLists.txt for modern builds
- [ ] Add -Werror and other strict flags
- [ ] Add toolchain configuration files

**Estimate:** 2-3 days
**Impact:** Medium (improves build reliability)
**Risk:** Low

### Priority 3: Infrastructure Improvements (Could Have - P2)

These items improve long-term maintainability.

#### 3.1 Continuous Integration Pipeline

**Rationale (ProDO):**
- No automated testing
- Manual builds are error-prone

**Design (SolnArch):**
- GitHub Actions workflows
- Multi-platform testing
- Automated quality checks

**Implementation (UC-SME):**
- Create GitHub Actions workflows
- Add build, test, and static analysis steps
- Configure for Linux, macOS, Windows

**Tasks:**
- [ ] Create GitHub Actions workflow file
- [ ] Configure build matrix (platforms, compilers)
- [ ] Add test execution step
- [ ] Add static analysis step
- [ ] Add coverage reporting

**Estimate:** 2-3 days
**Impact:** Medium (improves reliability)
**Risk:** Low

#### 3.2 Code Style Consistency

**Rationale (ProDO):**
- Inconsistent code style
- Makes code reviews harder

**Design (SolnArch):**
- Adopt existing style guide (docs/style.md)
- Automate style checking

**Implementation (UC-SME):**
- Add clang-format configuration
- Add style checking to CI
- Format existing code

**Tasks:**
- [ ] Create .clang-format configuration
- [ ] Add clang-format pre-commit hook
- [ ] Add style checking to CI
- [ ] Format existing codebase

**Estimate:** 1-2 days
**Impact:** Low (improves maintainability)
**Risk:** Low

#### 3.3 Performance Benchmarks

**Rationale (ProDO):**
- No performance metrics
- Hard to identify regressions

**Design (SolnArch):**
- Create benchmark suite
- Track performance over time

**Implementation (UC-SME):**
- Add Google Benchmark or custom benchmarks
- Measure rendering performance
- Track memory usage

**Tasks:**
- [ ] Add benchmark infrastructure
- [ ] Create performance tests for critical paths
- [ ] Set up performance tracking

**Estimate:** 2-3 days
**Impact:** Low (enables optimization)
**Risk:** Low

### Priority 4: Future Enhancements (Nice to Have - P3)

These items are valuable but lower priority.

#### 4.1 Package Management
- Add pkg-config support (already partially implemented in makefile)
- Create proper installation targets

#### 4.2 Advanced Testing
- Property-based testing
- Fuzz testing for robustness

#### 4.3 Code Metrics
- Complexity analysis (cyclomatic, halstead)
- Maintainability index tracking

#### 4.4 Documentation Site
- Hosted API documentation
- Tutorials and guides

---

## Detailed Implementation Plan

### Phase 1: Foundation (Week 1-2)

**Goal:** Address critical gaps and establish testing baseline

| Task | Priority | Owner | Estimate | Dependencies |
|------|----------|-------|----------|--------------|
| Create display_stub unit tests | P0 | UC-SME | 1 day | None |
| Create einkgfx.c unit tests | P0 | UC-SME | 1 day | None |
| Set up coverage measurement | P0 | UC-SME | 1 day | Tests exist |
| Initial coverage analysis | P0 | ProDO | 0.5 day | Coverage setup |
| Add error handling audit | P0 | SolnArch | 1 day | None |
| Define error handling standards | P0 | SolnArch | 0.5 day | Audit complete |

**Deliverables:**
- New test files: `test/display/test_display_stub.c`, `test/core/test_einkgfx.c`
- Coverage report with baseline metrics
- Error handling standards document

**Success Criteria:**
- All core modules have unit tests
- Coverage baseline established
- Error handling standards documented

### Phase 2: Quality (Week 3-4)

**Goal:** Improve code quality and consistency

| Task | Priority | Owner | Estimate | Dependencies |
|------|----------|-------|----------|--------------|
| Add memory safety checks | P1 | UC-SME | 2 days | Phase 1 |
| Update error handling in code | P1 | UC-SME | 2 days | Standards |
| Add negative tests | P1 | UC-SME | 1 day | Tests exist |
| Add API documentation | P1 | ProDO | 2 days | None |
| Enhance makefile | P1 | UC-SME | 1 day | None |
| Create CMakeLists.txt | P1 | UC-SME | 1 day | None |

**Deliverables:**
- Memory-safe code with validation
- Consistent error handling throughout
- Complete negative test suite
- Updated header files with documentation
- Enhanced build system

**Success Criteria:**
- All public functions have NULL checks
- Error handling is consistent
- API documentation is complete
- Build system supports multiple configurations

### Phase 3: Infrastructure (Week 5-6)

**Goal:** Establish modern development infrastructure

| Task | Priority | Owner | Estimate | Dependencies |
|------|----------|-------|----------|--------------|
| Create GitHub Actions workflow | P2 | ProDO | 1 day | None |
| Add static analysis (Cppcheck) | P2 | UC-SME | 1 day | Build system |
| Add clang-format configuration | P2 | UC-SME | 0.5 day | None |
| Add style checking to CI | P2 | UC-SME | 0.5 day | clang-format |
| Complete test coverage to 90% | P1 | UC-SME | 2 days | Phase 2 |

**Deliverables:**
- `.github/workflows/ci.yml`
- Static analysis configuration
- `.clang-format` file
- 90%+ test coverage

**Success Criteria:**
- CI pipeline runs on all PRs
- All checks pass in CI
- Test coverage ≥90%

### Phase 4: Polish (Week 7-8)

**Goal:** Final improvements and documentation

| Task | Priority | Owner | Estimate | Dependencies |
|------|----------|-------|----------|--------------|
| Add performance benchmarks | P2 | UC-SME | 2 days | Phase 3 |
| Complete API documentation | P2 | ProDO | 1 day | Phase 2 |
| Set up Doxygen | P2 | ProDO | 0.5 day | Documentation |
| Final code review | P2 | All | 1 day | All phases |

**Deliverables:**
- Benchmark suite
- Complete API documentation
- Doxygen configuration
- Clean, reviewed codebase

**Success Criteria:**
- Performance benchmarks established
- Full API documentation generated
- All team members approve final state

---

## Test Coverage Analysis

### Current Test Files

```
test/
├── canvas/
│   ├── test_canvas_draw_functions.c
│   ├── test_canvas_drawing.c
│   └── test_canvas_lifetime.c
├── viewport/
│   ├── test_viewport_coordinate_transform.c
│   ├── test_viewport_lifecycle.c
│   └── test_viewport_orientation.c
├── ui/
│   ├── test_ui_element.c
│   ├── test_ui_factory.c
│   └── test_ui_screen.c
├── data/
│   └── test_data_source.c
├── core/
│   └── test_types.c
├── integration/
│   └── test_integration.c
└── harness.c
```

### Missing Test Coverage

| Module | Status | Missing Tests |
|--------|--------|--------------|
| `src/display/display_stub.c` | ❌ No tests | All functions |
| `src/einkgfx.c` | ⚠️ Partial | Unit tests for pipeline functions |
| `src/canvas/canvas.c` | ✅ Good | Edge cases for draw functions |
| `src/viewport/viewport.c` | ✅ Good | Coordinate transform edge cases |
| `src/data/data_source.c` | ✅ Good | Boundary conditions |
| `src/ui/ui_*.c` | ✅ Good | Interaction tests |

### Test Quality Assessment

**Strengths:**
- ✅ Consistent test structure
- ✅ Good use of test harness (print_pass/print_fail)
- ✅ Tests cover happy paths
- ✅ Integration tests verify full pipeline

**Improvements Needed:**
- ⚠️ **Negative tests**: Missing tests for invalid inputs, error conditions
- ⚠️ **Edge cases**: Boundary conditions not fully tested
- ⚠️ **Mocking**: Hardware dependencies make some tests hard to write
- ⚠️ **Isolation**: Some tests could be more isolated

---

## Code Quality Assessment

### Architecture Review (SolnArch Perspective)

**✅ Well-Designed:**
- Clean separation: Data Source → UI Screen → Viewport → Canvas
- Good abstraction levels
- Appropriate use of polymorphism (function pointers in UIElement)
- Clear module boundaries

**⚠️ Areas for Improvement:**

1. **Error Handling**
   ```c
   // Current: Inconsistent
   bool einkgfx_init(void);  // Returns bool
   void einkgfx_shutdown(void);  // Returns void
   DisplayError display_init(void);  // Returns enum
   ```
   
   **Recommendation:** Standardize on return types. Use `bool` for success/failure, reserve `void` for operations that cannot fail.

2. **Memory Management**
   ```c
   // Current: Uses malloc/free
   Canvas* canvas_create(uint32_t width, uint32_t height) {
       Canvas* self = malloc(sizeof(Canvas));
       // ...
   }
   ```
   
   **Recommendation:** For embedded use, consider:
   - Option 1: Keep malloc/free but add validation
   - Option 2: Add static pool allocator for production builds
   - Option 3: Allow user to provide allocator functions

3. **NULL Safety**
   ```c
   // Current: Some functions check, some don't
   void canvas_clear(Canvas *c, unsigned char color) {
       if (NULL == c || NULL == c->buf) {
           return;
       }
       // ✅ Good
   }
   
   void draw_pixel(Canvas *c, const Viewport *v, int x, int y, unsigned char value) {
       if (NULL == c || NULL == c->buf || NULL == v) {
           return;
       }
       // ✅ Good
   }
   ```
   
   **Recommendation:** Add NULL checks to ALL public functions. Use static analysis to verify.

4. **Bounds Checking**
   ```c
   // Current: draw_pixel has bounds checking
   if (tx >= 0 && tx < (int)c->width && ty >= 0 && ty < (int)c->height) {
       c->buf[ty * (int)c->width + tx] = value;
   }
   
   // But: draw_rect does not check if rectangle extends beyond canvas
   ```
   
   **Recommendation:** Add bounds checking to all drawing functions, or document that callers must ensure validity.

### Embedded-Specific Review (UC-SME Perspective)

**✅ Good Practices:**
- Uses `unsigned char` for pixel data (conventional for graphics)
- Uses fixed-point arithmetic where appropriate
- Appropriate use of `volatile` (though needs verification)
- Clean data structures

**⚠️ Concerns:**

1. **Dynamic Memory Allocation**
   - Uses `malloc`/`free` throughout
   - In embedded systems, heap can fragment
   - No error handling for malloc failures
   
   **Recommendation:** 
   - Add NULL checks after all malloc calls
   - Consider adding `EINKGFX_NO_MALLOC` build option for static allocation

2. **Volatile Usage**
   - Need to verify all memory-mapped I/O uses `volatile`
   - Display stub writes to file (not hardware registers)
   
   **Recommendation:** Audit all pointer accesses to memory-mapped regions.

3. **Endianness**
   - No explicit handling of endianness
   - Could be issue on some platforms
   
   **Recommendation:** Document endianness assumptions. Add static assertions if needed.

4. **Alignment**
   - No explicit alignment guarantees
   
   **Recommendation:** Use `__attribute__((aligned))` where needed for DMA.

---

## Build System Assessment

### Current Makefile

**✅ Strengths:**
- Supports building library (static and shared)
- Builds examples
- Supports demo target
- Generates pkg-config file
- Good test infrastructure

**⚠️ Improvements Needed:**

1. **Test Execution**
   - Tests are built but not automatically run
   - No coverage generation
   
2. **Warnings**
   - Uses `-Werror` (good)
   - Could add more specific warnings

3. **Dependencies**
   - Uses wildcard for source files (good)
   - Could track dependencies more precisely

4. **Cross-Compilation**
   - Currently only builds for host
   - No support for embedded toolchains

### Recommended Makefile Improvements

```makefile
# Add these targets

.PHONY: test
run-tests: $(TEST_RUNNERS)
    @echo "Running all tests..."
    @for test in $(TEST_RUNNERS); do \
        echo "Running $$test..."; \
        ./build/test/$$test || exit 1; \
    done
    @echo "All tests passed!"

.PHONY: coverage
coverage: CFLAGS += --coverage LDFLAGS += --coverage
coverage: all test
    @echo "Generating coverage report..."
    lcov --capture --directory . --output-file coverage.info
    genhtml coverage.info --output-directory coverage_report
    @echo "Coverage report: file://$$(pwd)/coverage_report/index.html"

.PHONY: check
check: 
    @echo "Running static analysis..."
    cppcheck --enable=all --inconclusive src/ test/ examples/
```

---

## Tooling Recommendations

### Recommended Tools

| Tool | Purpose | Priority |
|------|---------|----------|
| **GCC/Clang** | Compiler | P0 |
| **GDB** | Debugger | P0 |
| **Make/CMake** | Build system | P0 |
| **GitHub Actions** | CI/CD | P1 |
| **Cppcheck** | Static analysis | P1 |
| **gcov/lcov** | Coverage analysis | P1 |
| **clang-format** | Code formatting | P2 |
| **Doxygen** | Documentation | P2 |
| **Valgrind** | Memory analysis | P2 |

### Configuration Files to Add

```
.github/
└── workflows/
    └── ci.yml              # CI/CD pipeline

.tools/
├── clang-format           # Code formatting rules
├── cppcheck.config        # Static analysis config
└── Doxyfile              # Documentation config

Makefile                   # Enhanced makefile
CMakeLists.txt            # CMake build configuration
```

---

## Success Metrics

### Quantitative Metrics

| Metric | Current | Target | Measurement |
|--------|---------|--------|-------------|
| Test Coverage | ~70% | ≥90% | gcov/lcov |
| Build Time | N/A | <1 min | CI timing |
| Static Analysis Warnings | N/A | 0 | Cppcheck |
| Memory Leaks | N/A | 0 | Valgrind |
| Code Style Compliance | N/A | 100% | clang-format |

### Qualitative Metrics

| Metric | Current | Target |
|--------|---------|--------|
| Error Handling Consistency | Partial | Complete |
| API Documentation | Partial | Complete |
| Build System Reliability | Basic | Robust |
| Developer Onboarding Time | N/A | <1 hour |
| CI Pipeline | None | Automated |

---

## Risk Assessment

### Technical Risks

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| API changes break existing code | Medium | High | Version compatibility, deprecation warnings |
| Memory safety changes affect performance | Low | Medium | Benchmark before/after |
| Test suite becomes slow | Low | Medium | Optimize tests, parallel execution |
| Static analysis false positives | Medium | Low | Configure appropriately, suppress known issues |

### Resource Risks

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| Time pressure to deliver features | High | Medium | Prioritize ruthlessly, focus on P0/P1 |
| Team availability | Medium | Medium | Break work into small, parallelizable tasks |
| Toolchain compatibility issues | Low | Medium | Test on multiple platforms early |

---

## Communication Plan

### Stakeholders

| Role | Interest | Communication Frequency |
|------|----------|------------------------|
| **Library Users** | Stability, features | Release notes, changelog |
| **Maintainers** | Code quality, maintainability | Weekly sync, PR reviews |
| **Product Owner** | Prioritization, timeline | Daily standup, sprint planning |
| **Architect** | Design decisions | As needed, design reviews |
| **SME** | Technical implementation | As needed, code reviews |

### Key Messages

1. **To Users:**
   - "We're improving code quality and test coverage"
   - "Expect minor API improvements in next release"
   - "No breaking changes planned"

2. **To Maintainers:**
   - "New testing infrastructure will be added"
   - "CI pipeline will enforce quality checks"
   - "Code reviews will include quality criteria"

3. **To Team:**
   - "Focus on P0/P1 items first"
   - "All PRs must include tests"
   - "Code quality is everyone's responsibility"

---

## Timeline

### Visual Roadmap

```
Week 1-2 (Phase 1: Foundation)
├── Create missing unit tests
├── Set up coverage measurement
├── Define error handling standards
└── Initial quality audit

Week 3-4 (Phase 2: Quality)
├── Memory safety improvements
├── Error handling implementation
├── API documentation
└── Build system enhancements

Week 5-6 (Phase 3: Infrastructure)
├── CI pipeline setup
├── Static analysis integration
├── Code style enforcement
└── Achieve 90% coverage

Week 7-8 (Phase 4: Polish)
├── Performance benchmarks
├── Complete documentation
├── Final code review
└── Release preparation
```

### Milestones

| Milestone | Date | Deliverables |
|-----------|------|--------------|
| **M1: Foundation Complete** | Week 2 | Unit tests for all modules, coverage baseline |
| **M2: Quality Complete** | Week 4 | Memory safety, error handling, API docs |
| **M3: Infrastructure Complete** | Week 6 | CI pipeline, 90% coverage |
| **M4: Release Ready** | Week 8 | All improvements complete, release candidate |

---

## Next Steps

### Immediate Actions (This Week)

1. **ProDO to do:**
   - [ ] Review and approve this plan
   - [ ] Prioritize tasks based on business needs
   - [ ] Assign owners to each task
   - [ ] Create tracking issues for each task

2. **UC-SME to do:**
   - [ ] Create `test/display/test_display_stub.c`
   - [ ] Create `test/core/test_einkgfx.c`
   - [ ] Set up gcov/lcov for coverage measurement

3. **SolnArch to do:**
   - [ ] Conduct error handling audit
   - [ ] Define error handling standards
   - [ ] Review test design patterns

### Meeting Schedule

| Meeting | Frequency | Attendees |
|---------|-----------|-----------|
| **Daily Standup** | Daily | All team members |
| **Code Review** | As needed | SME + Author |
| **Design Review** | Weekly | Architect + SME |
| **Sprint Planning** | Bi-weekly | All |
| **Retrospective** | Bi-weekly | All |

---

## Appendix A: Test File Templates

### Unit Test Template

```c
/*
 * test_module_function.c
 * 
 * Unit tests for module/function
 */

#include "module.h"
#include "harness.h"

/* Test function declarations */
int test_function_happy_path(void);
int test_function_edge_case(void);
int test_function_null_inputs(void);
int test_function_invalid_params(void);

int test_function_happy_path() {
    /* Setup */
    Module* m = module_create(valid_params);
    
    /* Exercise */
    Result result = module_function(m, valid_input);
    
    /* Verify */
    if (expected != result) {
        print_fail("Expected %d, got %d", expected, result);
        module_destroy(&m);
        return 1;
    }
    
    /* Teardown */
    module_destroy(&m);
    print_pass("Happy path test passed");
    return 0;
}

int test_function_null_inputs() {
    /* Test NULL handling */
    module_function(NULL, valid_input); /* Should not crash */
    module_function(valid_module, NULL); /* Should not crash */
    print_pass("NULL input handling test passed");
    return 0;
}

int main() {
    int failed = 0;
    
    failed += test_function_happy_path();
    failed += test_function_edge_case();
    failed += test_function_null_inputs();
    failed += test_function_invalid_params();
    
    printf("\nResults: %d/%d tests passed\n", 
           TEST_COUNT - failed, TEST_COUNT);
    
    return failed > 0 ? 1 : 0;
}
```

### CMakeLists.txt Template

```cmake
cmake_minimum_required(VERSION 3.15)

project(eink-gfx-lib
    VERSION 0.0.0
    DESCRIPTION "E-Ink Graphics Library"
    LANGUAGES C)

# Options
option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(BUILD_TESTS "Build tests" ON)
option(BUILD_EXAMPLES "Build examples" ON)
option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

# Compiler flags
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(ENABLE_COVERAGE)
    add_compile_options(--coverage)
    add_link_options(--coverage)
endif()

# Sources
file(GLOB_RECURSE LIB_SOURCES "src/*.c")
file(GLOB_RECURSE TEST_SOURCES "test/*.c")
file(GLOB_RECURSE EXAMPLE_SOURCES "examples/*.c")

# Library
add_library(einkgfx ${LIB_SOURCES})

target_include_directories(einkgfx
    PUBLIC src
    PRIVATE src/canvas
    PRIVATE src/viewport
    PRIVATE src/ui
    PRIVATE src/data
    PRIVATE src/display
    PRIVATE src/core)

# Tests
if(BUILD_TESTS)
    enable_testing()
    
    foreach(TEST_SOURCE ${TEST_SOURCES})
        get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
        add_executable(${TEST_NAME} ${TEST_SOURCE})
        target_link_libraries(${TEST_NAME} einkgfx)
        add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    endforeach()
endif()

# Examples
if(BUILD_EXAMPLES)
    foreach(EXAMPLE_SOURCE ${EXAMPLE_SOURCES})
        get_filename_component(EXAMPLE_NAME ${EXAMPLE_SOURCE} NAME_WE)
        add_executable(${EXAMPLE_NAME} ${EXAMPLE_SOURCE})
        target_link_libraries(${EXAMPLE_NAME} einkgfx)
    endforeach()
endif()
```

### GitHub Actions Workflow Template

```yaml
name: CI

on:
  push:
    branches: [ main, gj/ui ]
  pull_request:
    branches: [ main ]

jobs:
  build:
    runs-on: ubuntu-latest
    strategy:
      matrix:
        compiler: [gcc, clang]
        build_type: [Debug, Release]
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Install dependencies
      run: |
        sudo apt-get update
        sudo apt-get install -y gcc clang cppcheck lcov
    
    - name: Configure CMake
      run: cmake -B build -DCMAKE_BUILD_TYPE=${{ matrix.build_type }}
    
    - name: Build
      run: cmake --build build --config ${{ matrix.build_type }}
    
    - name: Run tests
      run: |
        cd build
        ctest --output-on-failure
    
    - name: Static analysis
      run: cppcheck --enable=all --inconclusive src/ test/ examples/
    
    - name: Code style
      run: |
        # Check if clang-format is available
        clang-format --dry-run --Werror src/**/*.c src/**/*.h test/**/*.c test/**/*.h

  coverage:
    needs: build
    runs-on: ubuntu-latest
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Install dependencies
      run: |
        sudo apt-get update
        sudo apt-get install -y gcovr lcov
    
    - name: Build with coverage
      run: |
        cmake -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
        cmake --build build
    
    - name: Run tests
      run: |
        cd build
        ctest --output-on-failure
    
    - name: Generate coverage report
      run: |
        lcov --capture --directory build --output-file coverage.info
        lcov --remove coverage.info '/usr/*' '*/test/*' '*/build/*' --output-file coverage.info
        genhtml coverage.info --output-directory coverage_report
    
    - name: Upload coverage report
      uses: actions/upload-artifact@v3
      with:
        name: coverage-report
        path: coverage_report/
```

---

## Appendix B: Error Handling Standards

### Function Return Types

| Situation | Return Type | Rationale |
|-----------|-------------|-----------|
| Operation can fail, caller needs to know | `bool` | Simple success/failure |
| Operation can fail with multiple error types | `ErrorCode` enum | Rich error information |
| Operation cannot fail | `void` | No error possible |
| Returning data that might not exist | Pointer (NULL on error) | Common C pattern |

### Error Code Enum

```c
typedef enum {
    EINKGFX_OK = 0,
    EINKGFX_ERR_INVALID_PARAM,
    EINKGFX_ERR_NO_MEMORY,
    EINKGFX_ERR_NOT_INITIALIZED,
    EINKGFX_ERR_ALREADY_INITIALIZED,
    EINKGFX_ERR_NOT_IMPLEMENTED,
    EINKGFX_ERR_INTERNAL
} EinkGfxError;
```

### NULL Handling Pattern

```c
// For functions that accept pointers
void my_function(MyType* obj) {
    if (NULL == obj) {
        // Option 1: Silent return (for void functions)
        return;
        
        // Option 2: Return error code
        // return ERR_INVALID_PARAM;
    }
    // ... function body
}

// For functions that return pointers
MyType* my_function_create(...)
{
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return NULL;  // Caller must check
    }
    // ... initialization
    return obj;
}

// For functions that modify pointer parameters
bool my_function_init(MyType** obj_out) {
    if (NULL == obj_out) {
        return false;
    }
    
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return false;
    }
    
    *obj_out = obj;
    return true;
}
```

### Assertions

```c
// Use for internal consistency checks (should never fail in production)
#include <assert.h>

void internal_function(...) {
    assert(obj != NULL && "obj must not be NULL");
    assert(obj->state == STATE_INITIALIZED && "obj must be initialized");
    // ...
}

// Custom assertion for embedded (doesn't abort)
#define EINKGFX_ASSERT(cond) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "Assertion failed: %s:%d: %s\n", \
                    __FILE__, __LINE__, #cond); \
            return false; \
        } \
    } while(0)
```

---

## Appendix C: Memory Safety Standards

### Allocation Patterns

```c
// Pattern 1: Simple allocation with NULL check
MyType* my_type_create() {
    MyType* obj = malloc(sizeof(MyType));
    if (NULL == obj) {
        return NULL;
    }
    // Initialize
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
        free(obj);
        return NULL;
    }
    
    // Initialize
    return obj;
}

// Pattern 3: Destruction with NULL checks
void my_type_destroy(MyType** obj) {
    if (NULL != obj && NULL != *obj) {
        if (NULL != (*obj)->buffer) {
            free((*obj)->buffer);
        }
        free(*obj);
        *obj = NULL;
    }
}
```

### Bounds Checking

```c
// Always check array bounds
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

// For rectangles, check all corners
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

## Document Information

| Field | Value |
|-------|-------|
| **Version** | 1.0 |
| **Status** | Draft |
| **Author** | ProDO (Product Owner) |
| **Contributors** | SolnArch (Solution Architect), UC-SME (Embedded C SME) |
| **Created** | 2026-06-12 |
| **Last Updated** | 2026-06-12 |
| **Reviewers** | TBD |
| **Approval Date** | TBD |

---

*This document is a living document and will be updated as the improvement plan progresses.*
