#include	"lab9.h"

//Global lock
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;


//used in read_file
typedef struct { 
	char temp_task[LEN];
	int temp_date[2];
} TempInfo;

/*
 ***********************
 *   Read File
 ***********************
 */
void read_file(char *fTxt) { //funct used to get info from txt file
	FILE *fp = fopen(fTxt,"r");
	TempInfo tempData;
	char buffer[LEN + 20]; //Need for printing, having a tab (Ex: do hw		3/19)

	if (fp == NULL) {
		printf("\nError with text file being opened\n");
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

/*
 ***********************
 *  Save Files
 ***********************
 */
void save_file (char *fTxt) { //When exiting program (Pressing 0), this function runs
	FILE *fp = fopen(fTxt, "w");

	NODE *tempSaving = head;

	if (fp == NULL) {
		printf("\nError with opening txt file\n");
		return;
	}

	while (tempSaving != NULL) {
		fprintf(fp, " %d/%d %s\n", tempSaving->date[0], tempSaving->date[1], tempSaving->task);
		tempSaving = tempSaving->next;
	}

	printf("Succesfully saved all info into %s file\n", fTxt);

}

/*
 ***********************
 *  Read + Shows Binary
 ***********************
 */
void readBinary (char *fBin) { //when 5 is pressed shows all data in binary file
	FILE *fp = fopen(fBin,"rb");
		
	if (!fp) {
		printf("the binary file could not be opened\n");
	}

	int date[2];
	char task[LEN];

	printf("Contents within binary file: \n");

	while (fread(date, sizeof(date), 1, fp) == 1 && fread(task, sizeof(task),1, fp) == 1) { //reads fp, put in temp
		printf(" %d/%d %s\n", date[0], date[1], task);
	}

	fclose(fp);
}

/*
 ***********************
 *  Save To Binary (every 15 sec)
 ***********************
 */
void *saveBinary(void *arg) { //Thread executes this function, runs every 15 seconds and saves new info into binary
	char *fName = (char *)arg;
	FILE *fp;
	NODE *tempSaveAll;

	while(1) {
		sleep(15);
		
		pthread_mutex_lock(&lock);
		fp = fopen(fName, "wb");
        if (!fp) {
            printf("error with opening binary file\n");
            pthread_mutex_unlock(&lock);
            sleep(15);
            continue;
			}

		tempSaveAll = head;

        while (tempSaveAll != NULL) {
            fwrite(tempSaveAll->date, sizeof(tempSaveAll->date), 1, fp);
            fwrite(tempSaveAll->task, sizeof(tempSaveAll->task), 1, fp);
            tempSaveAll = tempSaveAll->next;
        }

        fclose(fp);
        pthread_mutex_unlock(&lock);

        printf("Saved binary file.\n");

	}
}
