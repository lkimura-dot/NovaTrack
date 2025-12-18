#!/bin/bash

# Expected Output:
# 1/25	draw other things
# 3/15	write stuff

touch empty_text.txt
touch empty_bin.bin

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

make lab9_test << EOF
1
write stuff
3 15
1
draw other things
1 25
0
EOF

make clean
sleep .1
output=$(cat empty_text.txt)

trunc=$(echo "$output" | tr '\n' '-')

bad_match=$(echo "$trunc" | grep -Po '(3.*15.+write stuff.*-.*1.*25.+draw other things)')
match=$(echo "$trunc" | grep -Po '(1.*25.+draw other things.*-.*3.*15.+write stuff)')

bad_match=$(echo "$bad_match" | tr '-' '\n')
match=$(echo "$match" | tr '-' '\n')

echo "" > empty_text.txt

if [ -n "$bad_match" ]; then
	echo "$bad_match" | sed "s/^/❌ Output not in date order: '/; s/\$/'/"
	exit 1
elif [ -n "$match" ]; then
	echo "$match" | sed "s/^/✅ Output is in date order: '/; s/\$/'/"
	exit 0
else 
	echo "❌ Output is clear, values not saved to file"
	exit 1
fi

