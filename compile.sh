#!/bin/bash
APP=${1:-app.c}
bear -- gcc -o app src/${APP} -fpic -DRAYGUI_IMPLEMENTATION -L./raylib-5.5_linux_amd64/lib/ -l:libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11 -I./raylib-5.5_linux_amd64/include