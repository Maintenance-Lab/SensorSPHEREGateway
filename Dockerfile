# syntax=docker/dockerfile:1

FROM ubuntu:latest

RUN apt update
RUN apt install cmake build-essential gcc g++ make rsync libssl-dev git libsqlite3-0 libsqlite3-dev tree python3 -y
RUN apt clean

WORKDIR /app

COPY ./scripts/install_deps.sh ./scripts/install_deps.sh

# Install dependencies
RUN ./scripts/install_deps.sh

COPY . .

# Compile the project
RUN cmake -S . -B build
RUN cmake --build build -j

CMD ["./scripts/docker_start.sh"]

