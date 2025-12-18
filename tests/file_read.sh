#!/bin/bash

# Expected Output:
# 10/1	eat food

touch empty_text.txt
touch empty_bin.bin

make clean

make lab9_test << EOF
1
eat food
10 1
0
EOF

make clean


output=$(make lab9_test << EOF
3
0
EOF
)

make clean

sleep .1
testing=$(cat empty_text.txt)
echo "$testing"

echo "" > empty_text.txt

match=$(echo "$output" | grep -Po '(10.*1(.)+eat food)')

if [ -n "$match" ]; then
	echo "read successfully from a file"
else 
	echo "Did not read successfully from a file"
	exit 1
fi
