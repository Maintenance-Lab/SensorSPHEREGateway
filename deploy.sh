#!/bin/bash

SOURCE=./
TARGET="192.168.0.6"
USER=maintenance-lab-pi
DEPL_DIR=/home/$USER/sensorspheregateway/
DEST=$USER@$TARGET:$DEPL_DIR
rsync -avr --exclude-from ./.rsyncignore ./ $DEST