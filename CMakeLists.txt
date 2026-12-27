cmake_minimum_required(VERSION 3.12)

project(bumprev C)

add_executable(bumprev
    bumprev.c
    duplicate_string.c
    ends_with.c
    replace_all.c
    build_path.c
    trim_whitespace.c
    normalize_magnitude.c
    parse_decimal.c
    increment_decimal.c
    read_revision.c
    write_text_file.c
    write_c_header.c
    write_asm_include.c
)

set_target_properties(bumprev PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(bumprev PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
elseif(MSVC)
    target_compile_options(bumprev PRIVATE /W4)
endif()

enable_testing()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(
    NAME bumprev_compatibility
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_bumprev.py $<TARGET_FILE:bumprev>
)
