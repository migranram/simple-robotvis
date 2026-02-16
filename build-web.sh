#!/bin/bash
APP=${1:-app.c}

mkdir -p out
emcc -o out/game.html src/${APP} -Os -Wall -lraylib_web -I. -I./raylib/src/ -L. -L./raylib/lib/ -s USE_GLFW=3 -s ASYNCIFY --shell-file ./raylib/src/minshell.html -DPLATFORM_WEB -DRAYGUI_IMPLEMENTATION