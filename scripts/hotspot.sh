#!/usr/bin/env bash

WIFI_SSID="Datalab_WIFI"
WIFI_PASS="SAM_ADMIN"
WIFI_IFACE="wlx30de4b57c2a8"

HOTSPOT_SSID="sensorspheregateway"
HOTSPOT_PASS="hahahihi"
HOTSPOT_IFACE="wlan0"

echo "Initializing Hotspot"

echo "Connecting $WIFI_IFACE to $WIFI_SSID"
sudo nmcli device wifi connect $WIFI_SSID password $WIFI_PASS ifname $WIFI_IFACE

echo "Creating hotspot $HOTSPOT_SSID"
sudo nmcli device wifi hotspot con-name $HOTSPOT_SSID ssid $HOTSPOT_SSID band bg password $HOTSPOT_PASS ifname $HOTSPOT_IFACE

