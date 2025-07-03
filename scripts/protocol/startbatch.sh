#!/usr/bin/env bash

HOST="$1"
all=("$@")
macs=("${all[@]:1}")

echo "HOST: $HOST"
# echo "mac addrs:" "${macs[@]}"
DOC=$(echo "${macs[@]}" | tr ' ' '\n' | jq --raw-input . | jq --slurp --compact-output '{units: .}')
echo "$DOC"
mosquitto_pub --topic 'interface/startBatch' -m "$DOC" -h "$HOST" && echo "published successfully"

