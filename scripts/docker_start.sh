#!/usr/bin/env bash

./build/apps/cache ./config/docker/sensorsphere.conf &
./build/apps/forward ./config/docker/sensorsphere.conf 


