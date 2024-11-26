# syntax=docker/dockerfile:1

FROM alpine:3.20

#https://wiki.alpinelinux.org/wiki/GCC
RUN apk update
RUN apk add --no-cache gcc g++ cmake musl-dev bash git make python3 openssl openssl-dev pkgconfig libsasl zstd sqlite-dev

ENV OPENSSL_ROOT_DIR=/usr
ENV OPENSSL_LIBRARIES=/usr/lib

WORKDIR /app

COPY external/mongo-cxx-driver external/mongo-cxx-driver

COPY external/paho.mqtt.cpp external/paho.mqtt.cpp

COPY ./scripts/install_deps.sh ./scripts/install_deps.sh

# Install dependencies
RUN ./scripts/install_deps.sh

COPY . .

# Compile the project
RUN cmake -S . -B build -DENABLE_TESTS=OFF
RUN cmake --build build -j

CMD ["./scripts/docker_start.sh"]

