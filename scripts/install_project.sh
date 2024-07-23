#!/usr/bin/env bash

if [ `id -u` -ne 0 ]; then
	echo "run this script with sudo"
	exit
fi

apt install -y cmake build-essential gcc g++ make rsync libssl-dev git libsqlite3-0 libsqlite3-dev

./scripts/install_deps.sh

cmake -S . -B build
cmake --build build
sudo cmake --build build --target install

echo "Installing Unit files"

echo "reloading daemons"
systemctl daemon-reload

echo "starting/restarting services"
systemctl restart cache.service
systemctl restart forward.service

echo "Finished installing"

