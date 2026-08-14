@echo off

@REM : Make a build path if none
mkdir "bs-build"

@REM : Build the main.c programme
gcc main.c -o bs-build/game.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm