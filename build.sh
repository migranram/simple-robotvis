#!/bin/bash
APP=${1:-app.c}

mkdir -p out
bear -- gcc -o out/app src/${APP} -fpic -DRAYGUI_IMPLEMENTATION -DGLFW_BUILD_WAYLAND=ON -L./raylib/lib/ -l:libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11 -I./raylib/src