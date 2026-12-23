#!/bin/sh
# Builds SDL2 for the Linux desktop release into /opt/sdl2. Its video and
# audio backends (X11, Wayland, PulseAudio, PipeWire, ALSA...) load at run
# time when the player's system has them, so the library itself needs only
# glibc. `sdl2.sh windows` builds it for 64-bit Windows instead (MinGW-w64,
# /opt/mingw.cmake), a static library the game links in; `sdl2.sh android`
# only unpacks the source into /opt/sdl2-src, which the Android app builds
# with itself (its Java classes and its CMake project); `sdl2.sh 3ds` builds
# it for the Nintendo 3DS (devkitPro's devkitARM and libctru), static;
# `sdl2.sh psp` builds it for the PSP (pspdev's psp-gcc), static and small:
# sdl2-psp.patch over it, and of its blitters, renderers and devices what
# the game asks of it there (docs/engine/emulation/psp-and-ds.md).
# SDL2 is zlib-licensed: https://github.com/libsdl-org/SDL
set -e
VER=2.32.10
SHA=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165
cd /tmp
curl -fsSL -o sdl2.tar.gz "https://github.com/libsdl-org/SDL/releases/download/release-$VER/SDL2-$VER.tar.gz"
echo "$SHA  sdl2.tar.gz" | sha256sum -c -
tar xzf sdl2.tar.gz
if [ "$1" = android ]; then
	mv SDL2-$VER /opt/sdl2-src
	rm -f /tmp/sdl2.tar.gz
	exit 0
fi
if [ "$1" = 3ds ]; then
	cmake -S SDL2-$VER -B build-sdl2 -DCMAKE_TOOLCHAIN_FILE="$DEVKITPRO/cmake/3DS.cmake" -DCMAKE_BUILD_TYPE=Release \
	 -DCMAKE_INSTALL_PREFIX=/opt/sdl2 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF -DSDL_TESTS=OFF
elif [ "$1" = psp ]; then
	(cd SDL2-$VER && patch -s -p1 < /tmp/sdl2-psp.patch)
	cmake -S SDL2-$VER -B build-sdl2 -DCMAKE_TOOLCHAIN_FILE="$PSPDEV/psp/share/pspdev.cmake" -DCMAKE_BUILD_TYPE=MinSizeRel \
	 -DCMAKE_INSTALL_PREFIX=/opt/sdl2 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF -DSDL_TESTS=OFF -DSDL_CCACHE=OFF \
	 -DSDL_OPENGL=OFF -DSDL_HAPTIC=OFF -DSDL_SENSOR=OFF -DSDL_HIDAPI=OFF -DSDL_VIRTUAL_JOYSTICK=OFF \
	 -DSDL_DISKAUDIO=OFF -DSDL_DUMMYAUDIO=OFF -DSDL_DUMMYVIDEO=OFF -DSDL_OFFSCREEN=OFF \
	 "-DCMAKE_C_FLAGS=-G0 -ffunction-sections -fdata-sections -DSDL_VIDEO_RENDER_SW=0 -DSDL_HAVE_BLIT_0=0 -DSDL_HAVE_BLIT_1=0 -DSDL_HAVE_BLIT_A=0 -DSDL_HAVE_BLIT_AUTO=0 -DSDL_HAVE_RLE=0 -DSDL_HAVE_YUV=0"
elif [ "$1" = windows ]; then
	cmake -S SDL2-$VER -B build-sdl2 -DCMAKE_TOOLCHAIN_FILE=/opt/mingw.cmake -DCMAKE_BUILD_TYPE=Release \
	 -DCMAKE_INSTALL_PREFIX=/opt/sdl2 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST=OFF -DSDL_TESTS=OFF
else
	cmake -S SDL2-$VER -B build-sdl2 -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/opt/sdl2 \
	 -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST=OFF -DSDL_TESTS=OFF -DSDL_RPATH=OFF
fi
cmake --build build-sdl2 -j"$(nproc)"
cmake --install build-sdl2
cp SDL2-$VER/LICENSE.txt /opt/sdl2/LICENSE.txt
rm -rf /tmp/sdl2.tar.gz /tmp/SDL2-$VER /tmp/build-sdl2
