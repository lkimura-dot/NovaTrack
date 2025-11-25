//  includes
#include	"lab9.h"


//declaring the lock/unlock
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
	char temp_task[LEN];
	int temp_date[2];
}TempInfo;


void read_file(char *fName) {
	FILE *fp = fopen(fName,"r");
	TempInfo tempData;
	char buffer[LEN + 20]; //Need for printing, having a tab (Ex: do hw		3/19)

	if (fp == NULL) { //no file to read, aka: error
		printf("\nError with file being opened (read file)\n");
		return;
	}

	while (fgets(buffer, sizeof(buffer), fp) != NULL) { //checking for spaces or anything other than characters

		buffer[strcspn(buffer, "\n")] = 0; //removing any \n

		if (sscanf(buffer, " %d/%d %[^\n]",&tempData.temp_date[0], &tempData.temp_date[1], tempData.temp_task)==3) {
                insert(tempData.temp_task, tempData.temp_date);
                }
	}
	
	fclose(fp);
	printf("Current Tasks:\n");
	showall();
	return;
}


void save_file (char *fName) {
	FILE *fp = fopen(fName, "w");

	NODE *tempSaving = head;

	if (fp == NULL) {
		printf("\nError with file being opened (write file)\n");
		return;
	}

	while (tempSaving != NULL) {
		fprintf(fp, " %d/%d %s\n", tempSaving->date[0], tempSaving->date[1], tempSaving->task);
		tempSaving = tempSaving->next;
	}

	printf("Succesfully saved all info into %s file\n", fName);

}

void read_binary (char *fName) {
	FILE *fp = fopen(fName,"rb");
	NODE *tempNode;

	if (fp == NULL) {

	printf("Could not open binary file\n");
	return;
	}

	while (fread(&tempNode, sizeof(NODE), 1, fp) == 1) {
		printf("%d/%d\t%s\n", tempNode -> date[0], tempNode -> date[1], tempNode -> task);
	}
	fclose(fp);
		printf("Binary file read  \n");


}

void *save_binary(void *arg) {
	
	char *fName = (char*) arg;
	FILE *fp = fopen(fName , "wb");

	NODE *currSave;

	while (1) { //see if exited func

		sleep(15);

		if(fp ==NULL) {
            printf("binary file could not be opened\n");
            return NULL;
        }
		pthread_mutex_lock(&lock);
		currSave = head; //gets head of binary 15 sec
        while (currSave != NULL) {
                if(fwrite(currSave, sizeof(NODE), 1, fp) != 1) {
                        printf("Node could not be written into binary\n");
                        fclose(fp);
                        return NULL;

                }
                currSave = currSave-> next;
        }

		pthread_mutex_unlock(&lock);
		printf("\nData uploaded to binary \n");
	}
	fclose(fp);
	return NULL;

}


