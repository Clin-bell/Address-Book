/*
    1.  Name: CLINTON D

    2.  Register No: 25031_191

    3.  Project Title: Address Book

    4.  Description: The Address Book is designed using C program. It maintains and manage the personal 
                     contact information include name, phone number and email id.

    5.  Sample Input: Address Book Menu:
                      1. Create contact
                      2. Search contact
                      3. Edit contact
                      4. Delete contact
                      5. List all contacts
                      6. Save contacts
                      7. Exit
                      Enter your choice: 1
                      Enter the name: clinton
                      Enter the phone number: 9677849645
                      Enter the email ID: bellclintooon@gmail.com

    6.  Sample Output: Contact Created Successfully

    7.  Project Submission Date: 12/12/2025
*/

#include<stdio.h>
#include "struct.h"

int main()
{
    int choice;
    Addressbook book;
    initialize(&book);

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1)       // when we enter some char scanf fails so , this if condition
        {
            printf("Invalid choice. Please try again.\n");
            while(getchar() != '\n');  
            continue;                  // restart menu loop
        }
        printf("\n");
        
        switch (choice) 
        {
            case 1:
                createcontact(&book);
                break;
            case 2:
                searchcontact(&book);
                break;
            case 3:
                editcontact(&book);
                break;
            case 4:
                deletecontact(&book);
                break;
            case 5:          
                listcontact(&book);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                savecontactstofile(&book);
                break;
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}