@echo off

if not exist build mkdir build

cd build

cl ../main.c /Od /Zo /Z7 /link

cd ..

