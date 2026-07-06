#!/bin/bash

echo "compiling and linking"
gcc -c lexer.c -o lexer.o
gcc -c main.c -o main.o
gcc main.o lexer.o -o main
echo "done!"
