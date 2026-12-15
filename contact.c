#include "contact.h"
#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Prepare the address book for use. The count is reset first, then any previously saved contacts are loaded from the data file.
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

// Display all saved contacts after sorting them by the field selected by the user.
void listContacts(AddressBook *addressBook, int sortCriteria) {
    // Sort contacts based on the chosen criteria

    printf("\n----------------------------------------------------\n");
    printf("List & Sort contact\n");
    printf("----------------------------------------------------\n");

    switch (sortCriteria) {
    case 1:
        sortName(addressBook);
        break;

    case 2:
        sortPhone(addressBook);
        break;

    case 3:
        sortEmail(addressBook);
        break;

    default:
        printf("Error : Invalid sortCriteria.\n");
        return;
    }

    printf("+------------------------------------------------------------------------------------------------+\n");
    printf("| %-5s   %-30s   %-15s   %-35s |\n", "Sr.No", "Name", "Phone", "Email");
    printf("+------------------------------------------------------------------------------------------------+\n");

    for (int i = 0; i < addressBook->contactCount; i++)
        printf("| %-5d   %-30s   %-15s   %-35s |\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    printf("+------------------------------------------------------------------------------------------------+\n\n");
}

// Collect a new contact, validate each field, and copy the accepted details into the next available contact slot.
void createContact(AddressBook *addressBook) {

    // Check whether maximum contact limit is reached
    if (addressBook->contactCount > MAX_CONTACTS) {
        printf("\nError : maximum contact limit is reached.\n");
        return;
    }

    printf("\n----------------------------------------------------\n");
    printf("Create contact\n");
    printf("----------------------------------------------------\n");

    // Get name from the user into temporary storage
    // Validate the name
    char tmp_Name[50];
    int valid_Name = 0;
    do {
        printf("Enter name   : ");
        scanf("%49[^\n]", tmp_Name);
        clearInputBuffer();
        valid_Name = validate_Name(tmp_Name);
    } while (!valid_Name);

    // Get phone number from the user into temporary storage
    // Validate the phone number
    char tmp_Phone[20];
    int valid_Phone = 0;
    do {
        printf("Enter number : ");
        scanf("%20[^\n]", tmp_Phone);
        clearInputBuffer();
        valid_Phone = validate_Phone(addressBook, tmp_Phone);
    } while (!valid_Phone);

    // Get email ID from the user into temporary storage
    // Validate the email ID
    char tmp_Email[50];
    int valid_Email = 0;
    do {
        printf("Enter email  : ");
        scanf("%[^\n]", tmp_Email);
        clearInputBuffer();
        valid_Email = validate_Email(addressBook, tmp_Email);
    } while (!valid_Email);

    // Add the validated name, phone number and email ID
    // to the current contact in the address book
    strcpy(addressBook->contacts[addressBook->contactCount].name, tmp_Name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, tmp_Phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, tmp_Email);

    // Display "Contact Created Successfully"
    printf("\nContact Created Successfully!\n");

    printf("+----------------------------------------------------------------------------------------+\n");
    printf("| %-30s   %-15s   %-35s |\n", "Name", "Phone", "Email");
    printf("+----------------------------------------------------------------------------------------+\n");
    printf("| %-30s   %-15s   %-35s |\n",addressBook->contacts[addressBook->contactCount].name, addressBook->contacts[addressBook->contactCount].phone, addressBook->contacts[addressBook->contactCount].email);
    printf("+----------------------------------------------------------------------------------------+\n\n");

    // Increment contact count
    addressBook->contactCount++;

    // STOP
}

// Ask which field should be searched and pass control to the matching search function.
void searchContact(AddressBook *addressBook) {

    printf("\n----------------------------------------------------\n");
    printf("Search contact\n");
    printf("----------------------------------------------------\n");

    printf("\nSelect search criteria:\n");
    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by email\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");

    // Stores the search field selected from the search menu.
    char searchChoice;
    scanf("%c", &searchChoice);
    clearInputBuffer();

    switch (searchChoice) {
    case '1':
        searchName(addressBook);
        break;
    case '2':
        searchPhone(addressBook);
        break;
    case '3':
        searchEmail(addressBook);
        break;
    case '4':
        break;
    default:
        printf("\nError : Invalid searchCriteria.\n");
    }
}

// Find matching contacts first, then allow the selected contact's details to be updated.
void editContact(AddressBook *addressBook) {
    searchContact(addressBook);
    edit(addressBook);
}

// Find matching contacts first, then remove the selected contact after confirmation.
void deleteContact(AddressBook *addressBook) {
    searchContact(addressBook);
    delete(addressBook);
}

// Save the current address book to the file and then terminate the program. 
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}