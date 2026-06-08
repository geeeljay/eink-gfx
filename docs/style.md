# C Development Standards & Style Guide

**Target Environment:** Embedded Linux (Headless, Production, High-Reliability)

**Toolchain/Runtime:** Cross-Compiled, Musl libc

**Core Philosophy:** Clarity over brevity. Explicit intent over implicit behavior. Defensive design to survive in environments where interactive debugging (like GDB) is impossible or impractical.

---

## 1. Core Philosophy & Compiler Configuration

When a system fails in the field on an embedded Linux device, your only lifelines are log files, post-mortem core dumps, or telemetry. Code must be written to **fail safely, log descriptively, and leave a clear paper trail.**

* **Compiler Flags:** Code must compile cleanly with zero warnings under strict configurations.
* **Optimization:** Do not write "clever" or tightly packed C to help the compiler. Write readable C; let the cross-compiler handle the optimization.

> ### Mandatory Compiler Flags
> 
> 
> All projects must build with at least:
> `-Wall -Wextra -Werror -Wstrict-prototypes -Wshadow -Wpointer-arith -fstack-protector-strong`

---

## 2. Formatting & Layout

Consistency reduces cognitive load. We use a conservative, highly visible layout style.

### 2.1 Braces and Control Blocks

Braces (`{}`) are **mandatory** for all control flow statements (`if`, `else`, `while`, `for`, `do`), even if the body contains only a single line. This eliminates the catastrophic risk of dangling-else bugs or accidental omissions during maintenance.

* Use **4 spaces** per indentation level. No tabs.
* The opening brace should sit on the same line as the control statement. The closing brace sits on its own line at the same indentation level.

```c
/* BAD: Fragile and prone to bugs during rapid field patches */
if (device_ready)
    configure_registers();
    start_telemetry(); // Bug! Runs outside the if-statement


/* GOOD: Explicit, clear boundaries */
if (device_ready) {
    configure_registers();
    start_telemetry();
}

```

### 2.2 Line Length and Wrapping

* Limit lines to **100 characters**.
* When wrapping long function calls, align the broken parameters visually or indent by a double-step (8 spaces).

---

## 3. Data Types & Variable Declarations

Embedded Linux environments span various architectures (ARM32, ARM64, x86_64). Relying on native types like `int` or `long` introduces portability and overflow bugs when cross-compiling.

### 3.1 Explicit Width Types

Always include `<stdint.h>` and `<stdbool.h>`. Never use raw `int`, `short`, or `char` for numerical data where the exact bit width matters.

* Use `size_t` for array indexing, loop counters, and memory sizes.
* Use `ssize_t` for functions that return a size or a negative error code (common in Linux system calls).

| Intent | Type to Use | Avoid | Notes |
| --- | --- | --- | --- |
| 8-bit unsigned integer / Raw byte | `uint8_t` | `unsigned char` | On ARM/embedded Linux, `uint8_t` is typically `#define`d as `unsigned char`; both are equivalent. `unsigned char` is acceptable for raw memory buffers where strict aliasing compliance is needed. |
| 32-bit signed integer | `int32_t` | `int` / `long` | `int` size varies across architectures |
| Status flags | `bool` | `int` (0 or 1) | |
| Buffer length / Memory sizing | `size_t` | `unsigned int` | |

### 3.2 Initialization

Never leave a variable uninitialized on the stack. In a non-interactive debugging environment, uninitialized stack variables cause highly erratic, non-reproducible bugs based on previous function call remnants.

```c
/* BAD: Garbage value if conditional paths fail */
struct sockaddr_in server_addr;
int32_t bytes_read;

/* GOOD: Known baseline state */
struct sockaddr_in server_addr = {0};
int32_t bytes_read = 0;

```

---

## 4. Control Flow & Defensive Programming

### 4.1 Explicit Comparisons

Never rely on implicit boolean evaluation for non-boolean variables (pointers and integers). It obfuscates the structural intent of the condition.

```c
/* BAD: Implicit and ambiguous */
if (!ptr) { ... }
if (bytes_sent) { ... }

/* GOOD: Explicit and unmistakable */
if (ptr == NULL) { ... }
if (bytes_sent > 0) { ... }

/* GOLD STANDARD: yoda speak for impossible accidental assignment */
if (NULL == ptr) { ... }

```

### 4.2 Switch Statements

Every `switch` statement must feature a `default` case. If a state is impossible, the default case must log an error and handle it gracefully. If a fall-through is intentional, it must be explicitly commented with `/* FALLTHROUGH */`.

```c
switch (current_state) {
    case STATE_INIT:
        initialize_hardware();
        /* FALLTHROUGH */
    case STATE_READY:
        process_queue();
        break;
    default:
        log_critical("Unexpected state reached: %d", current_state);
        handle_system_reset();
        break;
}

```

---

## 5. Error Handling & The "Goto Cleanup" Pattern

In embedded Linux, resource leaks (file descriptors, sockets, memory) are fatal because systems run uninterrupted for months. Deeply nested `if` statements written to handle errors often introduce leaks when a developer forgets to clean up a specific branch.

We endorse the **Single Upward Exit (Goto Cleanup)** pattern for functions that acquire resources.

### Guidelines for `goto`:

* `goto` may **only** move downward within the current function to a cleanup block.
* Labels must be descriptively named (e.g., `cleanup_socket:`, `cleanup_file:`).

```c
/* GOOD: Robust resource tracking and clean error propagation */
int32_t read_device_config(const char *filename, uint8_t *out_buffer, size_t buffer_sz) {
    int32_t result = 0;
    FILE *fp = NULL;
    void *temp_meta = NULL;

    if ((filename == NULL) || (out_buffer == NULL) || (buffer_sz == 0)) {
        return -EINVAL; // Return standard Linux error codes
    }

    fp = fopen(filename, "r");
    if (fp == NULL) {
        log_error("Failed to open config file: %s (errno: %d)", filename, errno);
        return -errno;
    }

    temp_meta = malloc(1024);
    if (temp_meta == NULL) {
        log_error("Failed to allocate metadata buffer");
        result = -ENOMEM;
        goto cleanup_file;
    }

    // Perform operations...
    if (fread(temp_meta, 1, 1024, fp) != 1024) {
        log_error("Short read on metadata");
        result = -EIO;
        goto cleanup_memory;
    }

    // Success path
    result = 0;

cleanup_memory:
    free(temp_meta);
    temp_meta = NULL;

cleanup_file:
    if (fp != NULL) {
        fclose(fp);
    }

    return result;
}

```

---

## 6. Memory & String Management

Dynamic memory (`malloc`/`free`) should be heavily restricted or entirely prohibited after the application's initialization phase. If runtime allocation is required, it must follow strict guardrails.

### 6.1 Avoid Variable Length Arrays (VLAs)

Never allocate arrays dynamically on the stack using variables. If the runtime size is unexpectedly large, it will silently blow past the stack boundary, triggering a hard-to-trace segmentation fault.

```c
/* BAD: Danger of stack overflow if runtime_size is large */
void process_data(size_t runtime_size) {
    uint8_t local_buffer[runtime_size]; 
    // ...
}

/* GOOD: Fixed upper bound with explicit runtime validation */
#define MAX_BUFFER_SIZE 4096

void process_data(size_t runtime_size) {
    uint8_t local_buffer[MAX_BUFFER_SIZE] = {0};
    
    if (runtime_size > MAX_BUFFER_SIZE) {
        log_error("Requested size %zu exceeds max buffer", runtime_size);
        return;
    }
    // ...
}

```

### 6.2 Safe String Functions

Never use standard `strcpy`, `strcat`, or `sprintf`. They do not check bounds and are the primary source of buffer overflows.

* Use `snprintf` for string formatting.
* Always explicitly force null-termination if dealing with low-level kernel boundaries or raw socket strings.

```c
/* BAD: Vulnerable to overflow if source is malicious or mutated */
char destination[32];
strcpy(destination, source);

/* GOOD: Bound checked and guaranteed to null-terminate safely */
char destination[32];
size_t written = snprintf(destination, sizeof(destination), "%s", source);
if (written >= sizeof(destination)) {
    log_warn("String was truncated during copy");
}

```

---

## 7. Logging & Diagnostics for Unattended Systems

When live-debugging is unavailable, logs are your only diagnostic window.

### 7.1 Log Metadata Requirements

Every critical log message must contain context. A raw phrase like `"Timeout occurred"` is useless without context.
Logs must include:

* Severity level (`INFO`, `WARN`, `ERROR`, `CRITICAL`)
* Subsystem component name
* Relevant runtime metrics (IDs, descriptor numbers, error codes)

### 7.2 Use Macro Context Wisely

For catastrophic errors, use the compiler's built-in macros (`__FILE__`, `__LINE__`, `__func__`) to output the exact failure locus. Always use `fflush(stderr)` or `fflush(stdout)` immediately after a critical write to ensure data clears the standard library's internal buffers before an impending crash or kernel panic.

```c
#define log_critical(fmt, ...) \
    do { \
        fprintf(stderr, "[CRITICAL] [%s:%d in %s] " fmt "\n", __FILE__, __LINE__, __func__, ##__VA_ARGS__); \
        fflush(stderr); \
    } while(0)

/* Usage */
if (critical_hardware_ptr == NULL) {
    log_critical("Peripheral base pointer unmapped. System cannot proceed.");
    abort();
}

```

---

## 8. Macros and the Preprocessor

Macros are blind text-substitution mechanisms that completely bypass the compiler's type-checking systems. Use them defensively and sparingly.

### 8.1 Parenthesized Arguments

If you must write a macro, enclose every argument—and the macro expression as a whole—in parentheses to prevent operator precedence side effects.

```c
/* BAD: MULTIPLY(1 + 1, 2) evaluates to 1 + 1 * 2 = 3 */
#define MULTIPLY(x, y) x * y

/* GOOD: Safe evaluation order */
#define MULTIPLY(x, y) ((x) * (y))

```

### 8.2 The Do-While Guard

Multi-statement macros must be safely wrapped in a `do { ... } while(0)` block so they expand smoothly inside nested control structures.

```c
/* BAD: Breaks if used inside an if/else block without explicit braces */
#define RESET_DEVICE() \
    clear_registers(); \
    toggle_reset_pin();

/* GOOD: Compiles correctly as a single statement everywhere */
#define RESET_DEVICE() \
    do { \
        clear_registers(); \
        toggle_reset_pin(); \
    } while(0)

```

---

## 9. Musl libc Compatibility & Environment Constraints

Musl libc targets strict POSIX and C standard compliance. It lacks many non-standard GNU shortcuts natively present in glibc. Code built for musl must be clean and highly portable.

### 9.1 Strict Feature Test Macros

Never rely on implicit declarations or GNU-specific header definitions. Define your API compliance targets at the very top of your `.c` files before invoking any system headers.

```c
/* GOOD: Explicitly request POSIX 2008 standards at the top of the implementation file */
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <unistd.h>

```

### 9.2 Avoid GNU-Specific Standard Extensions

Do not use headers or APIs outside the standard POSIX specifications (e.g., `<error.h>`, `strverscmp`, or GNU versions of `strerror_r`).

```c
/* BAD: Non-standard GNU extension; breaks build on musl toolchains */
#include <error.h>
error(1, errno, "Failed to initialize socket");

/* GOOD: Portable POSIX approach */
#include <stdio.h>
#include <string.h>
#include <errno.h>
log_error("Failed to initialize socket: %s", strerror(errno));

```

### 9.3 Thread Stack Size Defensiveness

Musl sets a significantly lower default stack size for threads compared to glibc (glibc can default to 2MB–8MB; musl defaults can be as low as 80KB depending on the architecture).

* Never allocate medium-to-large arrays or buffers on the stack inside thread entry paths.
* If a thread requires dynamic or deep procedural calls, explicitly override and allocate the stack size using `pthread_attr_setstacksize` during creation.

```c
/* GOOD: Guarding against musl's small default thread stacks */
#define WORKER_STACK_SZ (512 * 1024) // 512 KB

pthread_t thread_id;
pthread_attr_t attr;

if (pthread_attr_init(&attr) == 0) {
    if (pthread_attr_setstacksize(&attr, WORKER_STACK_SZ) == 0) {
        pthread_create(&thread_id, &attr, worker_routine, NULL);
    }
    pthread_attr_destroy(&attr);
}

```

---

## 10. Cross-Compilation & Architecture Portability

When building on an x86_64 host system to target an embedded architecture (such as an ARM Core), minor assumptions about alignment, structure layout, and byte order will break your software completely.

### 10.1 Explicit Structure Alignment and Packing

Compilers insert architecture-dependent padding bytes inside structures to keep fields aligned with native CPU word boundaries. Never write a raw struct directly to a file descriptor, network socket, or flash partition without forcing structural layout configuration.

* Use explicit structure layout or explicit padding variables to align boundaries.
* Use `__attribute__((packed))` for hardware-bound or over-the-wire structures.

```c
/* BAD: Layout depends entirely on the compiler and host vs target architecture */
struct telemetry_packet {
    uint8_t status;
    uint32_t uptime; 
};

/* GOOD: Packed structure ensuring predictable layout across architectures */
struct __attribute__((packed)) telemetry_packet {
    uint8_t status;
    uint8_t reserved[3]; // Explicit padding to keep 32-bit boundary aligned
    uint32_t uptime;
};

```

### 10.2 Avoid Bitfields for Hardware and Wire Formats

The implementation of bitfields (e.g., `uint8_t flag : 1;`) is highly compiler-defined and changes byte ordering depending on endianness. Never use them to map register maps or communication frames. Instead, rely on explicit bitwise masks.

```c
/* BAD: Brittle, ordering relies completely on compiler layout choices */
struct control_reg {
    uint8_t enable : 1;
    uint8_t mode   : 3;
    uint8_t clear  : 4;
};

/* GOOD: Unambiguous, deterministic bit manipulating across all architectures */
#define REG_ENABLE_MASK (1U << 0)
#define REG_MODE_MASK   (7U << 1)
#define REG_CLEAR_MASK  (15U << 4)

void set_device_mode(uint8_t *reg, uint8_t mode) {
    if (reg != NULL) {
        *reg &= ~REG_MODE_MASK; // Clear current mode bits
        *reg |= ((mode << 1) & REG_MODE_MASK); // Set new mode bits safely
    }
}

```

### 10.3 Architecture-Agnostic Endianness Handling

Never assume your cross-compiled target uses the same byte-ordering scheme as your build host. When processing integers longer than a single byte from a network packet or peripheral stream, pass them through explicit conversion wrappers.

* Use standard network-to-host macros (`ntohl`, `htonl`) or explicit bit-shifting options.

```c
/* GOOD: Ensuring proper endianness transition from raw network/bus frames */
uint32_t parse_incoming_be32(const uint8_t *buffer) {
    if (buffer == NULL) {
        return 0;
    }
    // Shift bytes explicitly to enforce Big-Endian decoding regardless of CPU native layout
    return ((uint32_t)buffer[0] << 24) |
           ((uint32_t)buffer[1] << 16) |
           ((uint32_t)buffer[2] << 8)  |
           ((uint32_t)buffer[3]);
}

```

---

## 11. Code Layout: Traditional Split vs. Header-Only (STB)

For application code, maintaining clean translation boundaries is mandatory for field diagnostics and fast incremental cross-compilation.

### 11.1 Mandatory Traditional Split for Application Logic

All system abstractions, device drivers, and business logic written for this platform **must** split public definitions into a header (`.h`) file and implementation details into a source (`.c`) file.

* **The Diagnostic Reason:** Post-mortem diagnostic mechanisms (like core dumps) read standard library symbols. If an error occurs in a monolithic header-only file, the stack trace points to an unhelpful line index in a file containing thousands of lines of mixed code, rather than an isolated implementation file.
* **The Compilation Reason:** Header-only files slow down cross-compiling environments by bypassing incremental compile gains managed by tools like `ccache`.

```c
/* --- BAD: STB-style for internal core application components --- */
/* telemetry.h */
#ifndef TELEMETRY_H
#define TELEMETRY_H
void send_ping(void);
#ifdef TELEMETRY_IMPLEMENTATION
void send_ping(void) {
    // Hidden implementation blocks pollute the compiler namespace globally
    write(sys_fd, "PING", 4);
}
#endif
#endif

```

```c
/* --- GOOD: Traditional Clean Physical Separation --- */
/* telemetry.h */
#ifndef TELEMETRY_H
#define TELEMETRY_H
#include <stdint.h>
void send_ping(int32_t target_fd); // The public interface remains a clean contract
#endif

/* telemetry.c */
#define _POSIX_C_SOURCE 200809L
#include "telemetry.h"
#include <unistd.h>

void send_ping(int32_t target_fd) {
    if (target_fd >= 0) {
        (void)write(target_fd, "PING", 4);
    }
}

```

### 11.2 STB Restriction Exception

Single-header utility formats are permitted **only** when importing stable, frozen third-party dependencies (such as minimal JSON string utilities or stand-alone cryptographic primitives) that are totally decoupled from host hardware interactions.

---

## 12. Object-Oriented C: The Context / Instance Pattern

To enforce encapsulation, track state transitions cleanly, and avoid catastrophic global variables, modules should follow the Context/Instance pattern.

### 12.1 The Context Pointer Standard

A component tracking state must pack its variables into a single unified context structure. Any function executing a component-level action (**Verb-Noun**) must accept a pointer to this context instance as its very first argument, conventionally named `self` or `ctx`.

* This guarantees code is multi-instantiable and thread-safe.
* Packing state inside a contiguous structure makes it trivial to serialize or evaluate inside a field memory log during system faults.

```c
/* GOOD: Encapsulated object-like design pattern */
typedef struct {
    int32_t device_fd;
    uint32_t total_packets;
    bool is_active;
} GpsDriver;

int32_t gps_driver_init(GpsDriver *self, const char *device_path) {
    if ((self == NULL) || (device_path == NULL)) {
        return -EINVAL; // Strict input checking pays the NULL pointer validation tax
    }
    
    self->device_fd = open(device_path, O_RDWR | O_CLOEXEC);
    if (self->device_fd < 0) {
        return -errno;
    }
    self->total_packets = 0;
    self->is_active = true;
    return 0;
}

```

### 12.2 The Leaf-Node Exception

Do not pass the context structure to tiny helper operations, algorithmic loops, or data transformation steps located at the leaves of your call tree.

* Extract parameters from the context at the higher boundary level and pass them as explicit primitive values.
* This eliminates unnecessary `NULL` pointer checks, optimizes ARM register utilization, avoids data cache chasing, and creates **pure, deterministic** utilities that are easy to host-test.

```c
/* BAD: Over-passing context to a simple math helper forces pointer chasing */
int32_t calculate_checksum_bad(GpsDriver *self, uint8_t *payload, size_t len) {
    if (self == NULL) return -1; // Unnecessary validation burden
    // The calculation logic doesn't care about self->device_fd or self->is_active!
    return logic;
}

/* GOOD: Leaf-node drop-down pattern */
uint32_t gps_calculate_crc8(const uint8_t *payload, size_t len) {
    // Pure function: treats boundaries explicitly, zero dependencies on context layouts
    if ((payload == NULL) || (len == 0)) {
        return 0;
    }
    uint32_t crc = 0xFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= payload[i];
    }
    return crc;
}

/* Parent coordinator links them seamlessly */
void gps_process_incoming(GpsDriver *self, uint8_t *frame, size_t frame_len) {
    if ((self == NULL) || (frame == NULL)) {
        return;
    }
    // Context properties are extracted to execute the leaf-node calculation smoothly
    uint32_t calc_crc = gps_calculate_crc8(frame, frame_len);
    self->total_packets++;
}

```

---

## 13. Project Root & Subsystem Directory Architecture

To match the object-oriented component mindset and maintain directory safety across cross-compilation environments, projects must align behind a co-located subsystem architecture.

### 13.1 Co-Located Subsystem Directories

Source subfolders must represent self-contained namespaces (components). The interface (`.h`), private implementation (`.c`), and any localized internal definitions (`_private.h`) must live side-by-side inside the exact same subdirectory.

* This layout treats a folder as an explicit package boundary, reinforcing structural cohesion.
* It completely isolates component management: dropping, rewriting, or auditing a subsystem is constrained to a single, localized folder path.

```text
Project Absolute Root
├── docs/                      # Architectural and system documentation
├── test/                      # Test suites matching the /src directory architecture
│   ├── test_gps.c
│   └── test_telemetry.c
└── src/                       # Application code root
    ├── main.c                 # Top-level application runner and orchestrator
    ├── telemetry/             # Telemetry subsystem component namespace
    │   ├── telemetry.c
    │   └── telemetry.h
    └── gps/                   # GPS subsystem component namespace
        ├── gps.c
        ├── gps.h
        └── gps_private.h      # Optional: hidden types invisible outside this folder

```

### 13.2 Inclusive Include Directive Standard

To avoid name collisions, ensure cross-compiler flexibility, and clarify module dependency bounds, directories must **never** be globally flattened via multiple split `-I` flags.

* Pass exactly one include path option to the toolchain: **`-Isrc`** (relative to the project workspace root).
* Every internal file invocation must explicitly include its subdirectory namespace inside the quote block.

```c
/* --- BAD: Ambiguous reference; relies on fragile toolchain resolution ordering --- */
#include "gps.h"
#include "utils.h" // Dangerous: Which 'utils.h' across the project is this loading?

/* --- GOOD: Explicit structural path namespaces --- */
#include "gps/gps.h"
#include "telemetry/telemetry.h"

```

This forces structural identity directly into the code semantics. It prevents namespace pollution and guarantees that internal files with identical names (e.g., a generic `utils.h` or `config.h` inside separate subfolders) can never collide at compile time.
