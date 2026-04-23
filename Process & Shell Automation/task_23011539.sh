#!/bin/bash

Name=$1
ID=$2
dirname="assignment_$ID"

mkdir -p $dirname
echo "Directory $dirname created"

#Student Info FIle

echo "Student Name: $Name" > $dirname/info_$ID.txt

echo "Student ID: $ID" >> $dirname/info_$ID.txt

echo "Course: Operating Systems" >> $dirname/info_$ID.txt

#System Info File

echo "Current User: $(whoami)" > $dirname/system_$ID.txt

echo "Current Date: $(date)" >> $dirname/system_$ID.txt

echo "Current Directory: $(pwd)" >> $dirname/system_$ID.txt

echo "Running Proccess: $(ps | wc -l)" >> $dirname/system_$ID.txt

#Message

echo "Wassup!, My Name Is: $Name" > $dirname/message_$ID.txt
echo "My ID Is: { $ID} " >> $dirname/message_$ID.txt

echo "This Assignment demonstrates process creation using fork() and exec() in Linux." >> $dirname/message_$ID.txt

echo "Files Generated Successfully!"
