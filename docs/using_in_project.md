# Using eink-gfx-lib in Your Project

This guide explains how to integrate **eink-gfx-lib** as a git submodule into your project and build it as a static library.

---

## Overview

**eink-gfx-lib** can be integrated into your project in several ways:

| Method | Best For | Complexity |
|--------|----------|------------|
| Git Submodule + Makefile | Make-based projects | ⭐⭐ |
| Git Submodule + CMake | CMake-based projects | ⭐⭐ |
| Clone + Manual Build | Simple projects | ⭐ |

---

## Method 1: Git Submodule + Makefile

### Step 1: Add as a Git Submodule

```bash
# In your project root directory:
cd /path/to/your/project

# Add the library as a submodule
git submodule add <repository-url> external/eink-gfx-lib

# Initialize and update the submodule
git submodule update --init --recursive
```

Replace `<repository-url>` with the actual git repository URL for eink-gfx-lib.

### Step 2: Update Your Makefile

```makefile
# Your project's Makefile

# Path to the eink-gfx-lib submodule
EINKGFX_DIR := external/eink-gfx-lib

# Target to build eink-gfx-lib first
.PHONY: einkgfx
einkgfx:
	cd $(EINKGFX_DIR) && make clean && make

# Your program settings
YOUR_PROGRAM := bin/your_program
YOUR_SOURCES := $(wildcard src/*.c src/**/*.c)

# Compiler and flags
CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2

# Include path for eink-gfx-lib headers
INCLUDES := -I$(EINKGFX_DIR)/src

# Linker flags: link with static library and math library
LDFLAGS := -L$(EINKGFX_DIR)/build -leinkgfx -lm

# Build your program (depends on einkgfx library)
$(YOUR_PROGRAM): $(YOUR_SOURCES) $(EINKGFX_DIR)/build/libeinkgfx.a
	@mkdir -p bin
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDFLAGS)

# Default target: build library first, then your program
all: einkgfx $(YOUR_PROGRAM)

# Clean: remove your build artifacts and clean the library
clean:
	rm -rf bin/
	cd $(EINKGFX_DIR) && make clean

.PHONY: all clean einkgfx
```

### Step 3: Your Code

```c
// src/main.c
#include "einkgfx.h"

int main() {
    Canvas *canvas;
    Viewport *viewport;
    UIScreen screen;
    
    // Initialize the rendering pipeline
    if (!einkgfx_pipeline_create(&canvas, &viewport, &screen, 800, 600)) {
        fprintf(stderr, "Failed to create pipeline\n");
        return 1;
    }
    
    // Clear the canvas
    canvas_clear(canvas, 0xFF);  // White background
    
    // Do your rendering here...
    
    // Cleanup
    einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    
    return 0;
}
```

### Step 4: Build and Run

```bash
# Build everything (library + your program)
make

# Run your program
./bin/your_program

# Clean up
make clean
```

### Notes for Method 1

- The library builds **both static and shared libraries** by default
- Your program links with the **static library** (`libeinkgfx.a`)
- The `einkgfx` target ensures the library is built before your program
- Use `git submodule update` to pull latest changes

---

## Method 2: Git Submodule + CMake

### Step 1: Add as a Git Submodule (same as Method 1)

```bash
git submodule add <repository-url> external/eink-gfx-lib
git submodule update --init --recursive
```

### Step 2: Update Your CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.15)
project(your-project-name)

# Enable C++11 standard (eink-gfx-lib is C, but this sets a baseline)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Add the eink-gfx-lib subdirectory
# This will build the library as part of your project
add_subdirectory(external/eink-gfx-lib)

# Your executable
add_executable(your_program
    src/main.c
    src/other.c
)

# Link with the static library and math library
target_link_libraries(your_program PRIVATE einkgfx_static m)

# Include directories
target_include_directories(your_program PRIVATE external/eink-gfx-lib/src)

# Optional: Enable warnings
target_compile_options(your_program PRIVATE -Wall -Wextra)
```

### Step 3: Your Code (same as Method 1)

```c
#include "einkgfx.h"

int main() {
    // Use the library...
}
```

### Step 4: Build and Run

```bash
# Create build directory
mkdir build && cd build

# Configure and build
cmake .. && make

# Run your program
./your_program

# Clean
rm -rf build
```

### Notes for Method 2

- The CMakeLists.txt in eink-gfx-lib creates both `einkgfx` (shared) and `einkgfx_static` (static) targets
- We link with `einkgfx_static` for embedded projects
- The `add_subdirectory` call handles all the library's dependencies

---

## Method 3: Clone + Manual Build (No Submodule)

### Step 1: Clone the Library

```bash
# In your project root:
mkdir -p external
git clone <repository-url> external/eink-gfx-lib
```

### Step 2: Same as Method 1

Use the same Makefile from **Method 1**. The only difference is you'll need to manually update the library instead of using `git submodule update`.

### Build and Run (same as Method 1)

```bash
make        # Builds library, then your program
make clean  # Cleans both
```

---

## Project Structure Examples

### With Git Submodule

```
your-project/
├── src/
│   ├── main.c
│   └── other.c
├── Makefile               # Your project's makefile
├── CMakeLists.txt         # Your project's CMake (optional)
└── external/
    └── eink-gfx-lib/      # Git submodule
        ├── src/
        │   ├── einkgfx.c
        │   ├── einkgfx.h
        │   └── ...
        ├── makefile
        └── ...
```

### Without Git Submodule

```
your-project/
├── src/
│   ├── main.c
│   └── other.c
├── Makefile
└── external/
    └── eink-gfx-lib/      # Cloned repository
        ├── src/
        │   └── ...
        └── makefile
```

---

## Key Configuration Points

### Include Path

Always include the `src` directory of eink-gfx-lib:

```makefile
INCLUDES := -Iexternal/eink-gfx-lib/src
```

Or in CMake:
```cmake
target_include_directories(your_program PRIVATE external/eink-gfx-lib/src)
```

### Linking

Link with the static library and math library:

```makefile
LDFLAGS := -Lexternal/eink-gfx-lib/build -leinkgfx -lm
```

Or in CMake:
```cmake
target_link_libraries(your_program PRIVATE einkgfx_static m)
```

### Build Order

Ensure eink-gfx-lib is built **before** your program:

```makefile
your_program: einkgfx
```

---

## Common Issues and Solutions

### Issue: "Library not found"

**Cause:** The library wasn't built, or the path is wrong.

**Solution:** 
```bash
# Verify the library exists
ls external/eink-gfx-lib/build/libeinkgfx.a

# Make sure you're building the library first
make einkgfx
make your_program
```

### Issue: "Header file not found"

**Cause:** Missing include path.

**Solution:** Add `-Iexternal/eink-gfx-lib/src` to your compiler flags.

### Issue: Git submodule not updating

**Solution:**
```bash
# Pull latest changes in submodule
git submodule update --remote

# Or for all submodules recursively
git pull --recurse-submodules
git submodule update --recursive
```

### Issue: Linker errors with undefined symbols

**Cause:** Not linking with the math library or not using the correct library name.

**Solution:** Make sure you have `-lm` in your linker flags.

---

## Updating the Library

### With Git Submodule

```bash
# Update to latest commit in submodule
cd external/eink-gfx-lib
git pull origin main
cd ../..
git add external/eink-gfx-lib
git commit -m "Update eink-gfx-lib submodule"

# Or in one command
git submodule update --remote external/eink-gfx-lib
```

### Without Git Submodule

```bash
cd external/eink-gfx-lib
git pull origin main
cd ../..
```

---

## Best Practices

1. **Use static library** for embedded projects (no shared library dependencies)
2. **Pin to a specific version** (tag or commit) in your submodule for reproducibility
3. **Clean build artifacts** before commits (add `build/` to your `.gitignore`)
4. **Document the dependency** in your README.md:
   ```markdown
   ## Dependencies
   
   - eink-gfx-lib (included as git submodule)
   ```
5. **Consider CI integration**: Add a step to update submodules in your CI pipeline

---

## Example: Complete Minimal Project

Here's a complete minimal example for a project using eink-gfx-lib:

### Directory Structure
```
my-eink-app/
├── src/
│   └── main.c
├── Makefile
└── external/
    └── eink-gfx-lib/  (git submodule)
```

### src/main.c
```c
#include <stdio.h>
#include "einkgfx.h"

int main() {
    Canvas *canvas;
    Viewport *viewport;
    UIScreen screen;
    
    // Create pipeline
    if (!einkgfx_pipeline_create(&canvas, &viewport, &screen, 800, 600)) {
        fprintf(stderr, "Error: Failed to create pipeline\n");
        return 1;
    }
    
    // Clear to black
    canvas_clear(canvas, 0);
    
    // Draw something
    // (Add your drawing code here)
    
    // Cleanup
    einkgfx_pipeline_destroy(&canvas, &viewport, &screen);
    
    printf("Done!\n");
    return 0;
}
```

### Makefile
```makefile
EINKGFX_DIR := external/eink-gfx-lib

.PHONY: einkgfx
einkgfx:
	cd $(EINKGFX_DIR) && make

PROGRAM := my-eink-app
SRCS := $(wildcard src/*.c)

INCLUDES := -I$(EINKGFX_DIR)/src
LDFLAGS := -L$(EINKGFX_DIR)/build -leinkgfx -lm

$(PROGRAM): $(SRCS) $(EINKGFX_DIR)/build/libeinkgfx.a
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@ $(LDFLAGS)

all: einkgfx $(PROGRAM)

clean:
	rm -f $(PROGRAM)
	cd $(EINKGFX_DIR) && make clean

.PHONY: all clean
```

### Commands
```bash
# Build
make

# Run
./my-eink-app

# Clean
make clean
```

---

## Troubleshooting

### "No such file or directory" when including headers

**Check:** The include path is correct and the submodule was initialized.

```bash
# Verify submodule is initialized
ls external/eink-gfx-lib/src/einkgfx.h

# If not, initialize submodules
git submodule update --init
```

### "Library not found: -leinkgfx"

**Check:** The library was built and is in the expected location.

```bash
# Verify library exists
ls external/eink-gfx-lib/build/libeinkgfx.a

# If not, build the library
cd external/eink-gfx-lib && make
```

### "Undefined reference" errors

**Check:** You're linking with the correct library and have all dependencies.

- Make sure you have `-lm` (math library) in your linker flags
- Make sure the library was built with the same compiler flags
- Make sure you're linking with the static library: `-leinkgfx`

---

## Conclusion

The simplest approach is **Method 1 (Git Submodule + Makefile)**. It provides:

- ✅ Version-controlled dependency
- ✅ Easy updates
- ✅ Clean build integration
- ✅ Works with existing Makefile projects

Use **Method 2 (Git Submodule + CMake)** if your project already uses CMake.

Both methods ensure that **eink-gfx-lib** is built as a **static library** and properly linked with your project.
