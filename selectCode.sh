#!/bin/bash

find -name testfile.c
if [ $? -ne 0 ]
then
	rm testfile.c
fi

ln -s testfile.c "codeSet/$1.c"
gcc testfile.c -I./include test.out
