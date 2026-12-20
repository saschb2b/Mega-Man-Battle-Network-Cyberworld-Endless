# The game's C for Android: SDL2 from its source (docker/sdl2.sh android) as
# the libSDL2.so SDL's activity loads, and every source of the desktop
# builds (Makefile) as libmain.so, with the GBA core of docker/mgba.sh.
cmake_minimum_required(VERSION 3.18)
project(cyberworld C)

set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory(${SDL2_SRC} sdl2)

set(GAME ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
set(MGBA /opt/mgba/android/${ANDROID_ABI})
file(GLOB SRCS CONFIGURE_DEPENDS ${GAME}/src/*/*.c)
file(GLOB DIRS LIST_DIRECTORIES true ${GAME}/src/*)
if(NOT CW_DEV_MENU)
  set(CW_DEV_MENU 0)
endif()
file(WRITE ${CMAKE_BINARY_DIR}/gen/version.h "#define CW_VERSION \"${CW_VERSION}\"\n#define CW_DEV_MENU ${CW_DEV_MENU}\n")
# (the channel, the Makefile's channel_build.h: a nightly's version ends in .nightly, src/core/channel.h)
if(CW_VERSION MATCHES "\\.nightly$")
  set(CW_NIGHTLY 1)
else()
  set(CW_NIGHTLY 0)
endif()
file(WRITE ${CMAKE_BINARY_DIR}/gen/channel_build.h "#define CW_NIGHTLY ${CW_NIGHTLY}\n")
# (the layers' make, as the Makefile counts it: a file a bump in src/net/layer_make.d, layer_make.h's LAYER_MAKE)
file(GLOB LAYER_BUMPS CONFIGURE_DEPENDS ${GAME}/src/net/layer_make.d/*.txt)
list(LENGTH LAYER_BUMPS LAYER_MAKE_BUMPS)
file(WRITE ${CMAKE_BINARY_DIR}/gen/layer_make_count.h "#define LAYER_MAKE_BUMPS ${LAYER_MAKE_BUMPS}\n")

# Same embedded TV loop as the Makefile.
set(TV_FILE "${GAME}/src/director/nt-warrior.ctv")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${TV_FILE}")
file(READ "${TV_FILE}" TV_HEX HEX)
string(REGEX REPLACE "(..)" "0x\\1," TV_BYTES "${TV_HEX}")
file(WRITE "${CMAKE_BINARY_DIR}/gen/house_tv.inc" "${TV_BYTES}")

add_library(main SHARED ${SRCS})
# (others' code, third_party/: the Makefile's THIRD_SRCS, none of the game's warnings)
add_library(third_party STATIC ${GAME}/third_party/monocypher/monocypher.c ${GAME}/third_party/minih264/encode.c)
target_compile_options(third_party PRIVATE -std=c11 -O2)
target_include_directories(main SYSTEM PRIVATE ${GAME}/third_party/monocypher ${GAME}/third_party/minih264)
target_include_directories(main PRIVATE ${DIRS} ${GAME}/shared/online ${CMAKE_BINARY_DIR}/gen)
target_include_directories(main SYSTEM PRIVATE ${MGBA}/include)
# (the Makefile's warnings, clang's share of them: issue #19)
target_compile_options(main PRIVATE -std=c11 -O2 -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers
	-Wshadow -Wmissing-prototypes -Wstrict-prototypes -Wformat=2 -Wcast-qual -Wwrite-strings -Wundef -Wvla
	-Wnull-dereference -Wredundant-decls)
if(CW_WERROR)
	target_compile_options(main PRIVATE -Werror)
endif()
target_compile_definitions(main PRIVATE _DEFAULT_SOURCE)
target_link_libraries(main PRIVATE SDL2 third_party ${MGBA}/lib/libmgba.a log android mediandk m)
