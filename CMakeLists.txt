cmake_minimum_required(VERSION 3.15)

project(eink-gfx-lib
    VERSION 0.0.0
    DESCRIPTION "E-Ink Graphics Library"
    LANGUAGES C)

# Options
option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(BUILD_STATIC_LIB "Build static library" ON)
option(BUILD_TESTS "Build tests" ON)
option(BUILD_EXAMPLES "Build examples" ON)
option(ENABLE_COVERAGE "Enable coverage reporting" OFF)
option(ENABLE_WERROR "Treat warnings as errors" ON)

# Compiler flags
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Set warnings
if(ENABLE_WERROR)
    add_compile_options(-Wall -Wextra -Werror -Wstrict-prototypes -Wshadow -Wpointer-arith -fstack-protector-strong)
else()
    add_compile_options(-Wall -Wextra -Wstrict-prototypes -Wshadow -Wpointer-arith -fstack-protector-strong)
endif()

# Position Independent Code for shared libraries
add_compile_options(-fPIC)

# Coverage flags
if(ENABLE_COVERAGE)
    add_compile_options(--coverage)
    add_link_options(--coverage)
endif()

# Include directories
include_directories(src)

# Collect all library source files
file(GLOB_RECURSE LIB_SOURCES "src/*.c")

# Create the library
if(BUILD_SHARED_LIBS)
    add_library(einkgfx SHARED ${LIB_SOURCES})
    set_target_properties(einkgfx PROPERTIES
        VERSION ${PROJECT_VERSION}
        SOVERSION ${PROJECT_VERSION_MAJOR}
        PUBLIC_HEADER "src/einkgfx.h;src/canvas/canvas.h;src/viewport/viewport.h;src/data/data_source.h;src/display/display.h;src/ui/ui_element.h;src/ui/ui_factory.h;src/ui/ui_screen.h;src/core/types.h"
    )
endif()

if(BUILD_STATIC_LIB)
    add_library(einkgfx_static STATIC ${LIB_SOURCES})
    set_target_properties(einkgfx_static PROPERTIES
        OUTPUT_NAME einkgfx
    )
endif()

# Link math library (needed for some functions)
target_link_libraries(einkgfx m)
target_link_libraries(einkgfx_static m)

# Tests
if(BUILD_TESTS)
    enable_testing()
    
    # Collect all test source files
    file(GLOB_RECURSE TEST_SOURCES "test/*.c")
    
    # Separate harness from other tests
    list(REMOVE_ITEM TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/test/harness.c")
    
    # Build harness as a separate object library
    add_library(test_harness OBJECT ${CMAKE_CURRENT_SOURCE_DIR}/test/harness.c)
    target_include_directories(test_harness PRIVATE test)
    if(BUILD_SHARED_LIBS)
        target_link_libraries(test_harness PRIVATE einkgfx)
    else()
        target_link_libraries(test_harness PRIVATE einkgfx_static)
    endif()
    
    # Create a test executable for each test file
    foreach(TEST_SOURCE ${TEST_SOURCES})
        get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
        get_filename_component(TEST_DIR ${TEST_SOURCE} DIRECTORY)
        
        # Create unique executable name (replace / with _)
        string(REPLACE "/" "_" TEST_EXE ${TEST_NAME})
        
        add_executable(${TEST_EXE} ${TEST_SOURCE} $<TARGET_OBJECTS:test_harness>)
        
        # Get the directory relative to test/
        string(REPLACE "test/" "" REL_DIR ${TEST_DIR})
        
        # All test executables need access to test/ directory for harness.h and subdirectories
        target_include_directories(${TEST_EXE} PRIVATE test)
        
        if(REL_DIR)
            target_include_directories(${TEST_EXE} PRIVATE test/${REL_DIR})
        endif()
        
        if(BUILD_SHARED_LIBS)
            target_link_libraries(${TEST_EXE} einkgfx m)
        else()
            target_link_libraries(${TEST_EXE} einkgfx_static m)
        endif()
        
        # Add test
        add_test(NAME ${TEST_EXE} COMMAND ${TEST_EXE})
    endforeach()
endif()

# Examples
if(BUILD_EXAMPLES)
    file(GLOB EXAMPLE_SOURCES "examples/*.c")
    
    foreach(EXAMPLE_SOURCE ${EXAMPLE_SOURCES})
        get_filename_component(EXAMPLE_NAME ${EXAMPLE_SOURCE} NAME_WE)
        
        add_executable(${EXAMPLE_NAME} ${EXAMPLE_SOURCE})
        target_include_directories(${EXAMPLE_NAME} PRIVATE src)
        
        if(BUILD_SHARED_LIBS)
            target_link_libraries(${EXAMPLE_NAME} einkgfx m)
        else()
            target_link_libraries(${EXAMPLE_NAME} einkgfx_static m)
        endif()
    endforeach()
endif()

# pkg-config file generation
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/einkgfx.pc.in
    ${CMAKE_CURRENT_BINARY_DIR}/einkgfx.pc
    @ONLY
)

# Install targets
install(TARGETS einkgfx einkgfx_static
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    PUBLIC_HEADER DESTINATION include
)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/einkgfx.pc
    DESTINATION lib/pkgconfig
)

# Print summary
message(STATUS "Build configuration:")
message(STATUS "  BUILD_SHARED_LIBS: ${BUILD_SHARED_LIBS}")
message(STATUS "  BUILD_STATIC_LIB: ${BUILD_STATIC_LIB}")
message(STATUS "  BUILD_TESTS: ${BUILD_TESTS}")
message(STATUS "  BUILD_EXAMPLES: ${BUILD_EXAMPLES}")
message(STATUS "  ENABLE_COVERAGE: ${ENABLE_COVERAGE}")
message(STATUS "  ENABLE_WERROR: ${ENABLE_WERROR}")
