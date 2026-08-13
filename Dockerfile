# syntax=docker/dockerfile:1

FROM alpine:3.20

#https://wiki.alpinelinux.org/wiki/GCC
RUN apk update
RUN apk add --no-cache gcc g++ cmake musl-dev bash git make python3 openssl openssl-dev pkgconfig libsasl zstd tzdata

WORKDIR /app

COPY external/mongo-cxx-driver external/mongo-cxx-driver

COPY external/paho.mqtt.cpp external/paho.mqtt.cpp

COPY ./scripts/install_deps.sh ./scripts/install_deps.sh

COPY ./scripts/docker_start.sh ./scripts/docker_start.sh

RUN chmod +x scripts/install_deps.sh scripts/docker_start.sh && sed -i 's/\r$//' scripts/install_deps.sh scripts/docker_start.sh

# Install dependencies
RUN ./scripts/install_deps.sh

# Copy files nescessary for compilation of main software
COPY CMakeLists.txt CMakeLists.txt
COPY config.h.in config.h.in
COPY external external
COPY src src
COPY apps apps
COPY test test

# Compile the project
RUN cmake -S . -B build-docker -DENABLE_TESTS=OFF -DENABLE_BENCHMARKS=OFF
RUN cmake --build build-docker -j

CMD ["./scripts/docker_start.sh"]

