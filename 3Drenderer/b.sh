#!/usr/bin/env bash


if clang *.c -o m glad/src/gl.c -Iglad/include -lglfw -ldl -lm; then
	./m
else
	echo "Failed to compile! It has Error!"
fi
