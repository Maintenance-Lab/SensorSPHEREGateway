#!/usr/bin/env bash

if [ `id -u` -ne 0 ]; then
    echo "run this script with sudo"
    exit 1
fi

if [ $# -ne 2 ]; then
  echo "Error: two arguments required"
  echo "Usage: $0 <wifi-iface> <hotspt-iface>"
  exit 1
fi

WIFI_SSID="Datalab_WIFI"
WIFI_PASS="SAM_ADMIN"
WIFI_IFACE="$1"

HOTSPOT_SSID="sensorspheregateway"
HOTSPOT_PASS="hahahihi"
HOTSPOT_IFACE="$2"

echo "Initializing Hotspot"

echo "Connecting $WIFI_IFACE to $WIFI_SSID"
nmcli device wifi connect $WIFI_SSID password $WIFI_PASS ifname $WIFI_IFACE

echo "Creating hotspot $HOTSPOT_SSID"
nmcli device wifi hotspot con-name $HOTSPOT_SSID ssid $HOTSPOT_SSID band bg password $HOTSPOT_PASS ifname $HOTSPOT_IFACE

