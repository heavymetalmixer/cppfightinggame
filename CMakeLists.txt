cmake_minimum_required(VERSION 3.27)

project(CppFightingGame VERSION 0.0.1 LANGUAGES CXX C)

# If the user doesn't provide a build type, choose Debug by default
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

if(CMAKE_BUILD_TYPE)
    message("\nUsing configuraton generation with the ${CMAKE_BUILD_TYPE} configuration type!\n")
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY VALUE "${CMAKE_BUILD_TYPE}")
else()
    message("Defaulting to Debug build.\n")
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY VALUE "Debug")
endif()

# The folder to look for the package must be specified in console with -DCMAKE_PREFIX_PATH=<path> without the brackets right after the "cmake" word.
# It's recommended to use a path specific to the project where all dependencies are "installed" (in CMake terms).
find_package(raylib 5.5 EXACT REQUIRED)
find_package(hdsa REQUIRED)

# Required to use all the FetchContent functions
# include(FetchContent)

# FetchContent_Declare(
#     raylib
#     GIT_REPOSITORY  https://github.com/raysan5/raylib.git
#     GIT_TAG         c1ab645ca298a2801097931d1079b10ff7eb9df8
# )

# FetchContent_MakeAvailable(raylib)

# option(BUILD_SHARED_LIBS "Enable compilation of shared/dynamic libraries" OFF)
option(ENABLE_TESTING "Enable testing builds" OFF)

# Using the project's name as the executable target's name
add_executable(${PROJECT_NAME}
    src/utils/math.c
    src/character_data.c
    src/game_simulation.c
    src/action_states/state_machine.c
    src/action_states/common_states.c
    src/input.c
    src/game.c
    src/CppFightingGame.c)

set_target_properties(${PROJECT_NAME}
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin/debug/x64
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_BINARY_DIR}/bin/relwithdebinfo/x64
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin/release/x64
    CMAKE_C_STANDARD 17
    CMAKE_C_STANDARD_REQUIRED ON
    CMAKE_C_COMPILER gcc # gcc, clang or cl
    CMAKE_C_EXTENSIONS OFF
    CMAKE_CXX_STANDARD 20
    CMAKE_CXX_STANDARD_REQUIRED ON
    CMAKE_CXX_COMPILER g++ # g++, clang++ or cl
    CMAKE_CXX_EXTENSIONS OFF
)

get_target_property(FG_C_STANDARD ${PROJECT_NAME} CMAKE_C_STANDARD)
get_target_property(FG_CXX_STANDARD ${PROJECT_NAME} CMAKE_CXX_STANDARD)

if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-v -ftime-report -fdiagnostics-color=always -m64 -O0 -g3 -Wall -Wextra -Wstrict-prototypes -Wconversion -Warith-conversion -Wsign-conversion -Wsign-compare -Wuninitialized -Wunused -Wunused-parameter -Wshadow -pedantic-errors -Winline -std=c${FG_C_STANDARD}>
        $<$<COMPILE_LANGUAGE:CXX>:-ftime-report -fdiagnostics-color=always -m64 -O0 -g3 -Wall -Wextra -Wstrict-prototypes -Wconversion -Warith-conversion -Wsign-conversion -Wsign-compare -Wuninitialized -Wunused -Wunused-parameter -Wshadow -Wpedantic -Winline -std=c++${FG_CXX_STANDARD}>
    )
elseif (${CMAKE_BUILD_TYPE} STREQUAL "RelWithDebInfo")
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-v -ftime-report -fdiagnostics-color=always -m64 -Wall -O1 -g3 -Wextra -Wstrict-prototypes -Wconversion -Warith-conversion -Wsign-conversion -Wsign-compare -Wuninitialized -Wunused -Wunused-parameter -Wshadow -pedantic-errors -Winline -std=c${FG_C_STANDARD}>
        $<$<COMPILE_LANGUAGE:CXX>:-ftime-report -fdiagnostics-color=always -m64 -Wall -O1 -g3 -Wextra -Wstrict-prototypes -Wconversion -Warith-conversion -Wsign-conversion -Wsign-compare -Wuninitialized -Wunused -Wunused-parameter -Wshadow -Wpedantic -Winline -std=c++${FG_CXX_STANDARD}>
    )
else ()
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-v -ftime-report -fdiagnostics-color=always -m64 -DHDSA_DISABLE_ASSERTS -O3 -g0 -Wall -Wextra -Wstrict-prototypes -Wconversion -Warith-conversion -Wsign-conversion -Wsign-compare -Wuninitialized -Wunused -Wunused-parameter -Wshadow -pedantic-errors -Winline -std=c${FG_C_STANDARD}>
        $<$<COMPILE_LANGUAGE:CXX>:-ftime-report -fdiagnostics-color=always -m64 -DHDSA_DISABLE_ASSERTS -O3 -g0 -Wall -Wextra -Wstrict-prototypes -Wconversion -Warith-conversion -Wsign-conversion -Wsign-compare -Wuninitialized -Wunused -Wunused-parameter -Wshadow -Wpedantic -Winline -std=c++${FG_CXX_STANDARD}>
    )
endif()

# Directories to the C/C++ headers of the libraries
target_include_directories(${PROJECT_NAME} PRIVATE libs/installed/include)

# Directories to the C/C++ libraries's binaries
target_link_directories(${PROJECT_NAME} PRIVATE libs/installed/lib)

# The string after the library's name is its linker options/flags
# The 2 linker options you see here are Windows-exclusive
target_link_libraries(${PROJECT_NAME}
    PRIVATE raylib "-lgdi32 -lwinmm"
    PRIVATE hdsa
)
