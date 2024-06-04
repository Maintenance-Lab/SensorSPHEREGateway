#!/usr/bin/env bash

if [ `id -u` -ne 0 ]; then
	echo "run this script with sudo"
	exit
fi

echo "Installing Unit files"

echo "reloading daemons"
systemctl daemon-reload

echo "starting/restarting services"
systemctl restart cache.service
systemctl restart forward.service

echo "Finished installing"

