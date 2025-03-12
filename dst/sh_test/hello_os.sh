#!/bin/bash

i=1
t=8

> $2
for line in 'cat $1'
do
	if [ $i -eq $t ]
	then
		cat line >> $2
		t=$((t*4))
	fi

	if [ $i -gt 1024 ]
	then
		i=1024
	fi
	i=$((i+1))
done

	

