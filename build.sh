#!/bin/sh

gcc src/main.c libs/aes.c libs/sha-256.c -o bin/linkshortener.exe -lws2_32

if [ $? -eq 0 ]; then
    echo "Build successful!"
else
    echo "Build failed."
fi