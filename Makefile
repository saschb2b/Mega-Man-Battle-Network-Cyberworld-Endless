# Normally driven by build.py, which runs these targets inside the build image.
TARGET ?= host
# The GBA core: mGBA, or gpSP with the game's additions (CW_GPSP), the PSP's
# and, to test it, a computer's (CYBERWORLD_CORE=gpsp, build.py), built by
# docker/gpsp.sh into GPSP (docs/engine/emulation/psp-and-ds.md)
CORE ?= $(if $(filter psp,$(TARGET)),gpsp,mgba)
CC_host := gcc
CC_aarch64 := aarch64-linux-gnu-gcc
CC_asan := gcc
CC_linux := gcc
CC_flatpak := gcc
CC_web := emcc
CC_windows := x86_64-w64-mingw32-gcc
CC_macos := clang
# (iOS: build.py ios, on a Mac with Xcode; the phone's SDK, or the Simulator's for CI's smoke test)
IOS_SDK ?= iphoneos
CC_ios := xcrun --sdk $(IOS_SDK) clang
CC_3ds := /opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc
CC_switch := /opt/devkitpro/devkitA64/bin/aarch64-none-elf-gcc
CC_vita := /usr/local/vitasdk/bin/arm-vita-eabi-gcc
CC_psp := psp-gcc
CC_ps4 := clang
CC_ps5 := /usr/local/bin/ps5-cc
PKG_aarch64 := PKG_CONFIG_PATH=/usr/lib/aarch64-linux-gnu/pkgconfig PKG_CONFIG_LIBDIR=/usr/lib/aarch64-linux-gnu/pkgconfig
PKG_linux := PKG_CONFIG_PATH=/opt/sdl2/lib/pkgconfig
PKG_windows := PKG_CONFIG_PATH=/opt/sdl2/lib/pkgconfig
PKG_3ds := PKG_CONFIG_PATH=/opt/sdl2/lib/pkgconfig
PKG_psp := PKG_CONFIG_LIBDIR=/opt/sdl2/lib/pkgconfig
PKG_switch := PKG_CONFIG_PATH=/opt/devkitpro/portlibs/switch/lib/pkgconfig PKG_CONFIG_LIBDIR=/opt/devkitpro/portlibs/switch/lib/pkgconfig
PKG_vita := PKG_CONFIG_PATH=/usr/local/vitasdk/arm-vita-eabi/lib/pkgconfig PKG_CONFIG_LIBDIR=/usr/local/vitasdk/arm-vita-eabi/lib/pkgconfig
CC := $(CC_$(TARGET))
# (the linker: the compiler, but on the PS5, whose link is lld's alone)
LINK = $(CC)
PKGCONF := $(PKG_$(TARGET)) pkg-config
OUT := build/$(TARGET)$(if $(filter ios,$(TARGET)),-$(IOS_SDK))$(if $(and $(filter gpsp,$(CORE)),$(filter-out psp,$(TARGET))),-gpsp)
BIN_host := $(OUT)/cyberworld
BIN_aarch64 := $(OUT)/cyberworld.aarch64
BIN_asan := $(OUT)/cyberworld
BIN_linux := $(OUT)/cyberworld
BIN_flatpak := $(OUT)/cyberworld
BIN_web := $(OUT)/cyberworld.js
BIN_windows := $(OUT)/cyberworld-endless.exe
BIN_macos := $(OUT)/cyberworld-endless
BIN_ios := $(OUT)/cyberworld-endless
BIN_3ds := $(OUT)/cyberworld-endless.elf
BIN_switch := $(OUT)/cyberworld-endless.elf
BIN_vita := $(OUT)/cyberworld-endless.elf
BIN_psp := $(OUT)/cyberworld-endless.elf
BIN_ps4 := $(OUT)/cyberworld-endless.elf
BIN_ps5 := $(OUT)/cyberworld-endless.elf
BIN := $(BIN_$(TARGET))

SRC_DIRS := $(sort $(dir $(wildcard src/*/*.c)))
SRCS := $(wildcard src/*/*.c)
LAYER_MAKE_BUMPS := $(words $(wildcard src/net/layer_make.d/*.txt))
OBJS := $(patsubst src/%.c,$(OUT)/obj/%.o,$(SRCS))
# Others' code kept as its authors released it (third_party/, docs/code/third-party.md):
# built with the game's flags but none of its warnings, its headers the system's
THIRD_SRCS := third_party/monocypher/monocypher.c
ifeq ($(filter gpsp web 3ds,$(CORE) $(TARGET)),)
THIRD_SRCS += third_party/minih264/encode.c $(wildcard third_party/h264bsd/*.c)
REPLAY_DECODER := 1
endif
OBJS += $(patsubst %.c,$(OUT)/obj/%.o,$(THIRD_SRCS))

# The version the title shows: build.py passes its own (the tag, or the tag
# and the commits since); made alone, git's; else dev. A header written
# only when it changes, so only what shows it is built again.
VERSION ?= $(shell git describe --tags --match 'v*' 2>/dev/null | sed 's/^v//' | grep . || echo dev)
# The dev menu (SELECT+R, src/dev/devtools.c) is a development build's alone:
# build.py passes DEV_MENU=1 to a developer's own builds, never to what is
# published (GitHub's runners, build.py release, package, flatpak); a make
# by hand leaves it out (docs/devtools/dev-menu.md).
DEV_MENU ?= 0
GEN := $(OUT)/gen
LAYER_MAKE_GEN := $(GEN)/layer_make_count.h $(GEN)/layer_make_record.h
# The channel: a nightly's version ends in .nightly (build.py nightly), which
# src/core/channel.h reads as CW_NIGHTLY (docs/engine/nightly.md)
CHANNEL_GEN := $(GEN)/channel_build.h
# (the consoles' packages' version, two numbers of two digits: the
# version's major and minor)
APP_VER = $(shell echo '$(VERSION)' | sed -nE 's/^([0-9]+)\.([0-9]+).*/\1 \2/p' | xargs printf '%02d.%02d')
# The warnings (issue #19): -Wall -Wextra and stricter ones, clean on every
# target; the last three are GCC's own, which clang (Emscripten, macOS,
# the NDK) does not know. SDL2's and mGBA's headers are the system's.
WARN := -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -Wshadow -Wmissing-prototypes \
        -Wstrict-prototypes -Wformat=2 -Wcast-qual -Wwrite-strings -Wundef -Wvla -Wnull-dereference -Wredundant-decls
WARN_GCC := -Wlogical-op -Wduplicated-cond -Wduplicated-branches
CFLAGS += -Ishared/online -isystem third_party/monocypher -isystem third_party/minih264 -isystem third_party/h264bsd -std=c11 -O2 -g $(WARN) $(if $(filter web macos ios ps4 ps5,$(TARGET)),,$(WARN_GCC)) \
          -D_DEFAULT_SOURCE -MMD -MP $(addprefix -I,$(SRC_DIRS)) $(patsubst -I%,-isystem %,$(shell $(PKGCONF) --cflags sdl2))
# (the PortMaster port's SDL is 2.0.14: src/core/sdl_old.h stands in for what it lacks)
ifeq ($(TARGET),aarch64)
CFLAGS += -include src/core/sdl_old.h
endif
# CI builds with WERROR=1: a warning in the game's own code fails the build
ifdef WERROR
CFLAGS += -Werror
endif
# the embedded GBA core, built into the image by docker/mgba.sh
MGBA_TARGET := $(if $(filter aarch64 web windows 3ds switch vita psp ps4 ps5,$(TARGET)),$(TARGET),host)
ifeq ($(TARGET),web)
PKGCONF := true   # SDL2 comes from Emscripten's port (-sUSE_SDL=2)
endif
ifeq ($(TARGET),ios)
PKGCONF := true   # SDL2 comes from ios/deps.sh (sdl2-config), never the Mac's own
endif
ifeq ($(TARGET),ps4)
PKGCONF := true   # SDL2 comes with the OpenOrbis toolchain
endif
ifeq ($(TARGET),ps5)
PKGCONF := true   # SDL2 comes from PacBrew, docker/Dockerfile.ps5
endif
MGBA := /opt/mgba/$(MGBA_TARGET)
MGBA_LICENSE := /opt/mgba/LICENSE
# macOS (build.py macos, on a Mac): SDL2 and mGBA from macos/deps.sh, both
# universal and static, in MACOS_DEPS; one binary for Apple silicon and Intel
ifeq ($(TARGET),macos)
MACOS_DEPS ?= .build/macos-deps
PKGCONF := true
MGBA := $(MACOS_DEPS)
MGBA_LICENSE := $(MACOS_DEPS)/share/licenses/mGBA.txt
MAC_ARCH := -arch arm64 -arch x86_64 -mmacosx-version-min=11.0
CFLAGS += $(MAC_ARCH) $(patsubst -I%,-isystem %,$(shell $(MACOS_DEPS)/bin/sdl2-config --cflags))
# (the anonymous statistics' requests through NSURLSession: Foundation,
# which SDL2's Cocoa brings)
OBJS += $(OUT)/obj/analytics/analytics_apple.o $(OUT)/obj/core/replay_apple.o
endif
# iOS (build.py ios, on a Mac with Xcode): SDL2 and mGBA from ios/deps.sh for
# IOS_SDK, static, arm64, iOS 14 on; ios.m is UIKit's (the ROM picker, the
# main SDL hands to UIKit)
ifeq ($(TARGET),ios)
IOS_DEPS ?= .build/ios-deps/$(IOS_SDK)
MGBA := $(IOS_DEPS)
MGBA_LICENSE := $(IOS_DEPS)/share/licenses/mGBA.txt
IOS_FLAGS := -arch arm64 -isysroot $(shell xcrun --sdk $(IOS_SDK) --show-sdk-path) \
             $(if $(filter iphonesimulator,$(IOS_SDK)),-mios-simulator-version-min=14.0,-miphoneos-version-min=14.0)
CFLAGS += $(IOS_FLAGS) -DCW_IOS $(patsubst -I%,-isystem %,$(shell $(IOS_DEPS)/bin/sdl2-config --cflags))
OBJS += $(OUT)/obj/core/ios.o $(OUT)/obj/core/ios_saves.o $(OUT)/obj/core/replay_apple.o $(OUT)/obj/analytics/analytics_apple.o $(OUT)/obj/online/online_apple.o
endif
# the Flatpak (linux/flatpak/): the runtime's SDL2, the manifest's mGBA in /app
ifeq ($(TARGET),flatpak)
MGBA := /app
endif
CFLAGS += -isystem $(MGBA)/include
LDLIBS += $(shell $(PKGCONF) --libs sdl2) $(MGBA)/lib/libmgba.a -lpthread -lm
# the desktop builds: a window, the user's data folder (src/core/main.c)
ifneq ($(filter host asan linux flatpak windows macos,$(TARGET)),)
CFLAGS += -DCW_DESKTOP
endif
ifeq ($(TARGET),macos)
LDLIBS := $(MGBA)/lib/libmgba.a $(shell $(MACOS_DEPS)/bin/sdl2-config --static-libs) $(MAC_ARCH)
endif
ifeq ($(TARGET),ios)
LDLIBS := $(MGBA)/lib/libmgba.a $(shell $(IOS_DEPS)/bin/sdl2-config --static-libs) -framework UniformTypeIdentifiers $(IOS_FLAGS)
endif
# 64-bit Windows (docker/Dockerfile.windows, MinGW-w64): SDL2 and mGBA linked
# in, one .exe with no console window; its icon, manifest and version
# (windows/) as a resource. build.py passes FILE_VERSION, four numbers.
ifeq ($(TARGET),windows)
FILE_VERSION ?= 0,0,0,0
CFLAGS += -D_USE_MATH_DEFINES -D__USE_MINGW_ANSI_STDIO=1
LDLIBS := $(MGBA)/libmgba.a $(shell $(PKGCONF) --static --libs sdl2) -static -lshlwapi -liphlpapi
OBJS += $(OUT)/obj/windows.res.o
endif
# the browser build (docker/Dockerfile.web, web/): one thread, the page
# drives the frames, files kept in IndexedDB
ifeq ($(TARGET),web)
CFLAGS := $(filter-out -g,$(CFLAGS)) -sUSE_SDL=2 -DDISABLE_THREADING
LDLIBS += -O2 -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=64MB -sSTACK_SIZE=1MB -lidbfs.js -lwebsocket.js \
          -sINVOKE_RUN=0 -sEXIT_RUNTIME=0 -sFORCE_FILESYSTEM=1 -sENVIRONMENT=web \
          -sEXPORTED_RUNTIME_METHODS=callMain,ccall,FS,IDBFS,addRunDependency,removeRunDependency -sEXPORT_NAME=Module \
          -sEXPORTED_FUNCTIONS=_main,_cw_set_smooth,_cw_set_sound,_cw_set_paused,_cw_saves_open,_cw_saves_import
endif
# the Linux release: built on an older glibc (docker/Dockerfile.linux), SDL2
# carried in lib/ beside the binary
ifeq ($(TARGET),linux)
LDLIBS += -Wl,-rpath,'$$ORIGIN/lib'
endif
# the Nintendo 3DS (docker/Dockerfile.3ds, 3ds/, issue #9): devkitARM for
# the 3DS's ARM11, SDL2 and mGBA linked in, a .3dsx for the Homebrew
# Launcher with its title and icon, and the same game as a CIA the HOME
# Menu installs, with a banner (3ds/banner.png, tools/steam_art.py) that
# plays a few seconds of the current trailer's music (its BANNER,
# tools/trailers/)
ifeq ($(TARGET),3ds)
ARCH_3DS := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
# the anonymous statistics' requests (src/analytics/): devkitPro's libcurl
# with mbedTLS, as its image has them (the 3DS's own SSL module stops at
# TLS 1.1); without them the build sends nothing and never asks
PORTLIBS_3DS := /opt/devkitpro/portlibs/3ds
CURL_3DS := $(wildcard $(PORTLIBS_3DS)/lib/libcurl.a)
NET_3DS := $(if $(CURL_3DS),-L$(PORTLIBS_3DS)/lib -lcurl -lmbedtls -lmbedx509 -lmbedcrypto -lz)
# (-Wno-format: uint32_t is an unsigned long there, which %u prints alike)
CFLAGS := $(filter-out -g,$(CFLAGS)) $(ARCH_3DS) -mword-relocations -ffunction-sections -D__3DS__ -isystem /opt/devkitpro/libctru/include -Wno-format \
          $(if $(CURL_3DS),-DCW_3DS_CURL -isystem $(PORTLIBS_3DS)/include)
LDLIBS := $(MGBA)/lib/libmgba.a -L/opt/sdl2/lib -lSDL2main -lSDL2 $(NET_3DS) -L/opt/devkitpro/libctru/lib -lcitro2d -lcitro3d -lctru -lm \
          -specs=3dsx.specs $(ARCH_3DS) -Wl,--gc-sections
all: $(OUT)/cyberworld-endless.3dsx $(OUT)/cyberworld-endless.cia
$(OUT)/cyberworld-endless.smdh: 3ds/icon.png
	/opt/devkitpro/tools/bin/smdhtool --create "Cyberworld Endless" "A Mega Man Battle Network 6 roguelike" "saschb2b" $< $@
$(OUT)/cyberworld-endless.3dsx: $(BIN) $(OUT)/cyberworld-endless.smdh
	/opt/devkitpro/tools/bin/3dsxtool $(BIN) $@ --smdh=$(OUT)/cyberworld-endless.smdh
$(OUT)/banner.wav: tools/trailer_music.py $(wildcard tools/trailers/*.py) $(wildcard 3ds/banner-*.wav)
	python3 tools/trailer_music.py $@ --banner --rate 32728
$(OUT)/banner.bnr: 3ds/banner.png $(OUT)/banner.wav
	bannertool makebanner -i 3ds/banner.png -a $(OUT)/banner.wav -o $@
$(OUT)/cyberworld-endless.cia: $(BIN) 3ds/cia.rsf $(OUT)/cyberworld-endless.smdh $(OUT)/banner.bnr
	makerom -f cia -o $@ -rsf 3ds/cia.rsf -target t -exefslogo -elf $(BIN) -icon $(OUT)/cyberworld-endless.smdh -banner $(OUT)/banner.bnr
endif
# the Nintendo Switch (docker/Dockerfile.switch, switch/): devkitA64 for its
# Cortex-A57, libnx, devkitPro's SDL2 and curl and mGBA linked in, a .nro
# for the Homebrew Menu with its title, version and icon (switch/icon.jpg,
# tools/app_icon.py)
ifeq ($(TARGET),switch)
ARCH_NX := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
PORTLIBS_NX := /opt/devkitpro/portlibs/switch
CFLAGS := $(filter-out -g,$(CFLAGS)) $(ARCH_NX) -ffunction-sections -D__SWITCH__ -isystem /opt/devkitpro/libnx/include -isystem $(PORTLIBS_NX)/include
LDLIBS := $(MGBA)/lib/libmgba.a -L$(PORTLIBS_NX)/lib -lcurl -lz $(shell $(PKGCONF) --libs sdl2) -lm \
          -specs=/opt/devkitpro/libnx/switch.specs $(ARCH_NX) -Wl,--gc-sections
all: $(OUT)/cyberworld-endless.nro
$(OUT)/cyberworld-endless.nacp: $(GEN)/version.h
	@mkdir -p $(dir $@)
	/opt/devkitpro/tools/bin/nacptool --create "Cyberworld Endless" "Saschb2b" "$(VERSION)" $@
$(OUT)/cyberworld-endless.nro: $(BIN) $(OUT)/cyberworld-endless.nacp switch/icon.jpg
	/opt/devkitpro/tools/bin/elf2nro $(BIN) $@ --icon=switch/icon.jpg --nacp=$(OUT)/cyberworld-endless.nacp
endif
# the PlayStation Vita (docker/Dockerfile.vita, vita/): VitaSDK, its SDL2
# (whose vitaGL is C++, its shaders compiled by SceShaccCgExt) and curl
# with OpenSSL and mGBA linked in (-q keeps the relocations
# vita-elf-create needs), a VPK that VitaShell installs, with its title
# ID, version, bubble and LiveArea (vita/: tools/app_icon.py and
# tools/steam_art.py draw them)
ifeq ($(TARGET),vita)
VITASDK ?= /usr/local/vitasdk
VITA_BIN := $(VITASDK)/bin
VITA_TITLE := CWEN00001
CFLAGS := $(filter-out -g,$(CFLAGS)) -ffunction-sections -isystem $(VITASDK)/arm-vita-eabi/include
LDLIBS := $(MGBA)/lib/libmgba.a $(shell $(PKGCONF) --static --libs libcurl) $(shell $(PKGCONF) --libs sdl2) \
          -lScePower_stub -lSceShaccCgExt -ltaihen_stub -lstdc++ -lm -Wl,-q -Wl,--gc-sections
all: $(OUT)/cyberworld-endless.vpk
# (vita-elf-create writes the module's data, 4592 bytes, after the code's segment and before the data's, which starts
# on the next 64 KB: where the code ends closer to it than that the tool finds no room and falls over, as it did at
# 0x815BEF08. The ELF is then linked again with vita/pad.c, 8 KB that carry the code's end past the boundary)
$(OUT)/obj/vita_pad.o: vita/pad.c
	@mkdir -p $(dir $@)
	$(CC) -c -o $@ $<
$(OUT)/eboot.bin: $(BIN) $(OUT)/obj/vita_pad.o
	$(VITA_BIN)/vita-elf-create $(BIN) $(OUT)/cyberworld-endless.velf || \
	 { $(LINK) -o $(BIN) $(OBJS) $(OUT)/obj/vita_pad.o -Wl,-u,cw_vita_pad $(LDLIBS) && \
	   $(VITA_BIN)/vita-elf-create $(BIN) $(OUT)/cyberworld-endless.velf; }
	$(VITA_BIN)/vita-make-fself -s $(OUT)/cyberworld-endless.velf $@
$(OUT)/param.sfo: $(GEN)/version.h
	$(VITA_BIN)/vita-mksfoex -s TITLE_ID=$(VITA_TITLE) -s APP_VER=$(APP_VER) "Cyberworld Endless" $@
$(OUT)/cyberworld-endless.vpk: $(OUT)/eboot.bin $(OUT)/param.sfo vita/icon0.png vita/bg.png vita/startup.png vita/template.xml
	$(VITA_BIN)/vita-pack-vpk -s $(OUT)/param.sfo -b $(OUT)/eboot.bin -a vita/icon0.png=sce_sys/icon0.png \
	 -a vita/bg.png=sce_sys/livearea/contents/bg.png -a vita/startup.png=sce_sys/livearea/contents/startup.png \
	 -a vita/template.xml=sce_sys/livearea/contents/template.xml $@
endif
# the PSP (docker/Dockerfile.psp, psp/): pspdev's GCC for its 333 MHz
# Allegrex, its SDL2 (the GU renderer) and mGBA linked in, made a PRX and
# packed into an EBOOT.PBP with its title and icon (-Wno-format: uint32_t is
# an unsigned long there, as on the 3DS; -fno-math-errno: a square root is
# its FPU's one instruction, not a call); MEMSIZE=1 asks for the
# PSP-2000's and later's 51 MB (a PSP-1000 has 24, too few: psp/README.md);
# the three allocators go by start_psp.c, which logs what found no room
ifeq ($(TARGET),psp)
PSPSDK := /usr/local/pspdev/psp/sdk
CFLAGS := $(filter-out -g -O2,$(CFLAGS)) -Os -G0 -fno-math-errno -ffunction-sections -fdata-sections -D_PSP_FW_VERSION=600 -isystem $(PSPSDK)/include -Wno-format
LDLIBS := $(PSPSDK)/lib/prxexports.o $(MGBA)/lib/libmgba.a $(shell $(PKGCONF) --libs sdl2) -lpspdebug -lpspdisplay -lpspge \
          -lpspctrl -lpsppower -lpsprtc -lpspnet -lpspnet_apctl -lm -L$(PSPSDK)/lib -specs=$(PSPSDK)/lib/prxspecs \
          -Wl,-q,-T$(PSPSDK)/lib/linkfile.prx -Wl,-zmax-page-size=128 -Wl,--gc-sections \
          -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc
all: $(OUT)/EBOOT.PBP
$(OUT)/cyberworld-endless.prx: $(BIN)
	psp-fixup-imports $(BIN)
	psp-prxgen $(BIN) $@
$(OUT)/PARAM.SFO: $(GEN)/version.h
	mksfoex -d MEMSIZE=1 -s APP_VER=$(APP_VER) 'Cyberworld Endless' $@
$(OUT)/EBOOT.PBP: $(OUT)/cyberworld-endless.prx $(OUT)/PARAM.SFO psp/icon0.png psp/pic1.png
	pack-pbp $@ $(OUT)/PARAM.SFO psp/icon0.png NULL NULL psp/pic1.png NULL $(OUT)/cyberworld-endless.prx NULL
endif
# the PS4 (docker/Dockerfile.ps4, ps4/), whose fake package a jailbroken PS5
# installs too: OpenOrbis's clang for its FreeBSD-like system, its libc,
# SDL2 (2.0.9: src/core/sdl_old.h stands in for what it lacks) and the
# system's libraries' stubs, mGBA and mbedTLS (online play's TLS) linked
# in, lld with the toolchain's script
ifeq ($(TARGET),ps4)
OO := /lib/OpenOrbisSDK
CFLAGS := $(filter-out -g,$(CFLAGS)) --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -D_GNU_SOURCE -DCW_PS4 \
          -isysroot $(OO) -isystem $(OO)/include -isystem $(OO)/include/SDL2 -isystem /opt/mbedtls/include -include src/core/sdl_old.h
LDLIBS := --target=x86_64-pc-freebsd12-elf -fuse-ld=lld -nostdlib -Wl,-m,elf_x86_64 -Wl,-pie -Wl,--script,$(OO)/link.x \
          -Wl,--eh-frame-hdr $(OO)/lib/crt1.o -L$(OO)/lib $(MGBA)/lib/libmgba.a -L/opt/mbedtls/lib -lmbedtls -lmbedx509 -lmbedcrypto \
          -lSDL2 -lc -lkernel -lSceUserService \
          -lSceVideoOut -lSceAudioOut -lScePad -lSceSysmodule -lSceNet -lSceNetCtl
# (the fake PKG: eboot.bin from the ELF, its param.sfo and icon, and
# ps4/pkg.gp4, its project, packed by PkgTool)
OO_BIN := $(OO)/bin/linux
# OpenOrbis defines __FreeBSD__ without sys/endian.h. Let minih264
# use Clang's byte order macros. Both headers also define __inline.
$(OUT)/obj/third_party/minih264/encode.o: private CFLAGS += -U__FreeBSD__ -Wno-macro-redefined
PS4_TITLE := CWEN00001
PS4_CONTENT := IV0000-$(PS4_TITLE)_00-CYBERWORLDENDLES
PKG := $(OUT)/pkg
all: $(OUT)/cyberworld-endless.pkg
$(PKG)/eboot.bin: $(BIN)
	@mkdir -p $(PKG)
	cd $(PKG) && $(OO_BIN)/create-eboot -in=$(abspath $(BIN)) -out=cyberworld-endless.oelf --paid 0x3800000000000011
$(PKG)/sce_sys/param.sfo: $(GEN)/version.h
	@mkdir -p $(dir $@)
	rm -f $@ && $(OO_BIN)/PkgTool.Core sfo_new $@
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(APP_VER)'
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(PS4_CONTENT)'
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value 'Cyberworld Endless'
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(PS4_TITLE)'
	$(OO_BIN)/PkgTool.Core sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '01.00'
$(PKG)/sce_sys/icon0.png: ps4/icon0.png
	@mkdir -p $(dir $@)
	cp $< $@
$(OUT)/cyberworld-endless.pkg: $(PKG)/eboot.bin $(PKG)/sce_sys/param.sfo $(PKG)/sce_sys/icon0.png ps4/pkg.gp4
	cp ps4/pkg.gp4 $(PKG)/pkg.gp4
	cd $(PKG) && $(OO_BIN)/PkgTool.Core pkg_build pkg.gp4 .
	mv $(PKG)/$(PS4_CONTENT).pkg $@
endif
# the PS5's own build (docker/Dockerfile.ps5, ps5/): the native-app template's
# compiler (clang 18 for x86_64-sie-ps5) and PacBrew's SDL2 and libcurl;
# linked by the SDK's lld with the template's CRT and script against the
# system's stubs, made eboot.elf and signed by the template's tool; the app
# folder (sce_sys/param.json, which Prospero Store's catalog also reads at
# the tag, its contentVersion raised by each release, build.py lint; the
# icon; the template's clean-room libc.prx) zipped with the folder at its
# top, as Prospero Store takes it. A game's process gets only some of the
# system's modules (PS5_LOADED, those its loader put into ours): a call into
# another is a call to nothing, so the stubs of those the game's libraries
# would ask for (WebKit's POSIX, the kernel's system and web parts, the
# keyboard, the text dialog, libSceRandom) are left out, src/core/ps5_libc.c
# making what the game needs of them, and a module outside the list stops
# the build
ifeq ($(TARGET),ps5)
PS5APP := /opt/ps5app
PS5SDK := $(PS5APP)/.deps/native/ps5-payload-sdk
PS5_TOOL := $(PS5APP)/build/host/ps5-native-tool
PS5_PB = $(shell python3 -c "import json; print(' '.join(json.load(open('$(PS5APP)/pacbrew.json'))['$(1)']))")
CFLAGS := $(filter-out -g,$(CFLAGS)) -ffunction-sections -fdata-sections -DCW_PS5 $(call PS5_PB,cflags)
LINK := $(PS5SDK)/bin/prospero-lld
LDLIBS := -T $(PS5APP)/tooling/native/ps5-pie.ld --eh-frame-hdr --version-script $(PS5APP)/tooling/native/app-symbols.map \
          $(foreach f,malloc calloc realloc posix_memalign free fcntl socket,--wrap=$(f)) \
          -e _start $(PS5APP)/build/obj/app_crt.o $(PS5APP)/build/obj/app_cpp_runtime.o $(MGBA)/lib/libmgba.a \
          -L$(PS5SDK)/target/lib --start-group $(filter-out -lSceKeyboard -lSceImeDialog,$(call PS5_PB,libs)) --end-group \
          --as-needed $(filter-out $(PS5_UNLOADED:%=\%/%.so),$(wildcard $(PS5SDK)/target/lib/*.so))
PS5_UNLOADED := libScePosixForWebKit libkernel_sys libkernel_web libSceKeyboard libSceImeDialog libSceRandom
PS5_LOADED := libkernel libSceLibcInternal libSceSysmodule libSceNet libSceNetCtl libSceSsl libSceHttp libSceHttp2 \
              libSceVideoOut libSceAudioOut libSceAudioIn libScePad libSceSystemService libSceUserService libSceRtc \
              libSceRegMgr libSceSaveData libSceCommonDialog libSceSysUtil
# (the stand-ins and the heap hidden, which the template's compiler makes
# default whatever their attributes say; the game's allocations into the
# heap, src/core/ps5_heap.c, and its fcntl and socket through ps5_libc.c's)
$(OUT)/obj/core/ps5_libc.o $(OUT)/obj/core/ps5_heap.o: CFLAGS += -fvisibility-nodllstorageclass=hidden
PS5_TITLE := CWEN00001
PS5_APP := $(OUT)/$(PS5_TITLE)
all: $(OUT)/cyberworld-endless-ps5.zip
$(OUT)/eboot.elf: $(BIN)
	@other=$$(llvm-readelf-18 -d $(BIN) | sed -n 's/.*Shared library: \[\(.*\)\.sprx\]/\1/p' | grep -vx $(PS5_LOADED:%=-e %)); \
	 if [ -n "$$other" ]; then echo "the PS5 gives a game no" $$other "(Makefile, PS5_LOADED)"; exit 1; fi
	$(PS5_TOOL) link --in $(BIN) --out $@ --stub-dir $(PS5SDK)/target/lib --module-sdk 0x02000009 \
	 --companion-sdk 0x08050001 --file-name eboot.elf
$(OUT)/cyberworld-endless-ps5.zip: $(OUT)/eboot.elf sce_sys/param.json ps5/icon0.png
	rm -rf $(PS5_APP) $@ && mkdir -p $(PS5_APP)/sce_sys $(PS5_APP)/sce_module
	$(PS5_TOOL) self --sign --in $(OUT)/eboot.elf --out $(PS5_APP)/eboot.bin --magic 0x1D3D154F
	cp sce_sys/param.json $(PS5_APP)/sce_sys/param.json
	cp ps5/icon0.png $(PS5_APP)/sce_sys/icon0.png
	cp $(PS5APP)/dist/PPSA99999/sce_module/libc.prx $(PS5_APP)/sce_module/libc.prx
	$(PS5_TOOL) self --inspect --file $(PS5_APP)/eboot.bin
	cd $(OUT) && zip -qr $(notdir $@) $(PS5_TITLE)
endif
ifeq ($(TARGET),asan)
CFLAGS += -O1 -fsanitize=address,undefined -fno-omit-frame-pointer
LDLIBS += -fsanitize=address,undefined
endif

# one make's own flags on top (build.py lint: each function in a section
# of its own, and the linker's list of those it drops)
CFLAGS += $(EXTRA_CFLAGS)
# (gpSP linked before the rest: its translator calls the game's cw_hook_call)
ifeq ($(CORE),gpsp)
GPSP ?= /opt/gpsp/$(TARGET)
CFLAGS += -DCW_GPSP -isystem $(GPSP)/include
LDLIBS := $(GPSP)/lib/libgpsp.a $(LDLIBS) -lstdc++ -lm
endif
LDLIBS += $(EXTRA_LDFLAGS)

all: $(BIN) $(OUT)/licenses/mGBA.txt

# mGBA is MPL-2.0; its license ships with the port (source: github.com/mgba-emu/mgba, tag 0.10.5)
$(OUT)/licenses/mGBA.txt: $(MGBA_LICENSE)
	@mkdir -p $(dir $@)
	cp $< $@

# gpSP is GPL-2.0; its license ships with a build that links it, the PSP's
# (psp/README.md; source: github.com/libretro/gpsp at docker/gpsp.sh's commit,
# docker/gpsp-cyberworld.patch over it)
ifeq ($(CORE),gpsp)
all: $(OUT)/licenses/gpSP.txt
$(OUT)/licenses/gpSP.txt: $(GPSP)/LICENSE
	@mkdir -p $(dir $@)
	cp $< $@
endif

$(BIN): $(OBJS)
	$(LINK) -o $@ $^ $(LDLIBS)

ifeq ($(TARGET),windows)
$(OUT)/obj/windows.res.o: windows/cyberworld-endless.rc windows/cyberworld-endless.manifest windows/icon.ico $(GEN)/version.h
	@mkdir -p $(dir $@)
	x86_64-w64-mingw32-windres -I$(GEN) -Iwindows -DCW_FILEVERSION=$(FILE_VERSION) -O coff -o $@ $<
endif

# Keep the decoder's notices even on ports distributed as one executable.
ifdef REPLAY_DECODER
ifneq ($(filter switch vita,$(TARGET)),)
LDLIBS += -Wl,-u,cw_replay_notices
endif
$(OUT)/obj/emu/replay_movie.o: $(GEN)/replay_notices.inc
$(GEN)/replay_notices.inc: third_party/h264bsd/LICENSE.md third_party/h264bsd/Apache-2.0.txt
	@mkdir -p $(GEN)
	@cat $^ | od -An -v -tu1 | awk '{for (i=1;i<=NF;i++) printf "%s,", $$i; print ""}' > $@.tmp
	@mv $@.tmp $@
endif

# Lan's TV travels with the executable, including on ports without a data installer.
$(OUT)/obj/director/house_tv.o: $(GEN)/house_tv.inc
$(GEN)/house_tv.inc: src/director/nt-warrior.ctv
	@mkdir -p $(GEN)
	@od -An -v -tu1 $< | awk '{for (i=1;i<=NF;i++) printf "%s,", $$i; print ""}' > $@.tmp
	@mv $@.tmp $@

$(OUT)/obj/%.o: src/%.c | $(GEN)/version.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(GEN) -c -o $@ $<

# (its loops over a row's bytes: GCC takes them 16 at a time from -O3 on.
# Not `private`: a Mac's make is 3.81, which takes the word for a file)
$(OUT)/obj/core/platform_paint.o: CFLAGS += -O3

# (the PSP's program is made small, but for what a layer is made with, what
# every frame's sound runs, BN5's sounds, taken over at every start, and what
# paints every pixel of Dr. Hikari's scenes and of the way into the Net:
# docs/engine/emulation/psp-and-ds.md)
ifeq ($(TARGET),psp)
$(addprefix $(OUT)/obj/,$(addsuffix .o,map/area_src map/decor map/legal map/panels map/panels_lay map/panels_seek map/seams map/tilemap map/tiles map/tiles_art map/tiles_best \
	map/tiles_learn map/tiles_look map/tiles_pick map/voids audio/gba_sound audio/mp2k_mix core/rom_ds_music \
	emu/emu_picture director/camp_light director/camp_screen director/camp_aim director/camp_bed director/camp_fall director/camp_wall director/jack_in director/jack_in_art director/jack_in_diver director/net_fall map/net_picture)): CFLAGS += -O2
endif

# PS5 lacks __assert. On Vita the weak __assert_func in mGBA pulls in
# its entire standalone frontend. Build just the encoder without asserts.
ifneq ($(filter vita ps5,$(TARGET)),)
$(OUT)/obj/third_party/minih264/encode.o: private CFLAGS += -DNDEBUG
endif
$(OUT)/obj/third_party/%.o: third_party/%.c
	@mkdir -p $(dir $@)
	$(CC) $(filter-out $(WARN) $(WARN_GCC) -Werror,$(CFLAGS)) -c -o $@ $<

# (UIKit's, iOS alone: Objective-C with ARC)
$(OUT)/obj/%.o: src/%.m | $(GEN)/version.h
	@mkdir -p $(dir $@)
	$(CC) $(filter-out -std=c11,$(CFLAGS)) -fobjc-arc -I$(GEN) -c -o $@ $<

$(GEN)/version.h: FORCE | $(LAYER_MAKE_GEN) $(CHANNEL_GEN)
	@mkdir -p $(GEN)
	@printf '#define CW_VERSION "%s"\n#define CW_DEV_MENU %s\n' '$(VERSION)' '$(if $(filter 1,$(DEV_MENU)),1,0)' > $@.new.$$$$; \
	if cmp -s $@.new.$$$$ $@; then rm -f $@.new.$$$$; else mv $@.new.$$$$ $@; fi

# The channel, written anew only where it changed (a nightly's build and a
# release's in one folder), so what includes channel.h is built again by its
# .d file, as with layer_make_count.h below
$(CHANNEL_GEN): FORCE
	@mkdir -p $(GEN)
	@printf '#define CW_NIGHTLY %s\n' '$(if $(filter %.nightly,$(VERSION)),1,0)' > $@.new.$$$$; \
	if cmp -s $@.new.$$$$ $@; then rm -f $@.new.$$$$; else mv $@.new.$$$$ $@; fi

# The layers' make: how many bumps src/net/layer_make.d/ holds (layer_make.h's LAYER_MAKE), and for the unit
# tests the make and hash dev recorded (tests/layer_make_hash.txt). Each is written anew only where it changed,
# by a rule of its own, so that what includes one is rebuilt in the same run: the tests by naming it, the
# game's objects by their .d files; and each is there before version.h, which everything waits for.
$(GEN)/layer_make_count.h: FORCE
	@mkdir -p $(GEN)
	@printf '#define LAYER_MAKE_BUMPS %s\n' '$(LAYER_MAKE_BUMPS)' > $@.new.$$$$; \
	if cmp -s $@.new.$$$$ $@; then rm -f $@.new.$$$$; else mv $@.new.$$$$ $@; fi

$(GEN)/layer_make_record.h: FORCE
	@mkdir -p $(GEN)
	@read made hash < tests/layer_make_hash.txt; \
	printf '#define LAYER_MAKE_RECORD %s\n#define LAYER_MAKE_RECORD_HASH %su\n' "$$made" "$$hash" > $@.new.$$$$; \
	if cmp -s $@.new.$$$$ $@; then rm -f $@.new.$$$$; else mv $@.new.$$$$ $@; fi

FORCE:

clean:
	rm -rf build

-include $(OBJS:.o=.d)
.PHONY: all clean FORCE

# ROM-free unit tests (host only), with the address and undefined-behaviour
# sanitizers
TEST_SAN := -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
TEST_SRCS := tests/test_core.c tests/test_backup.c tests/test_rom_file.c tests/test_cartridge.c tests/test_rom_spare.c src/core/rom.c src/core/rom_blue.c src/core/rom_jp.c src/core/rom_text.c src/core/rom_spare.c src/core/rom_ds.c src/core/rom_ds_music.c src/core/rom_ds_songs.c src/core/rom_file.c src/core/inflate.c src/core/pacing.c src/net/net_gen.c src/net/net_detours.c src/net/net_landmarks.c src/net/net_set_pieces.c src/net/net_pieces.c src/net/net_arena.c src/net/net_height.c src/net/net_shapes.c src/net/net_layouts.c src/net/net_trails.c src/net/net_seaside.c src/net/net_route.c src/net/net_way.c src/net/net_plan.c src/net/net_games.c src/net/net_firestorm.c src/net/net_kitchen.c src/net/net_lookouts.c src/net/net_traffic.c src/net/net_blackout.c src/net/net_spirits.c src/net/net_station.c src/net/net_train.c src/net/net_signature.c src/net/net_services.c src/net/net_glitch.c src/net/net_crosstalk.c src/core/run_crosstalk.c src/net/net_tourney.c src/net/net_relay.c src/core/run_glitch.c src/core/run_tourney.c src/core/run_relay.c src/core/run_battler.c src/core/run_train.c \
	src/core/xprograms.c src/layer/navicust.c src/layer/navicust_words.c src/layer/layer_programs.c src/layer/program_talk.c src/layer/npc_lines.c src/layer/guardians.c src/layer/npc_sprite.c src/layer/xguardian_bn4.c src/layer/guardian_lines.c src/layer/legend.c src/layer/legend_lines.c src/core/rivals.c src/director/powers.c src/director/powers_words.c src/director/forms.c src/director/forms_words.c src/layer/text.c src/layer/scripts.c src/layer/service_words.c src/core/touch_layout.c src/core/padmap.c \
	src/audio/xsong.c src/layer/xnavi.c src/emu/thumb_reloc.c src/emu/battle_rng.c src/emu/xvirus_recipe.c src/emu/xvirus_dispatch.c src/emu/xvirus_moved.c src/emu/xvirus_families.c src/emu/xvirus_bn5.c src/emu/xvirus_bn4.c src/emu/xvirus_shim.c src/emu/xnavi_recipe.c src/emu/xnavi_bn5.c src/emu/xnavi_bn4.c src/emu/xchips_bn5.c src/emu/xchips_bn4.c src/emu/song_table.c src/emu/soulcode_bn5.c \
	src/core/data.c src/core/xchips.c src/core/chips.c src/core/xchips_registry.c src/core/xchips_registry_bn4.c src/core/xchips_record.c src/core/xchips_moved.c src/core/xchips_pas.c src/core/xchips_pas_bn4.c src/core/xchips_text.c src/core/xchips_partner.c src/core/xchips_cells.c src/core/xchips_folder.c src/emu/claims.c src/emu/free_space_watch.c src/emu/soulkinds.c src/director/souls.c src/director/darkchips.c src/director/liberation_board.c src/director/liberation_rules.c src/director/liberation_plan.c src/gfx/qr.c src/director/home_words.c src/director/camp_words.c src/layer/cross_tricks.c src/layer/fork_words.c src/director/fork_read.c src/layer/glitch_words.c src/core/jobs.c src/core/achievements.c src/core/achievement_list.c \
	src/core/economy.c src/core/backup.c src/core/backup_info.c src/core/backup_manifest.c src/core/backup_restore.c src/core/compat.c src/launcher/launcher_text.c src/launcher/launcher_label.c src/core/meta.c src/core/meta_text.c src/core/looks.c src/core/looks_text.c src/core/looks_profile.c src/core/looks_routes.c src/core/battle_data.c src/core/partner.c src/director/lab_text.c src/world/town_lines.c \
	src/core/super_boss.c src/layer/super_lines.c src/core/visitors.c src/core/groups.c src/core/group_arc.c src/core/group_endless.c src/core/group_tags.c src/core/extras.c src/core/extras_text.c src/core/season.c src/map/pad_art.c src/core/meta_shelf.c src/core/story.c \
	src/analytics/analytics.c src/analytics/analytics_text.c src/analytics/analytics_online.c src/emu/audio_pace.c src/audio/sound_filter.c src/audio/crossfeed.c src/audio/sound_heard.c src/core/settings_line.c src/gfx/letters.c src/gfx/lcd_frame.c tests/test_paint.c src/core/platform_paint.c tests/test_voxel.c src/director/glitch_field.c src/director/glitch_sparse.c src/gfx/gba_layers.c src/gfx/gba_world.c src/gfx/voxel_lift.c src/gfx/voxel_bare.c src/gfx/voxel_shadow.c src/gfx/voxel_glow.c src/gfx/voxel_light.c src/gfx/voxel_draw.c tests/test_stereo.c src/gfx/stereo.c src/gfx/stereo_battle.c \
	src/jukebox/jukebox_text.c src/jukebox/album.c src/core/library_pages.c src/core/library_pages_data.c src/core/archive.c src/core/fast_forward.c src/core/feel.c src/map/area_src.c src/map/area_jp.c src/map/lz.c \
	tests/test_den.c src/map/den_habitat.c src/map/hp_garden.c \
	tests/test_programs.c tests/test_duty_tab.c src/director/duty_tab_rules.c \
	tests/test_chip_power.c src/core/chip_power.c \
	tests/test_chip_worth.c src/core/chip_worth.c \
	tests/test_dark_prizes.c \
	tests/test_battle_field.c src/core/footing.c src/core/boss_field.c src/core/formations.c \
	tests/test_games.c tests/test_train.c \
	tests/test_ds_song.c src/audio/ds_song.c src/audio/ds_seq.c src/audio/ds_channel.c src/audio/ds_spu.c src/audio/ds_out.c src/audio/ds_effects.c src/audio/ds_follow.c \
	tests/test_discord.c src/discord/discord_activity.c src/discord/discord_text.c \
	tests/test_keynote.c src/director/keynote_words.c tests/test_mom.c src/director/mom_words.c tests/test_other.c src/director/other_words.c src/director/echo_words.c src/director/echo_face.c src/director/call_words.c \
	tests/test_dream.c src/director/dream_words.c src/director/dream_scenes.c src/director/camp_scenes.c src/director/camp_endless.c src/director/camp_unknown.c \
	tests/test_emblems.c src/core/emblem_text.c \
	tests/test_update.c src/update/update_manifest.c src/update/update_sha256.c src/update/update_swap.c src/update/update_port.c \
	tests/test_transfer_code.c src/online/transfer_box.c third_party/monocypher/monocypher.c \
	tests/test_frame_pace.c src/core/frame_pace.c
# (each source its own object, so make -j compiles them side by side and keeps the unchanged; apart with -Werror and
# without, so an object built without it never stands in for one CI's flags would refuse)
TEST_OBJ_DIR := build/test$(if $(WERROR),-werror)
TEST_OBJS := $(patsubst %.c,$(TEST_OBJ_DIR)/%.o,$(TEST_SRCS))
$(TEST_OBJ_DIR)/%.o: %.c src/*/*.h tests/test_backup.h tests/test_paint.h tests/test_voxel.h tests/test_stereo.h tests/test_frame_pace.h tests/test_ds_song.h tests/backup_fixture.h tests/backup_fixture_v2.h $(LAYER_MAKE_GEN) $(CHANNEL_GEN) | $(GEN)/version.h
	@mkdir -p $(dir $@)
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(TEST_WARN) -D_DEFAULT_SOURCE -I$(GEN) -Ishared/online -isystem third_party/monocypher $(addprefix -I,$(SRC_DIRS)) $(TEST_OBJ_SDL) -c -o $@ $<
TEST_WARN = $(WARN) $(WARN_GCC) $(if $(WERROR),-Werror)
# (others' code, third_party/: none of the game's warnings)
$(TEST_OBJ_DIR)/third_party/%.o: TEST_WARN =
# (a map's views, tests/test_core.c's test_area_views: area_src.c reads gfx.h's colours, and gfx.h includes SDL's header)
$(TEST_OBJ_DIR)/src/map/area_src.o: TEST_OBJ_SDL = $(TEST_SDL)
# (the other MegaMan's words: director_state.h's and cinema.h's colours)
$(TEST_OBJ_DIR)/tests/test_other.o $(TEST_OBJ_DIR)/src/director/echo_words.o: TEST_OBJ_SDL = $(TEST_SDL)
build/host/test_core: $(TEST_OBJS)
	@mkdir -p build/host
	$(CC_host) $(TEST_SAN) -o $@ $(TEST_OBJS) -lm

# the hooks on mGBA itself (tests/test_emu.c: a ROM of the test's own bytes),
# two cores side by side, BN6's through emu.c (its sound's ring; sound_quiet.c, not
# installed on the test's ROM), and a block
# of Thumb code moved into BN6's copy, its calls through veneers (thumb_reloc.c), and the
# second-level dispatch's code run (xvirus_dispatch.c)
TEST_EMU_SRCS := tests/test_emu.c tests/test_emu_pack.c tests/test_rom_undo.c src/emu/rom_undo.c src/emu/xchips_pack.c src/emu/hook.c src/emu/battle_tape.c src/emu/emu.c src/emu/emu_sound.c src/emu/emu_keep.c src/emu/ram_survey.c src/emu/sound_quiet.c src/emu/save_mask.c src/audio/sound_heard.c src/emu/audio_pace.c src/emu/claims.c src/emu/free_space_watch.c src/emu/xinstall_log.c src/emu/thumb_reloc.c src/emu/xvirus_dispatch.c src/core/compat.c src/core/save_queue.c src/core/save_work.c
TEST_SDL = $(patsubst -I%,-isystem %,$(shell pkg-config --cflags sdl2))
build/host/test_emu: $(TEST_EMU_SRCS) src/emu/hook.h src/emu/emu.h src/emu/emu_sound.h src/emu/emu_keep.h src/emu/sound_quiet.h src/audio/sound_heard.h src/emu/audio_pace.h src/emu/claims.h src/emu/xinstall_log.h src/emu/free_space.h src/emu/thumb_reloc.h src/emu/xvirus_dispatch.h src/emu/xvirus_recipe.h src/core/save_queue.h src/core/save_work.h src/emu/xchips_pack.h src/emu/bn6_chips.h src/emu/rom_undo.h tests/test_emu_pack.h tests/test_rom_undo.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) -Isrc/emu -Isrc/core -Isrc/audio -isystem $(MGBA)/include \
		$(TEST_SDL) -o $@ $(TEST_EMU_SRCS) $(MGBA)/lib/libmgba.a $(shell pkg-config --libs sdl2) -lpthread -lm

TEST_TRANSFER_SRCS := tests/test_transfer.c src/launcher/mirror.c src/launcher/pick_saves.c src/launcher/pick_none.c src/launcher/pick_text.c \
	src/core/backup.c src/core/backup_info.c src/core/backup_manifest.c src/core/backup_restore.c src/core/compat.c src/core/save_queue.c src/core/save_work.c
build/host/test_transfer: $(TEST_TRANSFER_SRCS) src/*/*.h $(LAYER_MAKE_GEN) | $(GEN)/version.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		-I$(GEN) $(addprefix -I,$(SRC_DIRS)) $(TEST_SDL) -o $@ $(TEST_TRANSFER_SRCS) $(shell pkg-config --libs sdl2) -lm

TEST_DISCOVERY_SRCS := tests/test_discovery.c src/launcher/mirror.c src/launcher/pick_saves.c \
	src/core/backup.c src/core/backup_info.c src/core/backup_manifest.c src/core/backup_restore.c src/core/compat.c src/core/save_queue.c src/core/save_work.c
build/host/test_discovery: $(TEST_DISCOVERY_SRCS) src/*/*.h $(LAYER_MAKE_GEN) | $(GEN)/version.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE -DCW_DESKTOP $(if $(WERROR),-Werror) \
		-I$(GEN) $(addprefix -I,$(SRC_DIRS)) $(TEST_SDL) -o $@ $(TEST_DISCOVERY_SRCS) $(shell pkg-config --libs sdl2) -lm

# the ROMs' copy between two devices: both ends in one process, over the loopback
TEST_ROM_SHARE_SRCS := tests/test_rom_share.c src/launcher/rom_share.c src/launcher/rom_share_host.c src/launcher/rom_share_take.c src/launcher/share_sock.c
build/host/test_rom_share: $(TEST_ROM_SHARE_SRCS) src/launcher/rom_share.h src/launcher/rom_share_wire.h src/launcher/share_sock.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		$(addprefix -I,$(SRC_DIRS)) $(TEST_SDL) -o $@ $(TEST_ROM_SHARE_SRCS) $(shell pkg-config --libs sdl2)

TEST_SAVES_SRCS := tests/test_saves.c $(wildcard src/saves/*.c) \
	src/launcher/mirror.c src/core/backup.c src/core/backup_info.c src/core/backup_manifest.c src/core/backup_restore.c src/core/compat.c src/core/save_queue.c src/core/save_work.c \
	src/core/transfer_link.c src/core/text_input.c src/core/cloud_link.c
build/host/test_saves: $(TEST_SAVES_SRCS) src/*/*.h $(LAYER_MAKE_GEN) | $(GEN)/version.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		-I$(GEN) $(addprefix -I,$(SRC_DIRS)) $(TEST_SDL) -o $@ $(TEST_SAVES_SRCS) $(shell pkg-config --libs sdl2) -lm

# Only the ROM-free comparators are retained from tiles.c in this test.
build/host/test_tiles_order: tests/test_tiles_order.c src/map/tiles.c src/map/tiles_parts.h src/map/tiles.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) $(if $(WERROR),-Werror) \
		-ffunction-sections -fdata-sections $(addprefix -I,$(SRC_DIRS)) -Wl,--gc-sections \
		-o $@ tests/test_tiles_order.c src/map/tiles.c -lm

TEST_LAYER_ART := tests/test_layer_art.c tests/test_plateau.c $(addprefix src/map/,decor.c legal.c stairs.c tilemap.c tiles.c tiles_art.c tiles_best.c tiles_learn.c tiles_look.c tiles_pick.c seams.c panels.c panels_lay.c panels_seek.c)
TEST_LAYER_ART += src/map/aquarium.c
TEST_LAYER_ART += src/map/judge_tree.c
TEST_LAYER_ART += src/map/rim_runs.c src/map/circuit.c src/map/bn4_net.c
TEST_LAYER_ART += src/map/toyrobo.c src/map/voids.c
build/host/test_layer_art: $(TEST_LAYER_ART) src/map/*.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) $(if $(WERROR),-Werror) \
		-ffunction-sections -fdata-sections $(addprefix -I,$(SRC_DIRS)) -Wl,--gc-sections \
		-o $@ $(TEST_LAYER_ART) -lm

# The floor's holes mended (src/map/voids.c): its tiles' checks from tiles.c and tiles_look.c, the tile set the test's own.
build/host/test_voids: tests/test_voids.c src/map/voids.c src/map/voids.h src/map/tiles.c src/map/tiles_look.c src/map/tiles_parts.h src/map/tiles.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) $(if $(WERROR),-Werror) \
		-ffunction-sections -fdata-sections $(addprefix -I,$(SRC_DIRS)) -Wl,--gc-sections \
		-o $@ tests/test_voids.c src/map/voids.c src/map/tiles.c src/map/tiles_look.c -lm

NETWORK_TEST_SRCS := tests/test_network.c src/online/network_prefs.c src/online/network_address.c src/online/network_identity.c \
	src/online/network_server_identity.c src/core/text_input.c src/core/compat.c src/core/rom.c src/core/rom_blue.c src/core/rom_jp.c src/core/rom_text.c src/core/rom_ds.c src/core/rom_ds_music.c src/core/rom_ds_songs.c src/emu/thumb_reloc.c src/core/rom_file.c src/core/inflate.c
build/host/test_network: $(NETWORK_TEST_SRCS) src/online/network_prefs.h src/online/network_address.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		-ffunction-sections -fdata-sections $(addprefix -I,$(SRC_DIRS)) $(TEST_SDL) -Wl,--gc-sections \
		-o $@ $(NETWORK_TEST_SRCS) $(shell pkg-config --libs sdl2) -lm

ONLINE_TEST_SRCS := tests/test_online.c src/online/online_wire.c src/online/online_motion.c src/online/online_people.c src/online/square_plan.c src/core/compat.c \
	src/online/square_life_words.c src/online/trade_words.c src/online/online_week.c src/online/square_week_words.c \
	src/online/square_words.c src/online/trade_list.c src/online/trade_screen_text.c src/online/pet_carry.c \
	src/online/dive_wire.c src/director/crew_pull.c src/online/dive_seats.c src/online/square_looks_pick.c
build/host/test_online: $(ONLINE_TEST_SRCS) src/online/online_types.h src/online/square_plan.h src/online/square_life_words.h \
	src/online/trade_list.h src/online/trade_screen_text.h src/online/pet_carry.h src/online/dive_wire.h src/director/crew_pull.h src/online/dive_seats.h src/online/square_looks_pick.h src/core/looks.h shared/online/protocol.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		$(addprefix -I,$(SRC_DIRS)) $(TEST_SDL) -Ishared/online -o $@ $(ONLINE_TEST_SRCS)

# the Arena's ROM-free parts: its keys' buffer, the local link, a carried MegaMan checked and written,
# its messages on the wire and the network's link (issue #120)
ARENA_TEST_SRCS := tests/test_arena.c tests/test_arena_pace.c src/online/team_outbox.c src/online/team_check.c src/online/arena_input.c src/online/arena_link_local.c src/online/arena_loadout.c \
	src/online/arena_wire.c src/online/arena_link_net.c src/online/arena_format.c src/online/arena_sync.c src/online/arena_pace.c \
	src/online/stands_wire.c src/online/stands_report.c src/online/watch_keys.c src/online/arena_text.c src/core/looks.c
build/host/test_arena: $(ARENA_TEST_SRCS) src/online/arena_input.h src/online/arena_text.h src/online/arena_link.h src/online/arena_loadout.h src/online/online_snapshot.h src/online/online_chips.h \
	src/online/arena_format.h src/online/arena_sync.h src/online/arena_pace.h tests/test_arena_pace.h \
	src/online/arena_wire.h src/online/arena_link_net.h shared/online/protocol.h src/online/stands_wire.h src/online/stands_report.h \
	src/online/watch_keys.h
	@mkdir -p $(@D)
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		$(addprefix -I,$(SRC_DIRS)) -Ishared/online -o $@ $(ARENA_TEST_SRCS) -lm

LEGACY_TEST_SRCS := tests/test_legacy.c src/core/save_legacy.c src/core/rivals.c src/core/rng.c src/core/compat.c
build/host/test_legacy: $(LEGACY_TEST_SRCS)
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		$(addprefix -I,$(SRC_DIRS)) -o $@ $(LEGACY_TEST_SRCS)

build/host/test_online_frame_wire: tests/test_online_frame_wire.c tools/online_frame_wire.c tools/online_frame_wire.h
	@mkdir -p $(@D)
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		-Itools -o $@ tests/test_online_frame_wire.c tools/online_frame_wire.c

# the maps' Mystery Data lists as mapslot.c leaves them, in a made-up ROM's
# tables (issue #122)
TEST_MAPSLOT_SRCS := tests/test_mapslot.c src/map/netmap_frame.c src/map/mapslot.c src/map/lz.c src/emu/flags.c
build/host/test_mapslot: $(TEST_MAPSLOT_SRCS) src/*/*.h
	@mkdir -p build/host
	$(CC_host) -std=c11 -O1 -g $(TEST_SAN) $(WARN) $(WARN_GCC) -D_DEFAULT_SOURCE $(if $(WERROR),-Werror) \
		$(addprefix -I,$(SRC_DIRS)) -o $@ $(TEST_MAPSLOT_SRCS)

test: build/host/test_core build/host/test_emu build/host/test_transfer build/host/test_discovery build/host/test_rom_share build/host/test_saves build/host/test_tiles_order build/host/test_voids build/host/test_layer_art build/host/test_network build/host/test_online build/host/test_arena build/host/test_legacy build/host/test_online_frame_wire build/host/test_mapslot
	build/host/test_core
	build/host/test_emu
	build/host/test_transfer
	build/host/test_discovery
	build/host/test_rom_share
	build/host/test_saves
	build/host/test_tiles_order
	build/host/test_voids
	build/host/test_layer_art
	build/host/test_network
	build/host/test_online
	build/host/test_arena
	build/host/test_legacy
	build/host/test_online_frame_wire
	build/host/test_mapslot
.PHONY: test

# Native transport runtime checks use the same platform sources as the game.
TRANSPORT_TEST_SRCS := tests/test_online_transport.c src/online/online_transport.c src/online/online_wire.c \
	src/online/online_socket.c src/online/online_stream.c src/online/online_windows.c src/online/online_udp.c \
	src/online/network_identity.c src/core/rom.c src/core/rom_blue.c src/core/rom_jp.c src/core/rom_text.c src/core/rom_ds.c src/core/rom_ds_music.c src/core/rom_ds_songs.c src/emu/thumb_reloc.c src/core/rom_file.c src/core/inflate.c third_party/monocypher/monocypher.c
TRANSPORT_PROBE := $(OUT)/online-transport-probe$(if $(filter windows,$(TARGET)),.exe)
$(TRANSPORT_PROBE): $(TRANSPORT_TEST_SRCS) src/online/*.h shared/online/protocol.h
	@mkdir -p $(@D)
	$(CC) $(filter-out -MMD -MP,$(CFLAGS)) -ffunction-sections -fdata-sections -o $@ $(TRANSPORT_TEST_SRCS) \
		$(filter-out -mwindows,$(LDLIBS)) $(if $(filter macos,$(TARGET)),-Wl$(comma)-dead_strip,-Wl$(comma)--gc-sections) \
		$(if $(filter windows,$(TARGET)),-mconsole)

comma := ,
online-transport: $(TRANSPORT_PROBE)
.PHONY: online-transport

# The production Arena's base (docs/online/link.md): BN6's Practice on one
# linked pair of cores, the input wire, and a complete snapshot of the pair.
# Linux only, mGBA's Release library (NDEBUG) from the build image.
ONLINE_PAIR_SRCS := tools/online_pair_run.c tools/online_frame_pair.c tools/online_frame_wire.c \
	tools/online_link_script.c tools/online_replay_execute.c tools/online_replay_snapshot.c
build/host/online-pair: $(ONLINE_PAIR_SRCS) $(wildcard tools/online_*.h)
	@mkdir -p $(@D)
	$(CC_host) -std=c11 -O2 -g -DNDEBUG -D_DEFAULT_SOURCE $(WARN) $(WARN_GCC) $(if $(WERROR),-Werror) \
		$(addprefix -I,$(SRC_DIRS)) -isystem /opt/mgba/host/include $(ONLINE_PAIR_SRCS) \
		/opt/mgba/host/lib/libmgba.a -lpthread -lm -o $@

online-pair: build/host/online-pair

server:
	python3 server/build.py

server-test:
	python3 -m unittest discover -s server/tests

.PHONY: online-pair server server-test

# the tests' link as build.py lint reads it: which of the game's functions
# they reach (each source compiled on its own, so the linker names it)
LINT_TEST_OBJS := $(patsubst %.c,build/lint/test/%.o,$(TEST_SRCS))
LINT_TEST_EMU_OBJS := $(patsubst %.c,build/lint/test/%.o,$(TEST_EMU_SRCS))
LINT_TRANSPORT_OBJS := $(patsubst %.c,build/lint/test/%.o,$(TRANSPORT_TEST_SRCS))
LINT_ONLINE_OBJS := $(patsubst %.c,build/lint/test/%.o,$(ONLINE_TEST_SRCS))
build/lint/test/%.o: %.c | $(GEN)/version.h
	@mkdir -p $(dir $@)
	$(CC_host) -std=c11 -O1 -D_DEFAULT_SOURCE -I$(GEN) -Ishared/online -isystem third_party/monocypher $(addprefix -I,$(SRC_DIRS)) -isystem $(MGBA)/include $(TEST_SDL) -ffunction-sections -c -o $@ $<
build/lint/test_core: $(LINT_TEST_OBJS)
	$(CC_host) -o $@ $^ -Wl,--gc-sections -Wl,--print-gc-sections -lm
build/lint/test_emu: $(LINT_TEST_EMU_OBJS)
	$(CC_host) -o $@ $^ -Wl,--gc-sections -Wl,--print-gc-sections $(MGBA)/lib/libmgba.a $(shell pkg-config --libs sdl2) -lpthread -lm

build/lint/test_online_transport: $(LINT_TRANSPORT_OBJS)
	$(CC_host) -o $@ $^ -Wl,--gc-sections -Wl,--print-gc-sections $(shell pkg-config --libs sdl2) -lpthread -lm
# (the online tests' link: what they alone reach, the shared dive's wire among it, v19)
build/lint/test_online: $(LINT_ONLINE_OBJS)
	$(CC_host) -o $@ $^ -Wl,--gc-sections -Wl,--print-gc-sections -lm
