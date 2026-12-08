#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
  FILE *fp=fopen("file.csv","w"); //opening the file to write
    if(fp==NULL) //if file is null print error can't open that file
    {
        printf("Error can't open file.csv\n");
        return;
    }
    printf("File saved successfully as file.csv\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        //print the contact details in file.csv and save the contact details
        fprintf(fp, "%s, %s, %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);//closing the file
    printf("contact saved\n");
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp=fopen("file.csv","r"); //opening the file to raed
    if(fp==NULL) //if file is null print error can't open that file
    {
        printf("Error can't open file.csv\n");
        return;
    }
    //reading the all contact details
    while(fscanf(fp, " %[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email)==3)
    {
        addressBook->contactCount++;
    }
    fclose(fp); //closing the file
    printf("contact saved\n");

}
