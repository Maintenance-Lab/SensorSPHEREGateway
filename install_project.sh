#!/usr/bin/env bash

if [ `id -u` -ne 0 ]; then
	echo "run this script with sudo"
	exit
fi

echo "Installing Unit files"

cp systemd/cache.service /etc/systemd/system/
cp systemd/forward.service /etc/systemd/system/

echo "reloading daemons"
systemctl daemon-reload

echo "Finished installing"

