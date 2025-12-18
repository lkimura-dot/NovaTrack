#!/bin/bash

# Expected Output:
# (Nothing)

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
	echo "insert function works"
else 
	echo "insert function doesn't work, expecting: '10/1	eat food'"
	exit 1
fi

delete_check=$(make lab9_test << EOF
1
eat food
10 4
2
eat food
3
0
EOF
) 

make clean
echo "" > empty_text.txt

delete_match=$(echo "$delete_check" | grep -Po '(^[0-9]+.*[0-9]+.+.*$)')

if [ -n "$delete_match" ]; then
	echo "$delete_match" | sed "s/^/❌ Output contained word: '/; s/\$/'/"
	exit 1
else 
	echo "✅ Output is clear"
	exit 0
fi
