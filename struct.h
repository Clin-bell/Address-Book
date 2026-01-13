#ifndef STRUCT_H           //(ifndef-->if not defined)checks if STRUCT_H is not defined yet       //MACRO definition
#define STRUCT_H          //defines STRYUCT_H to prevent multiple inclusion
#define MAX_CONTACT 100     //sets maximum amount globally during compilation

typedef struct 
{
    char name[50];
    char phone[20];
    char mail[50];
}Contact;               //The sturucture name is Contact , and we use typedef to make a nick name(alias) to call and use it

typedef struct
{
    Contact contacts[100];
    int contactcount;
}Addressbook;           //The sturucture name is Addressbook, and we use typedef to make a nick name(alias) to call and use it

// This is for advanced search function , so that we can do multiple operations
typedef enum {
    SEARCH_NAME = 1,
    SEARCH_PHONE = 2,
    SEARCH_EMAIL = 3
} SearchType;

//Function Declarations

// prototype
int *advancedSearch(Addressbook *book, SearchType type, const char *query, int *matchCount);

void createcontact(Addressbook *book);
int createname(Addressbook *book, int index);
int validatename(char *name);

int createphone(Addressbook *book, int index);
int validatephone(char *phone);

int createmail(Addressbook *book, int index);
int validateemail(char *email);

void searchcontact(Addressbook *book);
void editcontact(Addressbook *book);
void deletecontact(Addressbook *book);
void listcontact(Addressbook *book);

void initialize(Addressbook *book);

void savecontactstofile(Addressbook *book);
void updatecontacttofiles(Addressbook *book);
void populateAddressBook(Addressbook *book);
void savecontactstofile(Addressbook *book);
void loadcontactsfromfile(Addressbook *book);

void swapContacts(Contact *a, Contact *b);
void sortAscending(Addressbook *book);
void sortDescending(Addressbook *book);

#endif
