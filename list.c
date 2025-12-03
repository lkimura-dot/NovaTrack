//  includes
#include	"lab9.h"


//declaring a lock from lab9.h
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;


/*
 ***********************
 *  read task
 ***********************
 */

void  readInsert() 
{
	char ch1, ch2;
	char task_input [200];
	int date_input[2];
	NODE *p = head;

	pthread_mutex_lock(&lock);

	//Enter task
    printf("\nEnter task:");
    if (scanf ("%c%[^\n]%c", &ch1, task_input, &ch2) != 3)
    {
            printf ("task scanf error\n");
            return;
    }

	//If already in list
	while (p != NULL) {
		if (strcmp(p->task, task_input) == 0) {
			printf("Task already inputted, please type a different task.\n");
			return;
		}
		p = p->next;
	}

	//Add date
	 printf("\nNow type in date (Ex: 10 2): ");
        if (scanf ("%d%d", &date_input[0], &date_input[1]) != 2)
        {
                printf ("date scanf error\n");
                return;
        }

	//check for valid date
	 if(date_input[0]>12 || date_input[1] > maxDay[date_input[0]-1] ) { //checks month
            printf("Error, can't type a month higher than 12 or a day higher than 31");
			return;
        }

		insert(task_input, date_input);
		pthread_mutex_unlock(&lock);

}


/*
 ***********************
 *  insert
 ***********************
 */


void insert (char *current_task, int *current_date)
{
  	NODE *temp = (NODE*)malloc(sizeof(NODE));

	if (temp == NULL) { //trouble with malloc
		printf("Sorry we had trouble with malloc");
		return;
	}

	temp->date[0] = current_date[0];
	temp->date[1] = current_date[1];
	strcpy(temp->task, current_task);
	temp->next = NULL;
	temp->prev = NULL;


	if (head == NULL) { //meaning nothing in list
		head = temp;
		return;
	}

	NODE *q = NULL; //q <-- p; q is before p
	NODE *p = head;

	while (p != NULL) { //tranverses months
	if (current_date[0] < p->date[0] || (current_date[0] == p->date[0] && current_date[1] < p->date[1])) { //finds where to add
		break;
	}
	q = p; //sets q to value right before where we are trying to insert new date
	p = p->next; //p is the value after where we want ot insert

		
	}

	if (p == head) { //beginning
		temp->next = head;
		head->prev = temp;
		head = temp;

	}
	else if (p == NULL) { //end
		q->next = temp;
        temp->prev = q;
	}
	else { //middle
		temp->next = p;
		temp->prev = q;
		q->next = temp;
		p->prev = temp;
	}

  
}

/*
 ***********************
 *  Read delete
 ***********************
 */
void readDelete () {
	char delete_input[200];
    char ch1, ch2;

	pthread_mutex_lock(&lock);

    printf("Options:\n");
    showall();
    printf("\nType name of what you would like to delete: ");
    if (scanf ("%c%[^\n]%c", &ch1, delete_input, &ch2) != 3)
    {
        printf ("task scanf error\n");
        return;
    }
	delete(delete_input);
	pthread_mutex_unlock(&lock);
	return;
}

/*
 ***********************
 *  delete
 ***********************
 */
void delete (char *delete_task)
{
	NODE *p= head;

	
	while (p!=NULL) {
		if(strcmp(p->task, delete_task) == 0) {
			break;
		}
		p = p->next;
	}

	if(p == NULL) { //not found in list
		printf("item typed could not be found in list");
	}
	else if(p == head) { //beginning
		head = p->next;
		free(p);
		
	}
	else if (p->next == NULL) { //end
		p->prev->next = NULL;
		free(p);
	}
	else { //middle
		p->prev->next = p ->next;
		p->next->prev = p -> prev;
		free(p);
	}


	return;
}



/*
 ***********************
 *  show all
 ***********************
 */
void showall (void)
{
	NODE *p = head;
	while (p != NULL) {
		printf("%d/%d\t%s\n", p->date[0], p->date[1], p->task);
		p= p->next;

	}

    return;
}

/*
 ***********************
 *  show all BACKWARDS
 ***********************
 */

void showBackwards(NODE *p) {
	if (p == NULL) {
		return;
	}
	showBackwards(p->next);
	printf("%d/%d\t%s\n", p->date[0], p->date[1], p->task);

}


/*
 ***********************
 *  change
 ***********************
 */
void change (void) {
	char change_input[200];
    int newDate_input[2];
	char ch1, ch2;
	pthread_mutex_lock(&lock);
    printf("\nOptions: \n");

    showall();
	printf("What task would you like to change date of? ");
    if (scanf ("%c%[^\n]%c", &ch1, change_input, &ch2) != 3)
    {
		printf ("task scanf error\n");
        return;
    }
	printf("What is the new date? ");
    if (scanf ("%d%d", &newDate_input[0], &newDate_input[1]) != 2)
    {
        printf ("date scanf error\n");
        return;
    }
    if(newDate_input[0]>12 || newDate_input[1] > maxDay[newDate_input[0]-1] ) { //checks month
        printf("Error, can't type a month higher than 12 or a day higher than 31");
        return;
    }

    delete(change_input);
    insert(change_input, newDate_input);
	pthread_mutex_unlock(&lock);
	return;

}

/*
 ***********************
 *  delete all
 ***********************
 */
void deleteAll (NODE *p) {

	if (p == NULL) {
		return;
	}
	deleteAll(p->next);
	free(p);
	p=NULL;
}
