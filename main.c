/*
Name:Karatik Shiralashetti
Roll_no:26018c286
Project Name:AddressBokk
Start Date:31/08/2026
End Date:05/09/2026
*/
#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice,sortCriteria,search,edit,delete;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        // printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                printf("Enter search:\n 1-Name\n 2-Phone\n 3-Email: ");
                scanf("%d",&search);
                searchContact(&addressBook,search);
                break;
            case 3:
                printf("Enter edit:\n 1-Name\n 2-Phone\n 3-Email: ");
                scanf("%d",&edit);
                editContact(&addressBook,edit);
                break;
            case 4:
                printf("Enter delete:\n 1-Name\n 2-Phone\n 3-Email: ");
                scanf("%d",&delete);
                deleteContact(&addressBook,delete);
                break;
            case 5:          
                printf("Enter Sort Criteria:\n 1-Name\n 2-Phone\n 3-Email: ");
                scanf("%d",&sortCriteria);
                listContacts(&addressBook,sortCriteria);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
