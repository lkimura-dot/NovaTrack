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

output=$(make lab9_test << EOF
1
write stuff
2 30
3
0
EOF
)

make clean
echo "" > empty_text.txt

match=$(echo "$output" | grep -Po '(2.*30(.)+write stuff)')

if [ -n "$match" ]; then
	echo "$match" | sed "s/^/❌ Output contained invalid date for february: '/; s/\$/'/"
	exit 1
else 
	echo "✅ Output is clear"
	exit 0
fi
