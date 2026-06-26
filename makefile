LIB_NAME  = einkgfx
VERSION  ?= 0.0.0-DEV
MAJOR     = $(word 1, $(subst ., ,$(VERSION)))

SRC_DIR   = src
TEST_DIR  = test
BUILD_DIR = build
PREFIX   ?= /usr/local

CC       ?= gcc
CFLAGS   ?= -Wall -Wextra -O2
CFLAGS   += -Werror -Wstrict-prototypes -Wshadow -Wpointer-arith -fstack-protector-strong
CFLAGS   += -fPIC -I$(SRC_DIR) -DVERSION='"$(VERSION)"'

# Output library paths
STATIC_LIB      = $(BUILD_DIR)/lib$(LIB_NAME).a
SHARED_LIB_REAL = lib$(LIB_NAME).so.$(VERSION)
SHARED_LIB_SO   = lib$(LIB_NAME).so.$(MAJOR)
SHARED_LIB_LINK = lib$(LIB_NAME).so

# NEW: Path for the generated pkg-config file
PC_FILE         = $(BUILD_DIR)/$(LIB_NAME).pc

# Gather source files (both top-level and subsystem nested files)
SRCS = $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/*/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/$(SRC_DIR)/%.o, $(SRCS))

# Demo/sample targets
EXAMPLES_DIR = examples
DEMO_SRC = $(wildcard $(EXAMPLES_DIR)/*.c)
DEMO_BIN = $(patsubst $(EXAMPLES_DIR)/%.c, $(BUILD_DIR)/$(EXAMPLES_DIR)/%, $(DEMO_SRC))

.PHONY: all clean install uninstall test demo coverage run-tests

# Default target builds libraries and generating the pkg-config file
all: $(STATIC_LIB) $(BUILD_DIR)/$(SHARED_LIB_REAL) $(PC_FILE)

# Build Static Library
$(STATIC_LIB): $(OBJS)
	@mkdir -p $(@D)
	ar rcs $@ $^

# Build Shared Library + Local Symlinks
$(BUILD_DIR)/$(SHARED_LIB_REAL): $(OBJS)
	@mkdir -p $(@D)
	$(CC) -shared -Wl,-soname,$(SHARED_LIB_SO) -o $@ $^
	ln -sf $(SHARED_LIB_REAL) $(BUILD_DIR)/$(SHARED_LIB_SO)
	ln -sf $(SHARED_LIB_SO) $(BUILD_DIR)/$(SHARED_LIB_LINK)

# NEW: Rule to dynamically generate the pkg-config (.pc) file
# Single quotes and $$ are used to ensure literal strings like ${prefix} pass cleanly into the file
$(PC_FILE):
	@mkdir -p $(@D)
	@echo "Generating $@..."
	@echo 'prefix=$(PREFIX)' > $@
	@echo 'exec_prefix=$${prefix}' >> $@
	@echo 'libdir=$${exec_prefix}/lib' >> $@
	@echo 'includedir=$${prefix}/include' >> $@
	@echo '' >> $@
	@echo 'Name: $(LIB_NAME)' >> $@
	@echo 'Description: Umbrella E-Ink Graphics Library' >> $@
	@echo 'Version: $(VERSION)' >> $@
	@echo 'Libs: -L$${libdir} -l$(LIB_NAME)' >> $@
	@echo 'Cflags: -I$${includedir}' >> $@

# Build Demo Executable
demo: $(DEMO_BIN)

$(DEMO_BIN): $(BUILD_DIR)/$(EXAMPLES_DIR)/%: $(EXAMPLES_DIR)/%.c $(STATIC_LIB)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(SRC_DIR) $< $(STATIC_LIB) -o $@ -lm

# Pattern rule for object files
$(BUILD_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
	rm -rf coverage_report
	rm -f coverage.info
	rm -f coverage.info.clean
	rm -f output.pgm

# Coverage target
.PHONY: coverage
coverage:
	@echo "Building with coverage flags..."
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) --coverage" LDFLAGS="--coverage" all test
	@echo "Generating coverage report..."
	lcov --capture --directory . --output-file coverage.info
	lcov --remove coverage.info '/usr/*' '*/test/*' --output-file coverage.info.clean
	genhtml coverage.info.clean --output-directory coverage_report
	@echo "Coverage report generated in coverage_report/index.html"

# Run all tests
run-tests: test
	@echo "Running all tests..."
	@for runner in $(TEST_RUNNERS); do \
		test_name=$$(echo $$runner | sed 's/^run-//'); \
		echo "Running $$test_name..."; \
		./build/test/$$test_name || exit 1; \
	done
	@echo "All tests passed!"

# --- On-Demand Testing Framework ---
ifneq ($(filter test% run-%,$(MAKECMDGOALS)),)

# Gather all test source files (subdirectories and top-level)
TEST_SRCS     = $(wildcard $(TEST_DIR)/*.c) $(wildcard $(TEST_DIR)/*/*.c)
HARNESS_SRCS  = $(wildcard $(TEST_DIR)/harness.c)
HARNESS_OBJ   = $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/$(TEST_DIR)/%.o, $(HARNESS_SRCS))
TEST_RUNNERS  = $(addprefix run-, $(patsubst $(TEST_DIR)/%.c, %, $(filter-out $(HARNESS_SRCS), $(TEST_SRCS))))

.PHONY: $(TEST_RUNNERS)

test: $(TEST_RUNNERS)

.SECONDEXPANSION:
test-%: $$(filter run-$$*/%, $$(TEST_RUNNERS))
	@echo "✓ All tests for subsystem '$*' completed successfully."

$(TEST_RUNNERS): run-%: $(BUILD_DIR)/$(TEST_DIR)/%
	@echo "----------------------------------------"
	@echo " Running test: $*"
	@echo "----------------------------------------"
	@$<

# Compile harness separately (without -Werror to avoid unused-function warnings)
HARNESS_CFLAGS = $(filter-out -Werror,$(CFLAGS))

$(BUILD_DIR)/$(TEST_DIR)/harness.o: $(TEST_DIR)/harness.c
	@mkdir -p $(@D)
	$(CC) $(HARNESS_CFLAGS) -I$(TEST_DIR) -c $< -o $@

# Compile test files with harness support
$(BUILD_DIR)/$(TEST_DIR)/%: $(TEST_DIR)/%.c $(OBJS) $(HARNESS_OBJ)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(dir $<) -I$(TEST_DIR) $< $(OBJS) $(HARNESS_OBJ) -o $@ $(LDFLAGS)

endif

# --- Installation & Uninstallation ---
install: all
	@echo "Installing library v$(VERSION) to $(PREFIX)..."
	install -d $(PREFIX)/lib
	install -d $(PREFIX)/include
	install -d $(PREFIX)/lib/pkgconfig

	# Install binaries & create system-level symlinks
	install -m 644 $(STATIC_LIB) $(PREFIX)/lib/
	install -m 755 $(BUILD_DIR)/$(SHARED_LIB_REAL) $(PREFIX)/lib/
	ln -sf $(SHARED_LIB_REAL) $(PREFIX)/lib/$(SHARED_LIB_SO)
	ln -sf $(SHARED_LIB_SO) $(PREFIX)/lib/$(SHARED_LIB_LINK)

	# Expose master public header file
	install -m 644 $(SRC_DIR)/$(LIB_NAME).h $(PREFIX)/include/

	# NEW: Install the pkg-config file
	install -m 644 $(PC_FILE) $(PREFIX)/lib/pkgconfig/

uninstall:
	@echo "Removing library from $(PREFIX)..."
	rm -f $(PREFIX)/lib/lib$(LIB_NAME).a
	rm -f $(PREFIX)/lib/lib$(LIB_NAME).so*
	rm -f $(PREFIX)/include/$(LIB_NAME).h
	rm -f $(PREFIX)/lib/pkgconfig/$(LIB_NAME).pc

# Static analysis with cppcheck
.PHONY: check
check:
	@echo "Running static analysis with cppcheck..."
	@if command -v cppcheck &>/dev/null; then \
		cppcheck --enable=all --inconclusive \
			--suppress=missingIncludeSystem \
			--suppress=unusedFunction \
			--suppress=unsignedLessThanZero \
			--suppress=missingInclude \
			--suppress=staticFunction \
			--suppress=constParameterPointer \
			--suppress=constParameter \
			--suppress=constVariable \
			--suppress=variableScope \
			--suppress=arrayIndexThenCheck \
			--suppress=knownConditionTrueFalse \
			--suppress=unreadVariable \
			--suppress=redundantPointerOp \
			--suppress=oppositeInnerCondition \
			--suppress=invalidPrintfArgType_sint \
			--suppress=funcArgNamesDifferent \
			--suppress=unmatchedSuppression \
			--suppress=checkersReport \
			-I src -I test src/ test/ examples/ 2>&1 | grep -v "Limiting analysis of branches\|Unmatched suppression\|Active checkers"; \
	else \
		echo "cppcheck not installed. Install with: sudo apt-get install cppcheck"; \
		exit 1; \
	fi

# Code style check with clang-format
.PHONY: format-check
format-check:
	@echo "Checking code style with clang-format..."
	@if command -v clang-format &>/dev/null; then \
		find src/ test/ examples/ \( -name '*.c' -o -name '*.h' \) -exec clang-format --dry-run --Werror {} +; \
	else \
		echo "clang-format not installed. Install with: sudo apt-get install clang-format"; \
		exit 1; \
	fi

# Apply code formatting
.PHONY: format
format:
	@echo "Formatting code with clang-format..."
	@if command -v clang-format &>/dev/null; then \
		find src/ test/ examples/ -name '*.c' -o -name '*.h' | xargs clang-format -i; \
		echo "Code formatted."; \
	else \
		echo "clang-format not installed. Install with: sudo apt-get install clang-format"; \
		exit 1; \
	fi

# Generate API documentation with Doxygen
.PHONY: doxygen
doxygen:
	@echo "Generating API documentation with Doxygen..."
	@if command -v doxygen &>/dev/null; then \
		doxygen Doxyfile; \
		echo "Documentation generated in docs/doxygen/html/index.html"; \
	else \
		echo "Doxygen not installed. Install with: sudo apt-get install doxygen"; \
		exit 1; \
	fi

# Build and run benchmarks
.PHONY: benchmarks
benchmarks:
	@echo "Building and running benchmarks..."
	@cd benchmarks && $(MAKE) run
