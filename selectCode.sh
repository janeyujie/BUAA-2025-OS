#!/bin/bash

find -name "testfile.c"
if [ $? -eq 0 ]
then
	rm testfile.c
fi

ln -s "codeSet/$1.c" testfile.c
gcc testfile.c -I./include -o test.out
