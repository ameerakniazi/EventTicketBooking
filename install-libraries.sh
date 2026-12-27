#!/bin/bash
# run this once before using make
# usage: bash install-libraries.sh

if command -v pacman > /dev/null; then
    # MSYS2 on Windows (open the UCRT64 terminal)
    pacman -S --needed make mingw-w64-ucrt-x86_64-gcc
else
    # WSL or Ubuntu
    sudo apt-get install make g++-mingw-w64-x86-64
fi
