/*
* Name: stdmanagement.c
* Purpose: Handles student details (name, roll number, marks, courses),
* enabling operations like adding new students, finding by roll number,
* Updating Entry, and Deleting records.
* Author: Faseeh-Ur-Rehman
*/

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<ctype.h>

#ifdef _WIN32
    #include<Windows.h>
#else
    #include<unistd.h>
#endif

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

#define DEBUG 0
#define SECURITY_KEY "0000";
struct Course{
    char courseName[99];
    char grade[3];
};
struct Student{
    char name[50];
    char rollNumber[13];
    struct Course course[8];
};

bool createNewEntry();
bool retrieveAllEntries();
bool retrieveOneEntry();
bool updateEntry();
bool deleteOneEntry();
bool deleteAllEntries();

int main(void){

    FILE* fptr;
    fptr = fopen("stdRecords.txt","a");
    if(fptr == NULL){
        printf("ERROR in READING/WRITING FILE");
        exit(EXIT_FAILURE);
    }
    fclose(fptr);

    int choice;
    bool isRunning = true;

    do{
    printf(ANSI_COLOR_MAGENTA"Input Number for Choice \n"
            "1 - To Create New Entry\n"
            "2 - To Retrieve All Entries\n"
            "3 - To Retrieve One Entry\n"
            "4 - To Update One Entry\n"
            "5 - To Delete One Entry\n"
            "6 - To Delete All Entries\n"
            "Any Other Key To EXIT\n"
        "Enter Your Choice: "ANSI_COLOR_RESET);

        if(!(scanf("%d",&choice))){
            printf("ERROR: INVALID CHOICE");
            EXIT_FAILURE;
        }

        switch(choice){
            case 1:
                if(createNewEntry())
                    printf(ANSI_COLOR_GREEN"New Entry Added Successfully\n"ANSI_COLOR_RESET);
                else
                    printf(ANSI_COLOR_RED"ERROR: Could Not Add New Entry\n"ANSI_COLOR_RESET);

                #ifdef _WIN32
                    Sleep(1000);
                    system("cls");
                #else
                    sleep(10);
                    system("clear");
                #endif

                break;
            case 2:
                if(retrieveAllEntries())
                    printf(ANSI_COLOR_GREEN"All Entries Retrieved Successfully\n"ANSI_COLOR_RESET);
                else
                    printf(ANSI_COLOR_RED"ERROR: Could Not Retrieve All Entries\n"ANSI_COLOR_RESET);

                break;
            case 3:
                if(retrieveOneEntry())
                    printf(ANSI_COLOR_GREEN"Entry Retrieved Successfully\n"ANSI_COLOR_RESET);
                else
                    printf(ANSI_COLOR_RED"ERROR: Could Not Retrieve Entry\n"ANSI_COLOR_RESET);
                break;
            case 4:
                if(updateEntry())
                    printf(ANSI_COLOR_GREEN"Entry Updated Successfully\n"ANSI_COLOR_RESET);
                else
                    printf(ANSI_COLOR_RED"ERROR: Could Not Update The Entry\n"ANSI_COLOR_RESET);
                break;
            case 5:
                if(deleteOneEntry())
                    printf(ANSI_COLOR_GREEN"Entry Deleted Successfully\n"ANSI_COLOR_RESET);
                else
                    printf(ANSI_COLOR_RED"ERROR: Could Not Delete Entry\n"ANSI_COLOR_RESET);

                #ifdef _WIN32
                    Sleep(1000);
                    system("cls");
                #else
                    sleep(10);
                    system("clear");
                #endif

                break;
            case 6:
                if(deleteAllEntries())
                    printf(ANSI_COLOR_GREEN"All Entries Deleted Successfully\n"ANSI_COLOR_RESET);
                else
                    printf(ANSI_COLOR_RED"ERROR: Could Not Delete All Entries\n"ANSI_COLOR_RESET);

                #ifdef _WIN32
                    Sleep(1000);
                    system("cls");
                #else
                    sleep(10);
                    system("clear");
                #endif

                break;
            default:
                printf(ANSI_COLOR_CYAN"Exiting Program! BYE!\n"ANSI_COLOR_RESET);
                isRunning = false;
                break;

        }


    }while(isRunning);

    exit(EXIT_SUCCESS);
}

bool createNewEntry() {
    FILE* fptr = fopen("stdRecords.txt", "a");
    if (fptr == NULL) {
        printf("ERROR: Could Not Open File\n");
        return false;
    }

    struct Student s;
    int courseCount;

    //The strcspn() function searches for the first occurrence in a string
    //of any of the specified characters and returns the length of the string up to that point
    printf("Enter Student Name: ");
    getchar();
    //fgets() stores the input into a character array and stops reading when it reaches,
    //a newline character, the specified number of characters, or EOF(end-of-file)
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    // I have to add a check so that the Roll Numbers of DATA do not match
    printf("Enter Roll Number (FA00-BCS-000): ");
    fgets(s.rollNumber, sizeof(s.rollNumber), stdin);
    s.rollNumber[strcspn(s.rollNumber, "\n")] = '\0';

    printf("How many courses? (max 8): ");
    scanf("%d", &courseCount);
    getchar();

    if(courseCount > 8) courseCount = 8;
    if(courseCount < 0) courseCount = 0;

    for (int i = 0; i < courseCount; i++) {
        printf("Enter Course %d Name: ", i + 1);
        fgets(s.course[i].courseName, sizeof(s.course[i].courseName), stdin);
        s.course[i].courseName[strcspn(s.course[i].courseName, "\n")] = '\0';

        printf("Enter Grade for %s: ", s.course[i].courseName);
        fgets(s.course[i].grade, sizeof(s.course[i].grade), stdin);
        s.course[i].grade[strcspn(s.course[i].grade, "\n")] = '\0';

        getchar();
    }

    fprintf(fptr, "%s ", s.rollNumber);
    fprintf(fptr, "%s ", s.name);

    // Print Course and Corresponding Grades
    if(courseCount == 0)
        fprintf(fptr,"NULL\n");

    for (int i = 0; i < courseCount; i++) {
        fprintf(fptr, "%s-%s ", s.course[i].courseName, s.course[i].grade);
    }
    fprintf(fptr, "\n");

    #ifdef _WIN32
        Sleep(1000);
    #else
        sleep(10);
    #endif

    fclose(fptr);
    return true;
}


bool retrieveAllEntries(){
    FILE* fptr = fopen("stdRecords.txt","r");
    if(fptr == NULL){
        printf("ERROR: Could Not Open FIle");
        return false;
    }
    char line[1000];
    while(fgets(line, sizeof(line),fptr)){
        printf("%s",line);
    }
    fclose(fptr);
    return true;
}

bool retrieveOneEntry(){
    FILE* fptr = fopen("stdRecords.txt","r");
    if(fptr == NULL){
        printf("ERROR: Could Not Open FIle");
        return false;
    }

    printf("Enter Roll Number (FA00-BCS-000): ");
    char* rollNum = malloc(14 * sizeof(char));
    scanf("%13s",rollNum);
    rollNum[13] ='\0';

    #if DEBUG
    printf("Roll Number: %s\n",rollNum);
    #endif

    char temp_rollNum[13];
    temp_rollNum[13] = '\0';
    int lineNum = 1;
    bool found = false;

    while(fgets(temp_rollNum ,sizeof(temp_rollNum) ,fptr)){

        #if DEBUG
        printf("Line: %s\n",temp_rollNum);
        #endif

        if(!(strncmp(temp_rollNum , rollNum,12))){
            found = true;
            break;
        }

        char nextLine;
        while((nextLine = fgetc(fptr))!='\n' && nextLine != EOF);

        lineNum++;
    }
    if(!found) return false;

    #if DEBUG
    printf("Line Number: %d\n",lineNum);
    #endif

    rewind(fptr);

    char line[1000];
    int i = 1;

    while(fgets(line , sizeof(line), fptr)){
        if(i == lineNum){
            printf("%s",line);
        }
        i++;
    }

    free(rollNum);
    fclose(fptr);
    return true;
}

bool updateEntry() {
    FILE* fptr = fopen("stdRecords.txt", "r");
    if (fptr == NULL) {
        printf("ERROR: Could Not Open File\n");
        return false;
    }

    char rollNum[14];
    printf("Enter Roll Number (FA00-BCS-000): ");
    scanf("%13s", rollNum);

    FILE* fptrTemp = fopen("tempFile.txt", "w");
    if (fptrTemp == NULL) {
        printf("ERROR: Could Not Create Temp File\n");
        fclose(fptr);
        return false;
    }

    char line[1000];
    bool found = false;

    while (fgets(line, sizeof(line), fptr)) {
        if (!strncmp(line, rollNum, strlen(rollNum))) {
            found = true;
            printf("Existing Record:\n%s\n", line);

            struct Student s;
            strcpy(s.rollNumber, rollNum);

            getchar();
            printf("Enter New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';

            int courseCount;
            printf("How many courses (max 8): ");
            scanf("%d", &courseCount);
            getchar();

            if (courseCount > 8) courseCount = 8;
            for (int i = 0; i < courseCount; i++) {
                printf("Enter Course %d Name: ", i + 1);
                fgets(s.course[i].courseName, sizeof(s.course[i].courseName), stdin);
                s.course[i].courseName[strcspn(s.course[i].courseName, "\n")] = '\0';

                printf("Enter Grade for %s: ", s.course[i].courseName);
                fgets(s.course[i].grade, sizeof(s.course[i].grade), stdin);
                s.course[i].grade[strcspn(s.course[i].grade, "\n")] = '\0';
            }


            fprintf(fptrTemp, "%s %s ", s.rollNumber, s.name);
            for (int i = 0; i < courseCount; i++) {
                fprintf(fptrTemp, "%s-%s ", s.course[i].courseName, s.course[i].grade);
            }
            fprintf(fptrTemp, "\n");
        } else {
            fputs(line, fptrTemp); // copy unchanged
        }
    }

    fclose(fptr);
    fclose(fptrTemp);

    if (!found) {
        printf("No record found for roll number %s\n", rollNum);
        remove("tempFile.txt");
        return false;
    }

    remove("stdRecords.txt");
    rename("tempFile.txt", "stdRecords.txt");
    return true;
}


bool deleteOneEntry(){
    FILE* fptr = fopen("stdRecords.txt","r");
    if(fptr == NULL){
        printf("ERROR: Could Not Open FIle");
        return false;
    }

    printf("Enter Roll Number (FA00-BCS-000): ");
    char* rollNum = malloc(14 * sizeof(char));
    scanf("%13s",rollNum);
    rollNum[13] ='\0';

    #if DEBUG
    printf("Roll Number: %s\n",rollNum);
    #endif

    FILE* fptrTemp = fopen("tempFile.txt","w");
    if(fptrTemp == NULL){
        printf("ERROR: Could Not Open FIle");
        return false;
    }

    char temp_rollNum[1000];
    temp_rollNum[1000] = '\0';
    bool found = false;

    while(fgets(temp_rollNum ,sizeof(temp_rollNum) ,fptr)){

        #if DEBUG
        printf("Line: %s\n",temp_rollNum);
        #endif

        if(!(strncmp(temp_rollNum , rollNum,12))){
            found = true;
            
            continue;
        }

        fprintf(fptrTemp,"%s",temp_rollNum);

        #if DEBUG
        printf("Line: %s",temp_rollNum)
        #endif

    }
    if(!found) return false;

    fclose(fptr);
    fclose(fptrTemp);

    if(remove("stdRecords.txt")){
        //remove("tempFile.txt");
        return false;
    }

    if(rename("tempFile.txt","stdRecords.txt")){
        //remove(tempFile.txt);
        return false;
    }


    return true;
}


bool deleteAllEntries(){
    char confirm;
    const char security_key[5] = SECURITY_KEY;
    printf("Are You Sure You want to format ALL DATA(Press N to exit operation): ");
    scanf(" %c",&confirm);
    if(confirm == 'N' || confirm == 'n')
        return false;
    getchar();

    int i = 0;
    printf("Enter Security Key to Delete All Data: ");
    while (i < sizeof(security_key) && (confirm = getchar()) != '\n'){
        if(confirm == security_key[i]){
            i++;
            continue;
        }
        printf("INVALID SECURITY KEY\n");
        break;
    }

    //Opening a file using w+ would delete the contents of file:), in case
    // it already exists
    FILE* fptr = NULL;
    if( i == strlen(security_key))
        fptr = fopen("stdRecords.txt","w+");
    if(fptr == NULL){
        printf("ERROR: Could Not Open FIle");
        return false;
    }
    fclose(fptr);
    return true;
}