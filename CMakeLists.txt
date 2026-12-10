cmake_minimum_required(VERSION 3.16)

project(exam_1945 LANGUAGES C)

# ==============================================================================
# Build Options & C Standard
# ==============================================================================
# C11 enables C99 designated initializers on both Clang/GCC and MSVC (/std:c11).
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(BUILD_TESTS "Build unit tests with aiv-unit" ON)

# ==============================================================================
# Compiler Warnings Helper (applied only to project targets, not external libs)
# ==============================================================================
function(apply_project_warnings target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /wd4100)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra)
    endif()
endfunction()

# ==============================================================================
# External Libraries
# ==============================================================================

# 1. aiv-collections (auto-discovers all .c files in external/aiv-collections/src)
file(GLOB_RECURSE AIV_COLLECTIONS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/external/aiv-collections/src/*.c"
)

add_library(aiv_collections STATIC ${AIV_COLLECTIONS_SOURCES})
target_include_directories(aiv_collections PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/aiv-collections/include"
)

# 2. Raylib (precompiled shared library)
set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/raylib")
set(RAYLIB_DLL "${RAYLIB_DIR}/lib/raylib.dll")

add_library(raylib SHARED IMPORTED)
set_target_properties(raylib PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_DIR}/include"
    IMPORTED_IMPLIB               "${RAYLIB_DIR}/lib/raylibdll.lib"
    IMPORTED_LOCATION             "${RAYLIB_DLL}"
)

# 3. aiv-unit (header-only unit test framework)
add_library(aiv_unit INTERFACE)
target_include_directories(aiv_unit INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/external/aiv-unit/include"
)

# ==============================================================================
# Project Source Auto-Discovery
# ==============================================================================
# Any new .c file added to src/ is picked up automatically on rebuild.
# Files depending on Raylib stay in the frontend target so unit tests remain
# headless (add extra Raylib-only filenames here or place them in src/render/).
set(FRONTEND_ONLY_FILES
    "audio.c"
    "main.c"
    "input.c"
    "renderer.c"
    "sprites.c"
)

file(GLOB_RECURSE ALL_SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

set(GAME_CORE_SOURCES "")
set(GAME_FRONTEND_SOURCES "")

foreach(src_file IN LISTS ALL_SRC_FILES)
    file(RELATIVE_PATH rel_path "${CMAKE_CURRENT_SOURCE_DIR}/src" "${src_file}")
    if(rel_path IN_LIST FRONTEND_ONLY_FILES OR rel_path MATCHES "^(render|frontend)/")
        list(APPEND GAME_FRONTEND_SOURCES "${src_file}")
    else()
        list(APPEND GAME_CORE_SOURCES "${src_file}")
    endif()
endforeach()

# ==============================================================================
# Target: game_core (gameplay logic, shared by game & unit tests)
# Raylib headers are exposed for shared types (e.g. Vector2) without linking
# the Raylib runtime library so unit tests stay headless.
# ==============================================================================
add_library(game_core STATIC ${GAME_CORE_SOURCES})
target_include_directories(game_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${RAYLIB_DIR}/include"
)
target_link_libraries(game_core PUBLIC aiv_collections)
apply_project_warnings(game_core)

# ==============================================================================
# Target: exam_1945 (main game executable)
# ==============================================================================
add_executable(${PROJECT_NAME} ${GAME_FRONTEND_SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE
    game_core
    raylib
)
apply_project_warnings(${PROJECT_NAME})

set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Copy runtime DLL and assets next to the built executable
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${RAYLIB_DLL}"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "Copying raylib.dll and assets/ to output directory..."
)

# ==============================================================================
# Target: exam_1945_tests (headless unit tests via CTest)
# ==============================================================================
if(BUILD_TESTS)
    enable_testing()

    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c"
    )

    add_executable(${PROJECT_NAME}_tests ${TEST_SOURCES})
    target_link_libraries(${PROJECT_NAME}_tests PRIVATE
        game_core
        aiv_unit
    )
    apply_project_warnings(${PROJECT_NAME}_tests)

    add_test(NAME ${PROJECT_NAME}_tests COMMAND ${PROJECT_NAME}_tests)
endif()
