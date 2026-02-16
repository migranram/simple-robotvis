#!/bin/bash

FOR_WEB="${1:-0}"

cd raylib/src
 
if [ "$FOR_WEB" -eq 1 ]; then
    echo "Building raylib for WEB"
    emcc -c rcore.c -Os -Wall -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2
    emcc -c rshapes.c -Os -Wall -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2
    emcc -c rtextures.c -Os -Wall -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2
    emcc -c rtext.c -Os -Wall -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2
    emcc -c rmodels.c -Os -Wall -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2
    emcc -c raudio.c -Os -Wall -DPLATFORM_WEB

    emar rcs libraylib_web.a rcore.o rshapes.o rtextures.o rtext.o rmodels.o raudio.o
else
    echo "Building raylib for Linux"
   make PLATFORM=PLATFORM_DESKTOP GLFW_LINUX_ENABLE_WAYLAND=TRUE
fi

cd ..
mkdir -p lib

mv src/libraylib.a lib/libraylib_web.a 2>/dev/null || true
mv src/libraylib.a lib/ 2>/dev/null || true
