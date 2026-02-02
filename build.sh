#!/bin/sh
set -eu
gcc -lSDL3 -ggdb -Wall -Wextra -pedantic -shared -o sdl_test.so sdl_test.c
gcc -lSDL3 -ggdb -Wall -Wextra -pedantic -o sdlscreen sdlscreen.c
