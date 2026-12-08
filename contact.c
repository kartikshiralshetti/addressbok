#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    switch (sortCriteria)
    {
    case 1://sorting by name
        printf("Sorting by Name\n");
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                //comparing all name and sorting in alphabetic order
                if (strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
        printf("%-8s %-20s %-15s %-30s","S1.No","Name","Phone","Email\n");
        for (int i = 0; i < addressBook->contactCount; i++) //printing all details in alphabetic order
        {
            printf("%-8d %-20s %-20s %-32s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        break;
    case 2://sorting by number
        printf("Sort by Phone\n");
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                //comparing all the numbers and sorting in ascending order
                if (strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
        printf("%-8s %-20s %-15s %-30s","S1.No","Name","Phone","Email\n");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            //printhing all details based on number ascending order
            printf("%-8d %-20s %-20s %-32s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        break;
    case 3://sorting by email
        printf("Sort by Email:\n");
        for (int i = 0; i < addressBook->contactCount - 1; i++)
        {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                //comparing all emials and sorting based on alphabetic order
                if (strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
        printf("%-8s %-20s %-15s %-30s","S1.No","Name","Phone","Email\n");
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            //printing all details in alphabetic order
            printf("%-8d %-20s %-20s %-32s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
        break;
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook)
{
    //creating contact with details of name phone no and email
    char name[100], phone[20], email[100];
    printf("Enter name: ");
    scanf(" %[^\n]", name);
    for (int i = 0; name[i] != '\0'; i++)
    {
        //checking the name having only alphabets
        if (name[i] >= 'A' && name[i] <= 'Z' || name[i] >= 'a' && name[i] <= 'z' || name[i] == ' ')
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);
        }
    }
A:
    printf("Enter the phone no: ");
    scanf(" %[^\n]", phone);
    int valid = 1;
    if (strlen(phone) != 10) //checking phone number having only 10 digits 
    {
        valid = 0;
    }
    for (int i = 0; phone[i] != '\0'; i++)
    {
        if (phone[i] < '0' && phone[i] > '9')  //checking phone number having only digits 
        {
            valid = 0;
            break;
        }
    }
    if (valid == 0)
    {
        printf("Invalid phone Number\n");
        goto A;
    }
    else
    {
        int found = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phone) == 0) //comparing the no is already is exists or not
            {
                found = 1;
                break;
            }
        }
        if (found == 1)
        {
            printf("No is already exists\n");
            goto A;
        }
        else //noumber is not found then create a contact with number
        {
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
            // printf("Number saved\n");
        }
    }
B:
    printf("Enter the email:\n");
    scanf(" %[^\n]", email);
    int present = 0;
    //checking the validetion of any of this is in first index 
    if (email[0] >= 'A' && email[0] <= 'Z' && email[0] != '@' && email[0] != '.' && email[0] >= 'a' && email[0] <= 'z')
    {
        present = 0;
    }
    for (int i = 0; email[i] != '\0'; i++)
    {
        //all the validation must be in the mails
        if (email[i] >= 'A' + 32 && email[i] <= 'Z' + 32 || email[i] == '@' || email[i] == '.' || email[i] >= 'a' && email[i] <= 'z')
        {
            present = 1;
            break;
        }
    }
    if (present == 0)
    {
        printf("Invalid Email\n");
        goto B;
    }
    else
    {
        int found = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, email) == 0) //checking email is already exists or not
            {
                found = 1;
                break;
            }
        }
        if (found == 1)
        {
            printf("Email already exists\n");
            goto B;
        }
        else
        {
            strcpy(addressBook->contacts[addressBook->contactCount].email, email);

            // printf("Email saved\n");
        }
    }
    addressBook->contactCount++; //incrementing the contactcount
    printf("Contact saved\n");
}

void searchContact(AddressBook *addressBook, int search)
{
    switch(search)
    {
        C:
        case 1: //searching by name
        {
            char name[50];
            printf("Enter the name: ");
            scanf(" %[^\n]", name);
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strstr(addressBook->contacts[i].name,name)) //comparing character by character
                {
                    found=1;
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    break;
                }
            }
            if(found==0)
            {
                printf("Contact not found\n");
                goto C;
            }
            return;
        }
        
        D:
        case 2: //searching by phone number
            {
                char phone[50];
                printf("Enter the phone No: ");
                scanf(" %[^\n]",phone);
                int found=0;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strstr(addressBook->contacts[i].phone,phone)) //comparing phone no is there or not
                    {
                        found=1;
                        printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        break;
                    }
                }
                if(found==0)
                {
                    printf("Contact not found\n");
                    goto D;
                }
                return;
            }
            
        E:
        case 3: //search by email
        {
            char email[50];
            printf("Enter the email id: ");
            scanf(" %[^\n]",email);
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strstr(addressBook->contacts[i].email,email)) //comparing the mail is there or not
                {
                    found=1;
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    break;
                }
            }
            if(found==0)
            {
                printf("Contact not found\n");
                goto E;
            }
            return;
        }
    }
    
}


void editContact(AddressBook *addressBook,int edit)
{
    switch(edit)
    {
        F:
        case 1: //searching by name
        {
            char name[50];
            char newname[50];
            printf("Enter the name: ");
            scanf(" %[^\n]", name);
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strstr(addressBook->contacts[i].name,name)) //comparing character by character and if found then edit
                {
                    found=1;
                    printf("Enter the newname: ");
                    scanf(" %[^\n]",newname); //giving the newname
                    strcpy(addressBook->contacts[i].name,newname);//saving the contact with new name
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    break;
                }
            }
            if(found==0)
            {
                printf("Contact not found\n");
                goto F;
            }
            return;
        }
        G:
        case 2: //searching by phone number
            {
                char phone[50];
                char newphone[50];
                printf("Enter the phone No: ");
                scanf(" %[^\n]",phone);
                int found=0;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strstr(addressBook->contacts[i].phone,phone)) //comparing phone number if found then edit
                    {
                        found=1;
                        printf("Enter the new phone nuber: ");
                        scanf(" %[^\n]",newphone); //new number
                        strcpy(addressBook->contacts[i].name,newphone);//saving the contact with new number
                        printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        break;
                    }
                }
                if(found==0)
                {
                    printf("Contact not found\n");
                    goto G;
                }
                return;
            }
            
        H:
        case 3: //searching by email
        {
            char email[50];
            char newemail[50];
            printf("Enter the email id: ");
            scanf(" %[^\n]",email);
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strstr(addressBook->contacts[i].email,email)) //comparing by email if found then edit
                {
                    found=1;
                    printf("Enter the newemail: ");
                    scanf(" %[^\n]",newemail);//new email
                    strcpy(addressBook->contacts[i].name,newemail);//saving the contact with new email
                    printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    break;
                }
            }
            if(found==0)
            {
                printf("Contact not found\n");
                goto H;
            }
            return;
        }
    }
}

void deleteContact(AddressBook *addressBook,int delete)
{
   switch(delete)
    {
        I:
        case 1: //search by name
        {
            char name[50];
            char newname[50];
            printf("Enter the name: ");
            scanf(" %[^\n]", name);
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcasecmp(addressBook->contacts[i].name,name)==0) //comparing the name character by character if found go for delete
                {
                    found=1;
                    for(int j=i;j<addressBook->contactCount-1;j++)
                    {
                        addressBook->contacts[j]=addressBook->contacts[j+1]; //deleting the contact details
                    }
                    addressBook->contactCount--; //decerement the contact count
                }
            }
            if(found==0)
            {
                printf("Contact not found\n");
                goto I;
            }
            return;
        }
        J:
        case 2: //search by phone number
            {
                char phone[50];
                char newphone[50];
                printf("Enter the phone No: ");
                scanf(" %[^\n]",phone);
                int found=0;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strcasecmp(addressBook->contacts[i].phone,phone)==0) //comparing the phone number if found go for delete
                    {
                        found=1;
                        for(int j=i;j<addressBook->contactCount-1;j++)
                        {
                            addressBook->contacts[j]=addressBook->contacts[j+1];//deleting the contact details
                        }
                        //printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        //break;
                    }
                    addressBook->contactCount--; //decerement the contact count
                }
                if(found==0)
                {
                    printf("Contact not found\n");
                    goto J;
                }
                return;
            }
            
        K:
        case 3: //search by email
        {
            char email[50];
            char newemail[50];
            printf("Enter the email id: ");
            scanf(" %[^\n]",email);
            int found=0;
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(strcasecmp(addressBook->contacts[i].email,email)==0) //comparing the email if found go for delete
                {
                    found=1;
                    for(int j=i;j<addressBook->contactCount-1;j++)
                    {
                        addressBook->contacts[j]=addressBook->contacts[j+1]; //deleting the contact details
                    }
                    // printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    // break;
                }
                addressBook->contactCount--; //decerement the contact count
            }
            if(found==0)
            {
                printf("Contact not found\n");
                goto K;
            }
            return;
        }
    }
}
