#!/usr/bin/env sh

if [ $# -ne 1 ]; then
  echo "Error: two arguments required"
  echo "Usage: ./dummydata.sh <host>"
  exit 1
fi

if ! mosquitto_pub --version; then
  echo "mosquitto_pub found"
else
  echo "no mosquitto_pub found"
  exit 1
fi

HOST="$1"
echo "$HOST"
USER_ID="FF:FF:FF:FF:FF:FF"
TOPIC="data/$USER_ID/msg"
USER="m5stack"
PASSWD="coolm5stack"

while true; do
  DUMMYDATA=$(od -An -N2 -d /dev/urandom)
  echo "Publishing data: '$DUMMYDATA', on topic '$TOPIC'"
  mosquitto_pub -h $HOST -t $TOPIC -m '{"dummysensor":'"$DUMMYDATA"'}' -u $USER -P $PASSWD -i $USER_ID
  # sleep 1
done
