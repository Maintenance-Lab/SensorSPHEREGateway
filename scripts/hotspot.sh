#!/usr/bin/env bash

echo "Initializing Hotspot"

echo "Connecting wlx30de4b57c2a8 to Datalab_WIFI"
sudo nmcli device wifi connect Datalab_WIFI password SAM_ADMIN ifname wlx30de4b57c2a8

echo "Creating hotspot sensprspheregateway"
sudo nmcli device wifi hotspot con-name sensorspheregateway ssid sensorspheregateway band bg password hahahihi ifname wlan0

