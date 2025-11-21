//  includes
#include	"lab9.h"

//Global Declarations
int maxDay[12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; //max numbers Jan-Dec

//Global variable
NODE *head = NULL;


/*
 ***********************
 *  main
 ***********************
 */
int
main (int argc, char *argv[])
{
	int option;
	pthread_t thread;
	

	if (argc < 3)
	{
		printf("Missing arguments, include txt and binary\n");
		return 1;
	}

	read_file (argv[1]);

	pthread_create(&thread, NULL, save_to_binary_thread, (void *)argv[2]);
	while (1)
	{

		printf("\nPick a choice:\n1. Insert\n2. Delete\n3. Show All Backwards\n4. Change\n0. Exit\n");
		if (scanf ("%d", &option) != 1)
		{
			printf ("option error\n");
			return 0;
		}

		switch (option)
		{
			case 1:
				readInsert();
				break;

			case 2:
				readDelete ();
				break;

			case 3:
				showBackwards (head);
				break;
			case 4:
				change ();
				break;

			case 0:
				printf ("exit\n");

				pthread_join(thread,NULL);
				save_file(argv[1]);
				deleteAll(head);
				return 0;

			default:
				printf ("wrong option\n");
		}

	}

}
