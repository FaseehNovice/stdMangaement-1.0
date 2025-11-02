/*
* Name: stdmanagement.c
* Purpose: Handles student details (name, roll number, marks, courses),
* enabling operations like adding new students, finding by roll number or name,
* managing scores, and deleting records.
* Author: Faseeh-Ur-Rehman
*/

#include<stdio.h>
#include<stdlib.h>
#include<strings.h>
#include<stdbool.h>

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
    printf("Input Number for Choice "
            "1 - To Create New Entry\n"
            "2 - To Retrieve All Entries\n"
            "3 - To Retrieve One Entry\n"
            "4 - To Update One Entry\n"
            "5 - To Delete One Entry\n"
            "6 - To Delete All Entries\n"
        "Enter Your Choice: ");

        if(!(scanf("%d",&choice))){
            printf("ERROR: INVALID CHOICE");
            EXIT_FAILURE;
        }

        switch(choice){
            case 1:
                if(createNewEntry())
                    printf("New Entry Added Successfully\n");
                else
                    printf("ERROR: Could Not Add New Entry\n");
                break;
            case 2:
                if(retrieveAllEntries())
                    printf("All Entries Retrieved Successfully\n");
                else
                    printf("ERROR: Could Not Retrieve All Entries\n");

                break;
            case 3:
                if(retrieveOneEntry())
                    printf("Entry Retrieved Successfully\n");
                else
                    printf("ERROR: Could Not Retrieve Entry\n");
                break;
            case 4:
                if(updateEntry())
                    printf("Entry Updated Successfully\n");
                else
                    printf("ERROR: Could Not Update The Entry\n");
                break;
            case 5:
                if(deleteOneEntry())
                    printf("Entry Deleted Successfully\n");
                else
                    printf("ERROR: Could Not Delete Entry\n");
                break;
            case 6:
                if(deleteAllEntries())
                    printf("All Entries Deleted Successfully\n");
                else
                    printf("ERROR: Could Not Delete All Entries\n");
                break;
            default:

        }
    }while(isRunning);

    exit(EXIT_SUCCESS);
}

bool createNewEntry(){

}
bool retrieveAllEntries(){

}
bool retrieveOneEntry(){

}
bool updateEntry(){

}
bool deleteOneEntry(){

}
bool deleteAllEntries(){
    
}