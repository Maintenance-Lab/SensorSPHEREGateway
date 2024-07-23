# syntax=docker/dockerfile:1

FROM ubuntu:latest

WORKDIR /app

COPY . .

RUN apt update
RUN apt install cmake build-essential gcc g++ make rsync libssl-dev git libsqlite3-0 libsqlite3-dev tree python3 -y

# Install dependencies
RUN ./scripts/install_deps.sh

# Compile the project
RUN cmake -S . -B build
RUN cmake --build build -j

CMD ["./build/apps/cache"]

