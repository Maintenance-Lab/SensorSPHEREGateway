#!/bin/bash

SOURCE=./
TARGET="192.168.0.161"
USER=lab-server
DEPL_DIR=/home/$USER/dataspheregateway/
DEST=$USER@$TARGET:$DEPL_DIR
rsync -avr --exclude-from ./.rsyncignore ./ $DEST