#!/bin/bash

# Expected Output:
# 10/1	eat food

make clean

insert_check=$(make lab9_test << EOF
1
eat food
10 1
3
0
EOF
) 

make clean
echo "" > empty_text.txt

insert_match=$(echo "$insert_check" | grep -Po '(10.*1(.)+eat food)')

if [ -n "$insert_match" ]; then
	echo "✅ Output contained word(s): '$insert_match'"
	exit 0
else 
	echo "❌ Output is clear, basic insert failed"
	exit 1
fi
