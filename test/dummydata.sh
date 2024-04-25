#!/usr/bin/env sh

if ! mosquitto_pub --version; then
  echo "mosquitto_pub found"
else
  echo "no mosquitto_pub found"
  exit 1
fi

HOST="192.168.0.161"
USER_ID="FF:FF:FF:FF:FF:FF"
TOPIC="data/$USER_ID/msg"
USER="m5stack"
PASSWD="coolm5stack"

while true; do
  DUMMYDATA=$(od -An -N2 -d /dev/urandom)
  echo "Publishing data: '$DUMMYDATA', on topic '$TOPIC'"
  mosquitto_pub -h $HOST -t $TOPIC -m '{"dummysensor":'"$DUMMYDATA"'}' -u $USER -P $PASSWD -i $USER_ID
  sleep 1
done
