# E-Ink Graphics Library (eink-gfx-lib)

> **Version:** 0.0.0-DEV  
> **License:** (See LICENSE if present)  
> **Status:** Active Development

---

## Overview

**eink-gfx-lib** is a lightweight, embedded-friendly graphics library designed for E-Ink displays. It provides a clean abstraction for rendering content to E-Ink panels with support for viewports, canvases, UI elements, and data sources.

### Architecture Pipeline

The library follows a four-stage rendering pipeline:

```
[Static Data Source] -> [UIScreen Context] -> [Viewport Camera] -> [Canvas VRAM]
```

- **Data Source**: Provides content (titles, text, time strings)
- **UIScreen**: Manages UI element layout and scrolling
- **Viewport**: Handles coordinate transformation and clipping
- **Canvas**: Represents the raw pixel buffer

---

## Quick Start

### Prerequisites

- C compiler (GCC, Clang, or compatible)
- GNU Make (for Makefile builds)
- CMake 3.15+ (for CMake builds, optional)
- pkg-config (optional, for installation)

### Simple Build (Make)

```bash
# Build library, tests, and examples
make

# Run all tests
make test
make run-tests

# Build with coverage
make coverage

# Clean
make clean
```

### Simple Build (CMake)

```bash
# Configure and build
mkdir build && cd build
cmake ..
make

# Run tests
ctest --output-on-failure

# Or run specific test
./test_canvas_draw_functions
```

---

## Build Systems

This project supports **both Make and CMake** build systems. Both can coexist and produce the same outputs.

### Makefile (Original)

The traditional Makefile is the primary build system and remains unchanged.

#### Make Targets

| Target | Description |
|--------|-------------|
| `all` | Build static library, shared library, and pkg-config file (default) |
| `demo` | Build example programs |
| `test` | Build all test executables |
| `run-tests` | Build and run all tests |
| `coverage` | Build with coverage, run tests, generate HTML report |
| `clean` | Remove all build artifacts |
| `install` | Install library, headers, and pkg-config to PREFIX (/usr/local by default) |
| `uninstall` | Remove installed files |

#### Make Variables

| Variable | Default | Description |
|----------|---------|-------------|
| `PREFIX` | `/usr/local` | Installation prefix |
| `CC` | `gcc` | C compiler |
| `CFLAGS` | `-Wall -Wextra -O2 -Werror ...` | Compiler flags |
| `VERSION` | `0.0.0-DEV` | Library version |

Example:
```bash
make PREFIX=/usr install
make CC=clang
```

### CMake (Modern)

CMake provides a modern, cross-platform build system with additional features.

#### CMake Options

| Option | Default | Description |
|--------|---------|-------------|
| `BUILD_SHARED_LIBS` | `ON` | Build shared library (libeinkgfx.so) |
| `BUILD_STATIC_LIB` | `ON` | Build static library (libeinkgfx.a) |
| `BUILD_TESTS` | `ON` | Build test executables |
| `BUILD_EXAMPLES` | `ON` | Build example programs |
| `ENABLE_COVERAGE` | `OFF` | Enable coverage instrumentation |
| `ENABLE_WERROR` | `ON` | Treat warnings as errors |

#### CMake Build Examples

```bash
# Basic build (shared + static libs, tests, examples)
mkdir build && cd build
cmake ..
make

# Build with coverage
cmake -DENABLE_COVERAGE=ON ..
make
ctest
lcov --capture --directory . --output-file coverage.info
genhtml coverage.info --output-directory coverage_report

# Build without warnings-as-errors
cmake -DENABLE_WERROR=OFF ..
make

# Build static library only
cmake -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTS=OFF -DBUILD_EXAMPLES=OFF ..
make

# Install
cmake --install . --prefix /usr/local
```

---

## Testing

### Running Tests with Make

```bash
# Build and run all tests
make run-tests

# Or build tests and run manually
make test
./build/test/canvas/test_canvas_lifetime
./build/test/display/test_display_stub
# etc.
```

### Running Tests with CMake

```bash
cd build
ctest --output-on-failure        # Run all tests
ctest -R canvas                  # Run canvas tests only
ctest -V                        # Verbose output

# Run specific test executable
./test_canvas_draw_functions
./test_einkgfx
./test_display_stub
```

### Test Coverage

Both build systems support coverage measurement using gcov/lcov.

**With Make:**
```bash
make coverage
# Report: coverage_report/index.html
```

**With CMake:**
```bash
cmake -DENABLE_COVERAGE=ON ..
make
lcov --capture --directory . --output-file coverage.info
lcov --remove coverage.info '/usr/*' '*/test/*' --output-file coverage.info.clean
genhtml coverage.info.clean --output-directory coverage_report
```

---

## Installation

### Using Make

```bash
# Build and install
make && make install

# Install to custom prefix
make PREFIX=/opt/eink install

# Uninstall
make PREFIX=/opt/eink uninstall
```

### Using CMake

```bash
mkdir build && cd build
cmake ..
sudo make install        # Installs to /usr/local by default

# Custom prefix
cmake -DCMAKE_INSTALL_PREFIX=/opt/eink ..
make install
```

### pkg-config

After installation, you can use pkg-config to get compiler and linker flags:

```bash
# Get compile flags
pkg-config --cflags einkgfx

# Get linker flags
pkg-config --libs einkgfx

# Example usage
gcc my_program.c -o my_program $(pkg-config --cflags --libs einkgfx) -lm
```

---

## Usage Examples

### Basic Usage

```c
#include "einkgfx.h"

int main() {
    Canvas *canvas;
    Viewport *viewport;
    UIScreen screen;
    
    // Initialize the pipeline
    if (!einkgfx_pipeline_create(&canvas, &viewport, &screen, 800, 600)) {
        fprintf(stderr, "Failed to create pipeline\n");
        return 1;
    }
    
    // Clear canvas
    canvas_clear(canvas, 0);
    
    // Render data from a static source
    StaticDataSource data_source;
    static_data_source_init(&data_source);
    static_data_source_add_entry(&data_source, "Hello", "12:00 PM", "World");
    
    einkgfx_render_data_source(canvas, viewport, &screen, &data_source);
    
    // Cleanup
    einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    
    return 0;
}
```

### Compiling an Example

```bash
# Using pkg-config (after installation)
gcc my_program.c -o my_program $(pkg-config --cflags --libs einkgfx) -lm

# Manual compilation
gcc my_program.c -o my_program -I/path/to/src -L/path/to/build -leinkgfx -lm
```

---

## Project Structure

```
eink-gfx-lib/
├── src/                    # Source code
│   ├── canvas/             # Canvas management (pixel buffer)
│   │   ├── canvas.c
│   │   └── canvas.h
│   ├── core/               # Core types and utilities
│   │   └── types.h
│   ├── data/               # Data source management
│   │   ├── data_source.c
│   │   └── data_source.h
│   ├── display/            # Display hardware interface
│   │   ├── display.c
│   │   └── display.h
│   ├── ui/                 # UI system
│   │   ├── ui_element.c
│   │   ├── ui_element.h
│   │   ├── ui_factory.c
│   │   ├── ui_factory.h
│   │   ├── ui_screen.c
│   │   └── ui_screen.h
│   ├── viewport/           # Viewport (camera/coordinate transform)
│   │   ├── viewport.c
│   │   └── viewport.h
│   ├── einkgfx.c          # Library entry points
│   └── einkgfx.h          # Master header
│
├── test/                   # Unit and integration tests
│   ├── canvas/
│   ├── core/
│   ├── data/
│   ├── display/
│   ├── integration/
│   ├── ui/
│   ├── viewport/
│   ├── harness.c          # Test harness utilities
│   └── harness.h
│
├── examples/              # Example programs
│   ├── demo.c             # Full pipeline demo
│   └── example_pgm.c      # PGM file example
│
├── docs/                   # Documentation
│   ├── buffer_arch.md     # Buffer architecture
│   ├── codebase_improvement_plan.md
│   ├── emulator.md
│   ├── error_handling_standards.md
│   ├── hardware.md
│   ├── phase1_summary.md
│   ├── phase2_summary.md
│   ├── style.md
│   └── archive/
│
├── cmake/                 # CMake configuration
│   └── einkgfx.pc.in      # pkg-config template
│
├── CMakeLists.txt          # CMake build configuration
├── makefile               # Make build configuration
└── README.md              # This file
```

---

## API Documentation

All public headers include comprehensive Doxygen-style documentation. For detailed API reference, see the header files:

- `src/einkgfx.h` - Master header with library entry points
- `src/canvas/canvas.h` - Canvas management
- `src/viewport/viewport.h` - Viewport and coordinate transformation
- `src/data/data_source.h` - Static data source management
- `src/display/display.h` - Display hardware interface
- `src/ui/ui_*.h` - UI element system
- `src/core/types.h` - Core types and constants

---

## Code Quality

### Memory Safety

- All public functions validate NULL parameters
- All malloc calls check return values
- Array bounds are validated before access
- Enum-based array indexing uses COUNT values for range validation

### Error Handling

- Consistent error handling patterns across all modules
- NULL parameters: silent return for void functions, error return for others
- Memory allocation failures: return NULL or false
- Invalid parameters: return appropriate error codes

### Portability

- Pure C99/C11 code
- No external dependencies (except for build tools)
- Supports embedded platforms (ARM, etc.)
- Endianness-agnostic

---

## Build Matrix

| Platform | Compiler | Build System | Status |
|----------|----------|--------------|--------|
| Linux x86_64 | GCC | Make | ✅ Tested |
| Linux x86_64 | GCC | CMake | ✅ Tested |
| Linux x86_64 | Clang | Make | ✅ Expected |
| Linux x86_64 | Clang | CMake | ✅ Expected |
| ARM (embedded) | arm-gcc | Make | ✅ Expected |
| ARM (embedded) | arm-gcc | CMake | ✅ Expected (with toolchain file) |

---

## Contributing

### Code Style

- Follow existing style (see `.editorconfig`)
- Use Doxygen-style comments for public APIs
- Keep lines under 100 characters where practical
- Use `NULL` for pointers, not `0` or `NULLPTR`
- Use `bool` for boolean returns, not `int`

### Testing

- All new code must include unit tests
- Tests should cover happy paths and error cases
- Use the existing test harness (`test/harness.h`)
- Test files follow naming: `test/<module>/test_<feature>.c`

### Pull Requests

1. Run `make test` or `ctest` - all tests must pass
2. Run `make clean && make` - build must succeed
3. For CMake changes: test with both GCC and Clang
4. Update documentation as needed

---

## Troubleshooting

### "harness.h: No such file or directory"

Ensure the test directory is in your include path:
```bash
# For Make: already handled by makefile
# For CMake: already handled by CMakeLists.txt
# For manual builds: add -Itest to compiler flags
```

### Build fails with -Werror

Disable warnings-as-errors:
```bash
# Make
make CFLAGS="$(CFLAGS) -Wno-error"

# CMake
cmake -DENABLE_WERROR=OFF ..
```

### Missing /mnt/eink directory (display stub)

The display stub writes to `/mnt/eink/frame.pgm`. Either:
- Create the directory: `sudo mkdir -p /mnt/eink`
- Modify `display_stub.c` to use a different path
- Ignore the error (stub returns error code, doesn't crash)

---

## License

(Note: License file not currently present in repository. Add LICENSE file as needed.)

---

## Contact & Support

This is an internal project. See project documentation or contact the maintainers.
