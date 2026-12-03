# Simpsons Road Rage port build (PC dev target first, Vita later).
# The decompiled sources in ../src are compiled unchanged except for `#ifdef PORT` branches; the
# GameCube platform layer they call is provided by port/src.
#
# PC (from an MSYS2 shell, or with C:/msys64/mingw32/bin on PATH):
#   cmake -S port -B port/build -G Ninja -DCMAKE_BUILD_TYPE=Debug
#   cmake --build port/build
cmake_minimum_required(VERSION 3.20)
project(RoadRagePort C CXX)

set(REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "The port must be built 32-bit (the decompiled code assumes 4-byte pointers). "
                        "Use the MSYS2 mingw32 toolchain (i686 GCC).")
endif()

# --- Decompiled game code ----------------------------------------------------------------------
file(GLOB_RECURSE DECOMP_SOURCES CONFIGURE_DEPENDS
     RELATIVE ${REPO_ROOT}/src ${REPO_ROOT}/src/*.c ${REPO_ROOT}/src/*.cpp)
file(STRINGS ${CMAKE_CURRENT_SOURCE_DIR}/excluded_units.txt EXCLUDED_UNITS REGEX "^[^#].*")
list(REMOVE_ITEM DECOMP_SOURCES ${EXCLUDED_UNITS})
list(TRANSFORM DECOMP_SOURCES PREPEND ${REPO_ROOT}/src/)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/excluded_units.txt)

add_library(decomp STATIC ${DECOMP_SOURCES})
target_include_directories(decomp PUBLIC ${REPO_ROOT}/include ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(decomp PUBLIC PORT=1)
target_compile_options(decomp PRIVATE
    -include port/compat.h
    -w                      # the decompiled code is CodeWarrior-era C++; warnings are noise for now
    -fsigned-char           # CodeWarrior PPC char is signed (ARM GCC defaults to unsigned)
    -fno-strict-aliasing    # the original code type-puns freely
    -fwrapv
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++98 -fpermissive -fno-exceptions -fno-threadsafe-statics>)

# --- Port platform layer -----------------------------------------------------------------------
file(GLOB_RECURSE PORT_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_executable(roadrage ${PORT_SOURCES})
target_include_directories(roadrage PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(roadrage PRIVATE cxx_std_17)
target_compile_options(roadrage PRIVATE -fsigned-char -fno-strict-aliasing)
target_link_libraries(roadrage PRIVATE decomp)

# PC: SDL2 from the official MinGW release in port/deps (see port/README.md).
set(SDL2_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/deps/SDL2-2.32.10/i686-w64-mingw32)
if(WIN32 AND EXISTS ${SDL2_ROOT})
    target_include_directories(roadrage PRIVATE ${SDL2_ROOT}/include ${SDL2_ROOT}/include/SDL2)
    target_link_directories(roadrage PRIVATE ${SDL2_ROOT}/lib)
    target_link_libraries(roadrage PRIVATE mingw32 SDL2main SDL2 opengl32)
    add_custom_command(TARGET roadrage POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL2_ROOT}/bin/SDL2.dll $<TARGET_FILE_DIR:roadrage>)
endif()
