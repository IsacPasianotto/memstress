cmake_minimum_required(VERSION 3.10)
# --- Detect OS to force gcc and avoid Apple Clang ---
if(APPLE)
    set(CMAKE_C_COMPILER gcc-15)
endif()

project(memstress C)

set(CMAKE_C_STANDARD 23)

# --- Sources
#file(GLOB SRC "src/*.c")
# --- auto-edited by c-lion, main
set(MAIN_SRC main.c
        include/utils.h
        src/cli_interface.c
        include/cli_interface.h
        src/count_mem_bytes.c
        include/count_mem_bytes.h
        src/log_to_file.c
        include/log_to_file.h
        src/bw_evaluation.c
        include/bw_evaluation.h
        src/hold_memory_constant_pattern.c
        include/hold_memory_constant_pattern.h
        src/hold_memory_bitflip.c
        include/hold_memory_bitflip.h
        src/hold_memory_random_pattern.c
        include/hold_memory_random_pattern.h
        src/allocate_and_do_nothing.c
        include/allocate_and_do_nothing.h)

# ---- Target
add_executable(memstress ${MAIN_SRC} ${SRC})

# --- Compiler flags
if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_options(memstress PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -fopenmp
            -O3
            -Ofast
            -ffast-math
            -march=native
            -ftree-vectorize
            -funroll-loops
    )
else()
    message(FATAL_ERROR "Unsupported compiler: ${CMAKE_C_COMPILER_ID}. Please use GCC.")
endif()

# -- linux-only flags
if(UNIX AND NOT APPLE)
    target_compile_options(memstress PRIVATE -mcmodel=medium)
endif()

# ---- Include directories
# Include directory
target_include_directories(memstress PRIVATE include)

# OpenMP linking
find_package(OpenMP REQUIRED)
target_link_libraries(memstress PRIVATE OpenMP::OpenMP_C)

# --- Release-specific flags
target_compile_definitions(memstress PRIVATE
        $<$<CONFIG:Debug>:DEBUG>  # add -DDEBUG in Debug mode
)