#!/bin/bash

if [ $# -eq 0 ]
then
	cat stderr.txt
fi

if [ $# -eq 1 ]
then
	p='$p'
	sed -n "$1,$p" stderr.txt
fi

if [ $# -eq 2 ]
then
	i=$(($2-1))
	p='p'	
	sed -n "$1,$i$p" stderr.txt
fi
