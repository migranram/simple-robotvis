#!/bin/bash

cd raylib/src && make PLATFORM=PLATFORM_DESKTOP GLFW_LINUX_ENABLE_WAYLAND=TRUE
cd ..
mkdir -p lib
mv src/libraylib.a lib/