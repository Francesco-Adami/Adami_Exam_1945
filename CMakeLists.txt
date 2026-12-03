cmake_minimum_required(VERSION 3.16)
project(exam_1945 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# --- aiv-collections ---
add_library(aiv_collections STATIC
    external/aiv-collections/src/aiv_vector.c
    external/aiv-collections/src/aiv_list.c
    external/aiv-collections/src/aiv_dictionary.c
)
target_include_directories(aiv_collections PUBLIC
    ${CMAKE_SOURCE_DIR}/external/aiv-collections/include
)

# --- Main Game Executable ---
add_executable(exam_1945
    src/main.c
)

target_include_directories(exam_1945 PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/raylib/include
)

target_link_libraries(exam_1945 PRIVATE
    aiv_collections
    ${CMAKE_SOURCE_DIR}/external/raylib/lib/raylibdll.lib
)

# Copy raylib.dll and assets next to the executable after build
add_custom_command(TARGET exam_1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/external/raylib/lib/raylib.dll"
        "$<TARGET_FILE_DIR:exam_1945>"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:exam_1945>/assets"
)

# --- Unit Tests ---
enable_testing()

add_executable(exam_1945_tests
    tests/main_test.c
)

target_include_directories(exam_1945_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/external/aiv-unit/include
)

target_link_libraries(exam_1945_tests PRIVATE
    aiv_collections
)

add_test(NAME exam_1945_tests COMMAND exam_1945_tests)
