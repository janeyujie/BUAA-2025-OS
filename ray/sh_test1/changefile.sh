#!/bin/bash
a=1
while [ $a -le 100 ]
do
	file_name="file$a"
	newfile="newfile$a"
	if [ $a -gt 70 ]	   #if loop variable is greater than 70
	then
	rm -r $file_name

	elif [ $a -gt 40 ]         # else if loop variable is great than 40
	then
	mv $file_name $newfile

	fi
	           #don't forget change the loop variable
	let a=a+1
done
