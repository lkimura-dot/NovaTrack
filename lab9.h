//
//      CSEN 11, Fall 25
//      Lab 7: Added multiple files
//      <Lauren Kimura>
//

//  includes
#ifndef HDR_VAR
#define HDR_VAR
#include	<stdio.h>
#include	<string.h>
#include	<stdlib.h>
#include	<unistd.h>
#include	<pthread.h>

// defines
#define LEN 200





//Global linked-list
typedef struct node {
	char	task[LEN];
	int		date[2];
	struct	node *next;
	struct	node *prev;
} NODE;
 
//global variables in main
extern NODE *head;
extern int maxDay[12];

// functions
int		main (int argc, char *argv[]);
void	readInsert	(void);
void	insert (char *current_task, int *current_date);
void	delete (char *delete_task);
void	readDelete(void);
void	change(void); 
void	showall (void);
void	read_file(char *fName);
void	save_file(char *fName);
void	deleteAll();
void	showBackwards();
void	read_binary(char *fName);
void	save_binary(char *fName);
void	*save_to_binary_thread(void *arg);



#endif
