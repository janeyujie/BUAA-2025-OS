#!/bin/bash

if [ $# -eq 0 ]
then
	cat stderr.txt
fi

if [ $# -eq 1 ]
then
	i="$1"
	i=$(($i+'$p'))
	echo $i
	sed -n '$i,$p' stderr.txt
fi

if [ $# -eq 2 ]
then
	sed -n '$1,$2p' stderr.txt
fi
