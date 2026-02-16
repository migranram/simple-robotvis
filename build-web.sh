#!/bin/bash
mkdir -p out
emcc -o out/game.html src/pointcloud.c -Os -Wall -lraylib_web -I. -I./raylib/src/ -L. -L./raylib/lib/ -s USE_GLFW=3 -s ASYNCIFY --shell-file ./raylib/src/minshell.html -DPLATFORM_WEB -DRAYGUI_IMPLEMENTATION