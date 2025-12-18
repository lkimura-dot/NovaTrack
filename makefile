lab1:	lab1.c
	gcc -o lab1 lab1.c
	./lab1

lab2:	lab2.c
	gcc -o lab2 lab2.c
	./lab2

lab3:	lab3.c
	gcc -o lab3 lab3.c
	./lab3

lab4:	lab4.c
	gcc -o lab4 lab4.c
	./lab4

lab5:	lab5.c
	gcc -o lab5 lab5.c
	./lab5

lab6:	lab6.c
	gcc -o lab6 lab6.c
	./lab6

lab7:	main.c list.c file.c
	gcc -o lab7 main.c list.c file.c
	./lab7 x

lab7_test:	main.c list.c file.c
	gcc -o lab7 main.c list.c file.c
	./lab7 empty_text.txt

lab8:	main.c list.c file.c
	gcc -o lab8 main.c list.c file.c
	./lab8 x

lab8_test:	main.c list.c file.c
	gcc -o lab8 main.c list.c file.c
	./lab8 empty_text.txt

lab9:	main.c list.c file.c
	gcc -o lab9 main.c list.c file.c -lpthread
	./lab9 x y

lab9_test:	main.c list.c file.c
	gcc -o lab9 main.c list.c file.c -lpthread
	./lab9 empty_text.txt empty_bin.bin

# The clean command has been added by TA
clean:
	@ rm -f lab3 lab4 lab5 lab6 lab7 lab8 lab9 empty_text empty_bin x y
