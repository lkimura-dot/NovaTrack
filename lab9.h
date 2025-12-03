//
//      CSEN 11, Fall 25
//      Lab 9: Added a binary file, two new functions saveBinary and readBinary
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

//Global initializer of lock
extern pthread_mutex_t lock;

// functions
int		main (int argc, char *argv[]);
void	readInsert	(void);
void	insert (char *current_task, int *current_date);
void	delete (char *delete_task);
void	readDelete(void);
void	change(void); 
void	showall (void);
void	read_file(char *fTxt);
void	save_file(char *fTxt);
void	deleteAll();
void	showBackwards();
void	readBinary(char *fBin);
void	*saveBinary(void *arg);


#endif
