#!/bin/bash
instr="s/$2/$3/g"
sed -i $instr $1  
