#ifndef CONTACT_H
#define CONTACT_H

// Maximum number of contacts that can be stored in the address book.
#define MAX_CONTACTS 100

// Holds the details of one contact.
typedef struct {
    char name[50];      // Stores the contact's name as a null-terminated string.
    char phone[20];     // Stores the contact's phone number.
    char email[50];     // Stores the contact's email address.
} Contact;

// Keeps all contacts together along with the number of contacts currently stored.
typedef struct {
    Contact contacts[MAX_CONTACTS];     // Array containing the contact records.
    int contactCount;                   // Number of valid contacts in the array.
} AddressBook;

// Sets up the address book and loads previously saved contacts.
void initialize(AddressBook *addressBook);

// Main operations available for managing contacts.
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void saveContactsToFile(AddressBook *AddressBook);

// Checks whether the entered name, phone number, or email follows the program's rules.
int validate_Name(char *temp);
int validate_Phone(AddressBook *addressBook,char *temp);
int validate_Email(AddressBook *addressBook,char *temp);

// Sorts the contacts using the selected field.
void sortName(AddressBook *addressBook);
void sortPhone(AddressBook *addressBook);
void sortEmail(AddressBook *addressBook);

// Searches the address book using a name, phone number, or email address.
void searchName(AddressBook *addressBook);
void searchPhone(AddressBook *addressBook);
void searchEmail(AddressBook *addressBook);

// Updates one field of a contact, or all of its fields.
void editName(AddressBook *addressBook);
void editPhone(AddressBook *addressBook);
void editEmail(AddressBook *addressBook);
void editAll(AddressBook *addressBook);

// Handles the edit and delete steps after matching contacts have been displayed.
void edit(AddressBook *addressBook);
void delete(AddressBook *addressBook);

// Input and character/string helper functions used by the program.
void clearInputBuffer();
int my_islower(char a);
int my_isalpha(char a);
int my_isdigit(char a);
int my_tolower(int ch);
char *my_strcasestr(const char *haystack, const char *needle);

#endif
