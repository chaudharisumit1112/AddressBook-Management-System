#include "file.h"
#include <stdio.h>

// Write the contact count and each contact's name, phone number, and email to contacts.csv.
void saveContactsToFile(AddressBook *addressBook) {
    // File pointer used to write the address book data to contacts.csv.
    FILE *fp = fopen("contacts.csv", "w");

    if (fp == NULL) {
        printf("Failed to save contacts!\n");
        return;
    }

    fprintf(fp, "%d\n", addressBook->contactCount);

    // Visit each contact so its details can be written to the file.
    for (int i = 0; i < addressBook->contactCount; i++)
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name,
                addressBook->contacts[i].phone, addressBook->contacts[i].email);

    fclose(fp);
}

// Read the saved contact count and contact details from contacts.csv into the address book.
void loadContactsFromFile(AddressBook *addressBook) {
    // File pointer used to read previously saved address book data.
    FILE *fp = fopen("contacts.csv", "r");

    if (fp == NULL) {
        printf("Failed to load contacts!\n");
        return;
    }

    fscanf(fp, "%d\n", &addressBook->contactCount);

    // Read each saved record into the corresponding contact structure.
    for (int i = 0; i < addressBook->contactCount; i++)
        fscanf(fp, "%[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name,
               addressBook->contacts[i].phone, addressBook->contacts[i].email);

    fclose(fp);
}