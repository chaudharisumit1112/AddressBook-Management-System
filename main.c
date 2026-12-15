/*
===============================================================================
Project Title : Address Book Management System
Name          : Sumit Goraksh Chaudhari
Batch Id      : 26025C_065
Date          : 14/12/2026
Language      : C Programming
===============================================================================

Project Overview:
    The Address Book Management System is a menu-driven C program that allows
    users to manage personal and professional contacts. Each contact consists
    of a Name, Phone Number, and Email Address. Contacts are stored in memory
    and can be saved to a file for future use.

Features:
    1. Load Contacts:
       - Automatically load contacts on program startup if the file exists.    

    2. Create Contact:
       - Add a new contact with validation to ensure unique phone and email.

    3. Search Contact:
       - Search contacts by Name, Phone Number, or Email.
       - Supports both exact and partial matches.

    4. Edit Contact:
       - Modify existing contact details safely with duplicate checks.

    5. Delete Contact:
       - Remove a selected contact from the address book.

    6. List All Contacts:
       - Display all saved contacts in a structured, tabular format.
       - Supports optional sorting for organization.

    7. Save & Exit:
       - Save contacts to a file (CSV format) for persistence.
       - Safely close the program after saving data.

File Structure:
    - main.c                : Contains the main menu and program control loop.
    - contact.c/h           : Functions for creating & validating contacts.
    - contact_operations.c  : Functions for validating, searching, editing, deleting and sorting contacts.
    - file.c/h              : Handles saving and loading contacts from a file.
    - contacts.csv          : Stores all contact details permanently and provides data for loading contacts
                              when the program starts.

Extensibility:
    - Additional fields (e.g., Address, Birthday) can be included easily.
    - Can be extended to support groups, import/export, or a GUI interface.

Suitable For:
    - Students practicing C programming, data handling, and file I/O.
    - Users who require a basic, command-line contact management tool.

===============================================================================
*/

#include "contact.h"
#include <stdio.h>

int main() {
    // Stores the menu option entered by the user.
    int choice;

    // Holds the contact array and the current number of saved contacts.
    AddressBook addressBook;

    // Initialize the address book
    initialize(&addressBook); 

    do {
        printf("----------------------------------------------------\n");
        printf("Address Book Menu:\n");
        printf("----------------------------------------------------\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice!\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
        case 1:
            createContact(&addressBook);
            break;
        case 2:
            searchContact(&addressBook);
            break;
        case 3:
            editContact(&addressBook);
            break;
        case 4:
            deleteContact(&addressBook);
            break;
        case 5:
            printf("\nSelect sort criteria:\n");
            printf("1. Sort by name\n");
            printf("2. Sort by phone\n");
            printf("3. Sort by email\n");
            printf("Enter your choice: ");
            // Stores the field the user wants to sort the contact list by.
            int sortChoice;
            scanf("%d", &sortChoice);
            listContacts(&addressBook, sortChoice);
            break;
        case 6:
            printf("\nSaving and Exiting...\n");
            saveContactsToFile(&addressBook);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
