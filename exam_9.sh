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
	
	sed -n "$1,$2p" stderr.txt
fi
