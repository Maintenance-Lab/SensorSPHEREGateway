# syntax=docker/dockerfile:1

FROM ubuntu:latest

RUN apt update
RUN apt install cmake build-essential gcc g++ make libssl-dev git libsqlite3-0 libsqlite3-dev python3 -y
RUN apt clean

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

