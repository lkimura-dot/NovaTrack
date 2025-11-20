//  includes
#include	"lab8.h"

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

	while (fgets(buffer, sizeof(buffer), fp) != NULL) { //checking for spaces ro anyhting other than characters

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
