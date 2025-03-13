#!/bin/bash

mkdir codeSet
files="code/*.sy"
for file in $files
do
	echo $file>a
	awk -F'/' '{print $2}' a>b
	filename=$(awk -F'.' '{print $1}' b)
	echo $filename	
	sed -e '1i\#include"include/libsy.h"' -e 's/getInt/getint/g' $file >"codeSet/$filename.c"
done
rm a b
