# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [Unreleased]

### Added

- **Phase 1: Foundation**
  - Unit tests for `display_stub.c` (7 tests)
  - Unit tests for `einkgfx.c` (9 tests)
  - Coverage measurement infrastructure (gcov/lcov)
  - Error handling standards document
  - Initial coverage baseline: 88.3% lines, 93.5% functions

- **Phase 2: Quality**
  - Memory safety improvements (bounds checking, enum validation)
  - `canvas_set_orientation()` function implementation
  - `CANVAS_ORIENTATION_COUNT` and `VIEWPORT_ORIENTATION_COUNT` enum values
  - Complete API documentation in all public headers (Doxygen-style)
  - CMake build system support (CMakeLists.txt)
  - pkg-config file generation

- **Phase 3: Infrastructure**
  - GitHub Actions CI pipeline (skinny design)
  - cppcheck static analysis integration
  - clang-format code style checking
  - `make check` target for static analysis
  - `make format-check` target for style checking
  - `make format` target for code formatting

- **Phase 4: Polish**
  - Performance benchmarks suite
  - Doxygen configuration for API documentation
  - CHANGELOG.md for release tracking
  - README.md with complete developer guide

### Changed

- Memory safety: Added bounds checking for enum-based array accesses
- Memory safety: Fixed `canvas_set_pixel()` bounds checking for unsigned types
- API documentation: All public headers now have comprehensive Doxygen comments
- Build system: Added new targets (check, format-check, format, doxygen, benchmarks)

### Fixed

- `canvas_get_orientation_str()`: Added enum range validation to prevent array overflow
- `canvas_set_pixel()`: Removed redundant bounds checks for unsigned parameters
- Implement missing `canvas_set_orientation()` function that was declared but not defined

---

## [0.0.0-DEV] - Initial Development

### Added

- Core library architecture (Canvas, Viewport, UI, Data Source)
- Display stub implementation
- Test harness and infrastructure
- Example programs (demo, PGM export)
- Initial Makefile build system

---

[Unreleased]: https://github.com/(repo-url)/compare/v0.0.0-DEV...HEAD
