#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "struct.h"

void createcontact(Addressbook *book)       //Creating contact
{
    if(book->contactcount >= MAX_CONTACT)
    {
        printf("Address book is full!\n");
        return;
    }

    int index = book->contactcount;

    if(!createname(book, index))
    {
        return;
    }
    if(!createphone(book, index))
    {
        return;
    }
    if(!createmail(book, index))
    {
        return;
    }

    book->contactcount++;
    savecontactstofile(book);

    printf("\nContact added successfully!\n");
}

int createname(Addressbook *book, int index)        //Creating Name
{
    int validName = 0;

    do
    {
        printf("Enter Name : ");
        scanf(" %[^\n]", book->contacts[index].name);

        if(!validatename(book->contacts[index].name))
        {
            printf("Error: Name should contain only letters, single spaces, or dots.\n");
            printf("Also no double spaces allowed.\n\n");
            continue;
        }

        // Check duplicates EXCEPT this index
        int matchCount = 0;
        int *matches = advancedSearch(book, SEARCH_NAME,book->contacts[index].name,&matchCount);

        if(matches != NULL)
        {
            int duplicateFound = 0;

            for(int i = 0; i < matchCount; i++)
            {
                if(matches[i] != index)  // different contact has same name
                    duplicateFound = 1;
            }

            if(duplicateFound)
            {
                char choice;
                printf("\nThis name exists for another contact.\n");

                do
                {
                    printf("Do you STILL want to use this same name? (Y/N): ");
                    scanf(" %c", &choice);

                    if(choice == 'Y' || choice == 'y')
                    {
                        free(matches);
                        break;
                    }
                    else if(choice == 'N' || choice == 'n')
                    {
                        free(matches);
                        return 0;
                    }
                    else
                        printf("Invalid choice! Enter Y/N.\n");

                } while(1);
            }

            free(matches);
        }

        validName = 1;

    } while(!validName);

    return 1;
}

int validatename(char *name)        //Validating Name
{
    // empty string check
    if(strlen(name) == 0)
        return 0;

    // name cannot start or end with space
    int len = strlen(name);
    if(name[0] == ' ' || name[len - 1] == ' ')
        return 0;

    for(int i = 0; name[i] != '\0'; i++)
    {
        char c = name[i];

        // valid characters: A-Z, a-z, space, dot
        if(!((c >= 'A' && c <= 'Z') ||
             (c >= 'a' && c <= 'z') ||
             c == ' ' ||
             c == '.'))
        {
            return 0;
        }

        // reject double spaces
        if(c == ' ' && name[i+1] == ' ')
            return 0;
    }

    return 1;  // name is valid
}

int createphone(Addressbook *book, int index)       //Creating Phone number
{
    int valid = 0;

    do
    {
        printf("Enter Phone Number: ");
        scanf(" %[^\n]", book->contacts[index].phone);

        if(!validatephone(book->contacts[index].phone))
        {
            printf("Error: Phone number must be exactly 10 digits and contain only numbers.\n\n");
            continue;
        }

        int matchCount = 0;
        int *matches = advancedSearch(book, SEARCH_PHONE,book->contacts[index].phone,&matchCount);

        if(matches != NULL)
        {
            int duplicateFound = 0;

            for(int i = 0; i < matchCount; i++)
            {
                if(matches[i] != index)
                    duplicateFound = 1;
            }

            if(duplicateFound)
            {
                char choice;
                printf("\nA contact with this PHONE already exists.\n");

                do
                {
                    printf("Do you want to CANCEL? (Y/N): ");
                    scanf(" %c", &choice);

                    if(choice == 'Y' || choice == 'y')
                    {
                        free(matches);
                        return 0;
                    }
                    else if(choice == 'N' || choice == 'n')
                    {
                        free(matches);
                        break;
                    }
                    else
                        printf("Enter Y/N only.\n");

                } while(1);
            }

            free(matches);
        }

        valid = 1;

    } while(!valid);

    return 1;
}

int validatephone(char *phone)      //Validating phone number
{
    // length check
    if(strlen(phone) != 10)
        return 0;

    // digit check
    for(int i = 0; i < 10; i++)
    {
        if(phone[i] < '0' || phone[i] > '9')
            return 0;
    }

    return 1;  // phone is valid
}

int createmail(Addressbook *book, int index)        //Creating Email
{
    int valid = 0;

    do
    {
        printf("Enter Email: ");
        scanf(" %[^\n]", book->contacts[index].mail);

        if(!validateemail(book->contacts[index].mail))
        {
            printf("Invalid email format! Example: name@gmail.com\n\n");
            continue;
        }

        int matchCount = 0;
        int *matches = advancedSearch(book, SEARCH_EMAIL,book->contacts[index].mail,&matchCount);

        if(matches != NULL)
        {
            int duplicateFound = 0;

            for(int i = 0; i < matchCount; i++)
            {
                if(matches[i] != index)
                    duplicateFound = 1;
            }

            if(duplicateFound)
            {
                char choice;

                printf("\nThis email already belongs to another contact.\n");

                do
                {
                    printf("Cancel edit? (Y/N): ");
                    scanf(" %c", &choice);

                    if(choice == 'Y' || choice == 'y')
                    {
                        free(matches);
                        return 0;
                    }
                    else if(choice == 'N' || choice == 'n')
                    {
                        free(matches);
                        break;
                    }
                    else
                        printf("Enter Y or N.\n");

                } while(1);
            }

            free(matches);
        }

        valid = 1;

    } while(!valid);

    return 1;
}

int validateemail(char *email)      //Validating email
{
    int len = strlen(email);
    if(len < 5) 
        return 0;

    // cannot start/end with @ or .
    if(email[0] == '@' || email[0] == '.' || 
       email[len-1] == '@' || email[len-1] == '.')
        return 0;

    int atCount = 0;
    int dotAfterAt = 0;
    int i;

    for(i = 0; i < len; i++)
    {
        char c = email[i];

        // allowed characters
        if(!((c >= 'A' && c <= 'Z') ||
             (c >= 'a' && c <= 'z') ||
             (c >= '0' && c <= '9') ||
             c == '.' || c == '_' || c == '-' || c == '@'))
        {
            return 0;
        }

        // @ rules
        if(c == '@')
        {
            atCount++;
            if(atCount > 1) return 0;

            // cannot have "@."
            if(email[i+1] == '.')
                return 0;
        }

        // no double dots
        if(c == '.' && email[i+1] == '.')
            return 0;

        // dot after @
        if(atCount == 1 && c == '.')
            dotAfterAt = 1;
    }

    // must have exactly one @
    if(atCount != 1)
        return 0;

    // must have dot after @
    if(!dotAfterAt)
        return 0;

    // domain ending check: last 2+ chars must be alphabets
    int dotPos = -1;
    for(i = len - 1; i >= 0; i--)
    {
        if(email[i] == '.')
        {
            dotPos = i;
            break;
        }
    }

    if(dotPos == -1 || dotPos == len - 1)
        return 0;

    // at least 2 letters after last dot
    if(len - dotPos - 1 < 2)
        return 0;

    return 1;   // valid email
}

void searchcontact(Addressbook *book)       //Searching Contact
{
    if(book->contactcount == 0)
    {
        printf("\nNo contacts to search!\n");
        return;
    }

    int choice;
    char input[100];

    printf("\nSearch By:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("4. Back to Main Menu\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if(choice == 4)
        return;

    printf("Enter search text: ");
    scanf(" %[^\n]", input);

    int matchCount = 0;
    
    int *results = advancedSearch(book, choice, input, &matchCount);

    if(matchCount == 0)
    {
        printf("\nNo matching contacts found!\n");
        return;
    }

    free(results);
}

void editcontact(Addressbook *book)     //Editing Contact
{
    if(book->contactcount == 0)
    {
        printf("\nNo contacts available to edit!\n");
        return;
    }

    int searchChoice;
    char query[100];

    printf("\nEdit Contact - Search By:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("4. Cancel\n");
    printf("Enter your choice: ");
    scanf("%d", &searchChoice);

    if(searchChoice == 4)
        return;

    printf("Enter search text: ");
    scanf(" %[^\n]", query);

    int matchCount = 0;
    int *matches = advancedSearch(book, searchChoice, query, &matchCount);

    if(matches == NULL)
    {
        printf("\nNo contacts found!\n");
        return;
    }

    int selectedIndex;

    if(matchCount == 1)
    {
        selectedIndex = matches[0];
        printf("\nEditing this contact:\n");
    }
    else
    {
        printf("\nMultiple matches found. Choose one:\n");
        for(int i = 0; i < matchCount; i++)
        {
            int idx = matches[i];
            printf("%d) %s | %s | %s\n", i+1,
                book->contacts[idx].name,
                book->contacts[idx].phone,
                book->contacts[idx].mail);
        }

        int opt;
        printf("Enter number: ");
        scanf("%d", &opt);

        if(opt < 1 || opt > matchCount)
        {
            printf("Invalid choice!\n");
            free(matches);
            return;
        }

        selectedIndex = matches[opt - 1];
    }

    free(matches);

    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("4. Delete this contact\n");
    printf("5. Sort all contacts\n"); 
    printf("6. Cancel\n");
    printf("Enter choice: ");

    int editChoice;
    scanf("%d", &editChoice);

    switch(editChoice)
    {
        case 1:
            printf("\nEnter new name:\n");
            if(!createname(book, selectedIndex))
                return;
            break;

        case 2:
            printf("\nEnter new phone number:\n");
            if(!createphone(book, selectedIndex))
                return;
            break;

        case 3:
            printf("\nEnter new email:\n");
            if(!createmail(book, selectedIndex))
                return;
            break;

        case 4:
            printf("\nAre you sure you want to DELETE this contact? (Y/N): ");
            char del;
            scanf(" %c", &del);
            if(del == 'Y' || del == 'y')
            {
                // shift array left
                for(int i = selectedIndex; i < book->contactcount - 1; i++)
                    book->contacts[i] = book->contacts[i+1];

                book->contactcount--;
                updatecontacttofiles(book);

                printf("\nContact deleted successfully!\n");
            }
            return;

        case 5:   // sort contacts
        {
            int sortChoice;
            printf("\nSort Contacts:\n");
            printf("1. A -> Z\n");
            printf("2. Z -> A\n");
            printf("3. Cancel\n");
            printf("Enter choice: ");
            scanf("%d", &sortChoice);

            if(sortChoice == 1)
                sortAscending(book);
            else if(sortChoice == 2)
                sortDescending(book);
            else
                return;

            char save;
            printf("\nSave new sorted order to file? (Y/N): ");
            scanf(" %c", &save);

            if(save == 'Y' || save == 'y')
            {
                updatecontacttofiles(book);
                printf("\nContacts sorted & saved successfully!\n");
            }
            else
            {
                printf("\nSorting cancelled. Nothing saved.\n");
            }
            return;
        }

        case 6:
            return;

        default:
            printf("Invalid choice!\n");
            return;
    }

    // Confirm save
    char save;
    printf("\nSave changes? (Y/N): ");
    scanf(" %c", &save);

    if(save == 'Y' || save == 'y')
    {
        updatecontacttofiles(book);
        printf("\nContact updated successfully!\n");
    }
    else
    {
        printf("\nEdit cancelled. No changes saved.\n");
    }
}

void deletecontact(Addressbook *book)       //Deleting Contact
{
    if(book->contactcount == 0)
    {
        printf("\nNo contacts to delete!\n");
        return;
    }

    printf("\nDo you want to view all contacts before deleting? (Y/N): ");
    char viewChoice;
    scanf(" %c", &viewChoice);

    if(viewChoice == 'Y' || viewChoice == 'y')
    {
        listcontact(book);
    }

    printf("\nDelete By:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    printf("4. Cancel\n");
    printf("Enter your choice: ");

    int choice;
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice!\n");
        return;
    }

    if(choice == 4)
    {
        return;
    }

    char query[100];
    printf("Enter value to search: ");
    scanf(" %[^\n]", query);

    int matchCount = 0;
    int *matches = advancedSearch(book, choice, query, &matchCount);

    if(matches == NULL)
    {
        printf("\nNo matching contacts to delete.\n");
        return;
    }

    int deleteIndex;

    if(matchCount == 1)
    {
        deleteIndex = matches[0];
    }
    else
    {
        printf("\nMultiple matches found. Choose which one to delete:\n");

        for(int i = 0; i < matchCount; i++)
        {
            int idx = matches[i];
            printf("\n[%d]\n", i + 1);
            printf("Name : %s\n", book->contacts[idx].name);
            printf("Phone: %s\n", book->contacts[idx].phone);
            printf("Email: %s\n", book->contacts[idx].mail);
        }

        int pick;
        printf("\nEnter choice (1-%d): ", matchCount);
        scanf("%d", &pick);

        if(pick < 1 || pick > matchCount)
        {
            printf("Invalid selection.\n");
            free(matches);
            return;
        }

        deleteIndex = matches[pick - 1];
    }

    // confirm deletion
    char confirm;
    printf("\nAre you sure you want to delete this contact? (Y/N): ");
    scanf(" %c", &confirm);

    if(confirm != 'Y' && confirm != 'y')
    {
        printf("\nDelete cancelled.\n");
        free(matches);
        return;
    }

    // SHIFT CONTACTS LEFT
    for(int i = deleteIndex; i < book->contactcount - 1; i++)
    {
        book->contacts[i] = book->contacts[i + 1];
    }

    book->contactcount--;

    // SAVE UPDATED LIST TO FILE
    updatecontacttofiles(book);

    printf("\nContact deleted successfully!\n");

    free(matches);
}

void updatecontacttofiles(Addressbook *book)        //Updating contacts to file
{
    FILE *fp = fopen("contacts.csv", "w");   // overwrite entire file
    if(fp == NULL)
    {
        printf("Error opening file for updating!\n");
        return;
    }

    for(int i = 0; i < book->contactcount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                book->contacts[i].name,
                book->contacts[i].phone,
                book->contacts[i].mail);
    }

    fclose(fp);
}

void listcontact(Addressbook *book)     //Listing all Contacts
{
    loadcontactsfromfile(book);

    if(book->contactcount == 0)
    {
        printf("No contacts found..!\n");
        return;
    }

    // First show unsorted
    printf("\n--- Contacts (Unsorted) ---\n");
    for(int i = 0; i < book->contactcount; i++)
    {
        printf("Contact %d:\n", i+1);
        printf("Name : %s\n", book->contacts[i].name);
        printf("Phone: %s\n", book->contacts[i].phone);
        printf("Mail : %s\n\n", book->contacts[i].mail);
    }

    // Ask for sorting
    char ch;
    printf("Do you want to SORT & DISPLAY the contacts? (Y/N): ");
    scanf(" %c", &ch);

    if(ch != 'Y' && ch != 'y')
        return;

    printf("\nSort by:\n");
    printf("1. A --> Z\n");
    printf("2. Z --> A\n");
    printf("Enter choice: ");

    int opt;
    scanf("%d", &opt);

    // Make TEMP copy because sorting in listcontact is ONLY for display
    Addressbook temp = *book;

    if(opt == 1)
        sortAscending(&temp);
    else if(opt == 2)
        sortDescending(&temp);
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    printf("\n--- Sorted Contacts (Temporary View) ---\n");
    for(int i = 0; i < temp.contactcount; i++)
    {
        printf("Contact %d:\n", i+1);
        printf("Name : %s\n", temp.contacts[i].name);
        printf("Phone: %s\n", temp.contacts[i].phone);
        printf("Mail : %s\n\n", temp.contacts[i].mail);
    }
}

void initialize(Addressbook *book)      //Initialize contacts and contact count and loading contacts from file
{
    book->contactcount = 0;
    loadcontactsfromfile(book);         //Added this because when we search contact directly the contacts are not loaded to memory so
}

void savecontactstofile(Addressbook *book)      //Uploading contacts to file
{ 
    int index = book->contactcount - 1;

    FILE *fp = fopen("contacts.csv","a");   //a is append mode
    if(fp == NULL)
    {
        printf("Error Opening File..!\n");
        return;
    }

    fprintf(fp,"%s,%s,%s\n",
            book->contacts[index].name,
            book->contacts[index].phone,
            book->contacts[index].mail);
    
    fclose(fp);
}

void loadcontactsfromfile(Addressbook *book)        //Loading contacts from file to memory
{
    FILE *fp = fopen("contacts.csv","r");

    if(fp == NULL)
    {
        printf("No saved contacts found.\n");
        return;
    }

    char buffer[100];

    book->contactcount = 0;

    while(fgets(buffer,sizeof(buffer),fp))
    {


        char *name = strtok(buffer,",");
        char *phone = strtok(NULL,",");
        char *mail = strtok(NULL,"\n");

        strcpy(book->contacts[book->contactcount].name,name);
        strcpy(book->contacts[book->contactcount].phone,phone);
        strcpy(book->contacts[book->contactcount].mail,mail);

        book->contactcount++;
    }

    fclose(fp);
    //printf("Contacts Loaded Successfully..!\n\n");

}

void swapContacts(Contact *a, Contact *b)       // Temporary swap utility
{
    Contact temp = *a;
    *a = *b;
    *b = temp;
}

void sortAscending(Addressbook *book)       // Sort ascending A → Z based on Name
{
    for(int i = 0; i < book->contactcount - 1; i++)
    {
        for(int j = 0; j < book->contactcount - i - 1; j++)
        {
            if(strcasecmp(book->contacts[j].name, book->contacts[j+1].name) > 0)
            {
                swapContacts(&book->contacts[j], &book->contacts[j+1]);
            }
        }
    }
}

void sortDescending(Addressbook *book)      // Sort descending Z → A based on Name
{
    for(int i = 0; i < book->contactcount - 1; i++)
    {
        for(int j = 0; j < book->contactcount - i - 1; j++)
        {
            if(strcasecmp(book->contacts[j].name, book->contacts[j+1].name) < 0)
            {
                swapContacts(&book->contacts[j], &book->contacts[j+1]);
            }
        }
    }
}

int *advancedSearch(Addressbook *book, SearchType type, const char *str, int *matchCount)
{
    *matchCount = 0;

    int *indexes = malloc(sizeof(int) * book->contactcount);
    if(!indexes)
        return NULL;

    for(int i = 0; i < book->contactcount; i++)
    {
        int match = 0;

        if(type == SEARCH_NAME  && strcasecmp(book->contacts[i].name, str) == 0)
            match = 1;
        else if(type == SEARCH_PHONE && strcmp(book->contacts[i].phone, str) == 0)
            match = 1;
        else if(type == SEARCH_EMAIL && strcmp(book->contacts[i].mail, str) == 0)
            match = 1;

        if(match)
        {
            indexes[*matchCount] = i;

            printf("\nMatch %d:\n", *matchCount + 1);
            printf("Name: %s\n", book->contacts[i].name);
            printf("Phone: %s\n", book->contacts[i].phone);
            printf("Email: %s\n", book->contacts[i].mail);

            (*matchCount)++;
        }
    }

    if(*matchCount == 0)
    {
        free(indexes);
        return NULL;
    }

    return indexes;
}