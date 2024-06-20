# syntax=docker/dockerfile:1

FROM debian:latest

WORKDIR /app

COPY . .

RUN sudo apt install cmake build-essential gcc g++ make rsync libssl-dev git libsqlite3-0 libsqlite3-dev 

