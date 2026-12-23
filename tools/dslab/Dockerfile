# Research harness: a DS without a screen, to hear Double Team DS's own sound
# driver play its songs and effects (tools/ds_verify.py). Never part of a release.
FROM debian:trixie
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    build-essential ca-certificates cmake git python3 python3-numpy \
 && rm -rf /var/lib/apt/lists/*
RUN git clone -q https://github.com/melonDS-emu/melonDS /opt/melonDS \
 && git -C /opt/melonDS checkout -q 068ef39083b4983819ee4ee25c748ff4be59f049
COPY hooks.py /opt/dslab/
ARG JOBS
RUN python3 /opt/dslab/hooks.py /opt/melonDS/src/SPU.cpp \
 && cmake -S /opt/melonDS -B /opt/build -DCMAKE_BUILD_TYPE=Release -DBUILD_QT_SDL=OFF \
    -DENABLE_OGLRENDERER=OFF -DENABLE_GDBSTUB=OFF -DENABLE_LTO_RELEASE=OFF \
 && make -C /opt/build -j"${JOBS:-$(nproc)}" core
COPY dshost.cpp /opt/dslab/
RUN g++ -O2 -std=c++17 -DARCHITECTURE_$(uname -m | sed 's/aarch64/ARM64/')=1 -DJIT_ENABLED -I/opt/melonDS/src \
    -o /usr/local/bin/dshost /opt/dslab/dshost.cpp $(find /opt/build -name '*.a') -lpthread -lm
