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
# PC (i686 MinGW): member functions default to thiscall (`this` in ECX, callee pops). The decomp
# calls members through C-style stand-ins and casted function pointers with `this` as the first
# argument, which is what the PowerPC and ARM ABIs do. -mabi=sysv makes members plain cdecl so the
# PC build behaves like the Vita one. Code built this way must only talk to MS-ABI code (SDL, the
# Windows CRT) through C functions with scalar/pointer arguments and no struct returns.
if(WIN32 AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86|X86|i.86|AMD64")
    set(PORT_GAME_ABI -mabi=sysv)
endif()

target_compile_options(decomp PRIVATE
    ${PORT_GAME_ABI}
    -include port/compat.h
    -w                      # the decompiled code is CodeWarrior-era C++; warnings are noise for now
    -fsigned-char           # CodeWarrior PPC char is signed (ARM GCC defaults to unsigned)
    -fno-strict-aliasing    # the original code type-puns freely
    -fwrapv
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++98 -fpermissive -fno-exceptions -fno-threadsafe-statics>)

# --- Port platform layer -----------------------------------------------------------------------
# src/sdk: replacements for the GameCube SDK and other code the game calls directly; built with
#          the game's ABI.
# src/pc:  the PC backend (SDL2); built with the toolchain's default ABI. It meets src/sdk only
#          through the C interface in include/port/platform.h.
file(GLOB_RECURSE PORT_SDK_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/src/sdk/*.c ${CMAKE_CURRENT_SOURCE_DIR}/src/sdk/*.cpp
     ${CMAKE_CURRENT_SOURCE_DIR}/src/sdk/*.S)
file(GLOB_RECURSE PORT_PC_SOURCES CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/src/pc/*.c ${CMAKE_CURRENT_SOURCE_DIR}/src/pc/*.cpp)

add_library(portsdk STATIC ${PORT_SDK_SOURCES})
target_include_directories(portsdk PRIVATE ${REPO_ROOT}/include ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(portsdk PRIVATE PORT=1)
target_compile_options(portsdk PRIVATE ${PORT_GAME_ABI} -fsigned-char -fno-strict-aliasing
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++17 -fno-exceptions>)

# Link resolution, generated after the game and the port layer are compiled:
#   aliases.ld  stand-in names (fn_8XXXXXXX, other units' names for a function) -> real symbols,
#               found through the original main.dol (tools/linkmap.py, tools/gcrefs.py)
#   stubs.c     placeholders for what nothing provides yet (they stop with the name when called)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(PORT_GEN ${CMAKE_CURRENT_BINARY_DIR}/gen)
add_custom_command(
    OUTPUT ${PORT_GEN}/aliases.ld ${PORT_GEN}/stubs.c ${PORT_GEN}/unresolved.txt
    COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/tools/linkmap.py
            ${CMAKE_CURRENT_BINARY_DIR} ${PORT_GEN}
    DEPENDS decomp portsdk ${CMAKE_CURRENT_SOURCE_DIR}/tools/linkmap.py
            ${CMAKE_CURRENT_SOURCE_DIR}/tools/gcrefs.py
    COMMENT "Resolving cross-unit references (linkmap.py)")
add_library(portstubs STATIC ${PORT_GEN}/stubs.c)
target_compile_options(portstubs PRIVATE ${PORT_GAME_ABI})

add_executable(roadrage ${PORT_PC_SOURCES})
target_include_directories(roadrage PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(roadrage PRIVATE cxx_std_17)
target_compile_options(roadrage PRIVATE -fsigned-char -fno-strict-aliasing)
# Every game unit belongs in the binary, so take the whole archive; the alias script is an
# implicit linker script (ld reads a non-object input file as one).
add_custom_target(port_aliases DEPENDS ${PORT_GEN}/aliases.ld)
add_dependencies(roadrage port_aliases)
target_link_libraries(roadrage PRIVATE
    -Wl,--whole-archive decomp -Wl,--no-whole-archive
    -Wl,--start-group portsdk portstubs -Wl,--end-group ${PORT_GEN}/aliases.ld)
set_property(TARGET roadrage APPEND PROPERTY LINK_DEPENDS ${PORT_GEN}/aliases.ld)

# PC: SDL2 from the official MinGW release in port/deps (see port/README.md).
set(SDL2_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/deps/SDL2-2.32.10/i686-w64-mingw32)
if(WIN32 AND EXISTS ${SDL2_ROOT})
    target_include_directories(roadrage PRIVATE ${SDL2_ROOT}/include ${SDL2_ROOT}/include/SDL2)
    target_link_directories(roadrage PRIVATE ${SDL2_ROOT}/lib)
    target_link_libraries(roadrage PRIVATE mingw32 SDL2main SDL2 opengl32)
    # The GCC runtime is linked in; the exe needs SDL2.dll and libwinpthread-1.dll next to it
    # (static libstdc++ still pulls winpthread in as a DLL).
    target_link_options(roadrage PRIVATE -static-libgcc -static-libstdc++)
    get_filename_component(PORT_TOOLCHAIN_BIN ${CMAKE_CXX_COMPILER} DIRECTORY)
    add_custom_command(TARGET roadrage POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${PORT_TOOLCHAIN_BIN}/libwinpthread-1.dll
                $<TARGET_FILE_DIR:roadrage>)
    add_custom_command(TARGET roadrage POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL2_ROOT}/bin/SDL2.dll $<TARGET_FILE_DIR:roadrage>)
endif()
