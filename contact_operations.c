#include "contact.h"
#include <stdio.h>
#include <string.h>

// Check that a name has at least three characters and contains only alphabetic characters or spaces.
int validate_Name(char *temp) {
    if (strlen(temp) < 3) {
        printf("Error : Name must contain at least 3 characters.\n");
        return 0;
    }
    // Index used to inspect the name one character at a time.
    int i = 0;
    while (temp[i] != 0) {
        if (temp[i] != ' ') {
            if (!my_isalpha(temp[i])) {
                printf("Error : Name must contain only alphabets (A-Z,a-z).\n");
                return 0;
            }
        }
        i++;
    }

    return 1;
}

// Check the phone number's length, starting digit, digit-only format, and uniqueness in the address book.
int validate_Phone(AddressBook *addressBook, char *temp) {
    if (strlen(temp) != 10) {
        printf("Error : Phone number must contain exactly 10 digits.\n");
        return 0;
    }

    int i = 0;
    if (temp[i] < '6') {
        printf("Error : The first digit must be between 6 and 9\n");
        return 0;
    }

    while (temp[i] != 0) {
        if (!my_isdigit(temp[i])) {
            printf("Error : Other than digits any character is not allowed.\n");
            return 0;
        }
        i++;
    }

    for (i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].phone, temp) == 0) {
            printf("Error : Phone number must be unique.\n");
            return 0;
        }
    }

    return 1;
}

// Check the email format according to the rules implemented here and make sure the email is not already used.
int validate_Email(AddressBook *addressBook, char *temp) {
    
    int i, freq[128] = {0}, j = strlen(temp) - 1;
    char prev = 0;

    if (temp[0] == '@') {
        printf("Error : Email starts with '@'\n");
        return 0;
    }

    if (j < 7) {
        printf("Error : Email ID must contain atleast 7 characters.\n");
        return 0;
    }

    for (i = 0; temp[i] != 0; i++) {
        freq[temp[i]]++;

        if (freq['.'] > 1 || freq['@'] > 1) {
            printf("Error : Multiple '@' and '.' are not allowed.\n");
            return 0;
        }

        if (temp[i] != '@' && temp[i] != '.' && !my_islower(temp[i]) &&
            !my_isdigit(temp[i])) {
            printf("Error : Email ID contains only lowercase alphabets and "
                   "digits except '@' and '.'\n");
            return 0;
        }

        if (temp[i] == '@' && freq['.']) {

            printf("Error : The '.'(dot) must appear after '@' symbol.\n");
            return 0;
        }
        if (temp[i] == '.' && prev == '@') {
            printf(
                "Error : There must be atleast 1 character between @ and .\n");
            return 0;
        }
        prev=temp[i];
    }
    if (freq['@'] != 1) {
        printf("Error : Missing @\n");
        return 0;
    }

    if (freq['.'] != 1) {
        printf("Error : Missing '.'\n");
        return 0;
    }

    if (temp[j] != 'm' && temp[j - 1] != 'o' && temp[j - 2] != 'c' &&
        temp[j - 3] != '.') {
        printf("Error : No extra characters after .com\n");
        return 0;
    }

    for (i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].email, temp) == 0) {
            printf("Error : Email ID must be unique.\n");
            return 0;
        }
    }

    return 1;
}

// Sort the contacts alphabetically by name using bubble sort.
void sortName(AddressBook *addressBook) {
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
            if (strcasecmp(addressBook->contacts[j].name,
                           addressBook->contacts[j + 1].name) > 0) {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
}

// Sort the contacts alphabetically by name using bubble sort.
void sortPhone(AddressBook *addressBook) {
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
            if (strcmp(addressBook->contacts[j].phone,
                       addressBook->contacts[j + 1].phone) > 0) {
                // Temporary structure used to swap two complete contacts.
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
}

// Sort the contacts by email address using bubble sort.
void sortEmail(AddressBook *addressBook) {
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
            if (strcmp(addressBook->contacts[j].email,
                       addressBook->contacts[j + 1].email) > 0) {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
}

// Number of matches found by the latest search; also used for displayed serial numbers.
int srNo;
// Selected match number entered by the user when editing or deleting.
int Index;
// Maps each displayed search-result number to its original index in the contacts array.
int indexMap[MAX_CONTACTS];

// Find contacts whose names contain the entered text, without considering letter case, and display every match.
void searchName(AddressBook *addressBook) {
    // Search text entered by the user.
    char tempName[50];
    printf("\nEnter name to search : ");
    scanf("%49[^\n]", tempName);
    clearInputBuffer();
    printf("\n");
    srNo = 0;
    // Receives the address returned by the substring-search function; NULL means no match.
    char *ptr;
    for (int i = 0; i < addressBook->contactCount; i++) {
        ptr = my_strcasestr(addressBook->contacts[i].name, tempName);
        if (ptr != NULL) {
            indexMap[srNo++] = i;
            if (srNo == 1) {
                printf("+------------------------------------------------------------------------------------------------+\n");
                printf("\t\t\t\tSearched Contacts\n");
                printf("+------------------------------------------------------------------------------------------------+\n");
                printf("| %-5s   %-30s   %-15s   %-35s |\n", "Sr.No", "Name", "Phone", "Email");
                printf("+------------------------------------------------------------------------------------------------+\n");
            }
            printf("| %-5d   %-30s   %-15s   %-35s |\n", srNo,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    }
    if (!srNo)
        printf("Match not found\n");
    else
        printf("+------------------------------------------------------------------------------------------------+\n");
}

// Find contacts whose phone numbers contain the entered text and display every match.
void searchPhone(AddressBook *addressBook) {
    // Phone-number text the user wants to find.
    char tempPhone[20];
    printf("\nEnter phone number to search : ");
    scanf("%20[^\n]", tempPhone);
    clearInputBuffer();
    printf("\n");
    srNo = 0;
    char *ptr;
    for (int i = 0; i < addressBook->contactCount; i++) {
        ptr = strstr(addressBook->contacts[i].phone, tempPhone);
        if (ptr != NULL) {
            indexMap[srNo++] = i;
            if (srNo == 1) {
                printf("+------------------------------------------------------------------------------------------------+\n");
                printf("\t\t\t\tSearched Contacts\n");
                printf("+------------------------------------------------------------------------------------------------+\n");
                printf("| %-5s   %-30s   %-15s   %-35s |\n", "Sr.No", "Name",
                       "Phone", "Email");
                printf("+------------------------------------------------------------------------------------------------+\n");
            }
            printf("| %-5d   %-30s   %-15s   %-35s |\n", srNo,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    }
    if (!srNo)
        printf("Match not found\n");
    else
        printf("+------------------------------------------------------------------------------------------------+\n");
}

// Find contacts whose email addresses contain the entered text and display every match.
void searchEmail(AddressBook *addressBook) {
    // Email text the user wants to find.
    char tempEmail[50];
    printf("\nEnter email to search : ");
    scanf("%49[^\n]", tempEmail);
    clearInputBuffer();
    printf("\n");
    srNo = 0;
    char *ptr;
    for (int i = 0; i < addressBook->contactCount; i++) {
        ptr = strstr(addressBook->contacts[i].email, tempEmail);
        if (ptr != NULL) {
            indexMap[srNo++] = i;
            if (srNo == 1) {
                printf("+------------------------------------------------------------------------------------------------+\n");
                printf("\t\t\t\tSearched Contacts\n");
                printf("+------------------------------------------------------------------------------------------------+\n");
                printf("| %-5s   %-30s   %-15s   %-35s |\n", "Sr.No", "Name",
                       "Phone", "Email");
                printf("+------------------------------------------------------------------------------------------------+\n");
            }
            printf("| %-5d   %-30s   %-15s   %-35s |\n", srNo,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    }
    if (!srNo)
        printf("Match not found\n");
    else
        printf("+------------------------------------------------------------------------------------------------+\n");
}

// Read and validate a replacement name, then update the selected contact.
void editName(AddressBook *addressBook) {
    // Holds the replacement name until it passes validation
    char newName[50];

    printf("\nEnter the new name : ");
    scanf("%49[^\n]", newName);
    clearInputBuffer();

    if (validate_Name(newName)) {
        strcpy(addressBook->contacts[indexMap[Index - 1]].name, newName);
        printf("\nName changed successfully!\n");
    } else
        printf("\nInvalid input please enter valid username.\n");
}

// Read and validate a replacement phone number, then update the selected contact.
void editPhone(AddressBook *addressBook) {
    // Holds the replacement phone number until it passes validation.
    char newPhone[20];

    printf("\nEnter the new phone number : ");
    scanf("%19[^\n]", newPhone);
    clearInputBuffer();

    if (validate_Phone(addressBook, newPhone)) {
        strcpy(addressBook->contacts[indexMap[Index - 1]].phone, newPhone);
        printf("\nPhone number changed successfully!\n");
    } else
        printf("\nInvalid input please enter valid phone number.\n");
}

// Read and validate a replacement email address, then update the selected contact.
void editEmail(AddressBook *addressBook) {
    // Holds the replacement email until it passes validation.
    char newEmail[50];

    printf("\nEnter the new Email : ");
    scanf("%49[^\n]", newEmail);
    clearInputBuffer();

    if (validate_Email(addressBook, newEmail)) {
        strcpy(addressBook->contacts[indexMap[Index - 1]].email, newEmail);
        printf("\nEmail changed successfully!\n");
    } else
        printf("\nInvalid input please enter valid email.\n");
}

// Update the selected contact's name, phone number, and email address one by one. Stop if a validation step fails.
void editAll(AddressBook *addressBook) {
    // Temporary buffers for all three replacement fields.
    char newName[50], newPhone[20], newEmail[50];

    printf("\nEnter the new name : ");
    scanf("%49[^\n]", newName);
    clearInputBuffer();

    if (validate_Name(newName)) {
        strcpy(addressBook->contacts[indexMap[Index - 1]].name, newName);
        printf("\nName changed successfully!\n");
    } else {
        printf("\nInvalid input please enter valid username.\n");
        return;
    }

    printf("\nEnter the new phone : ");
    scanf("%20[^\n]", newPhone);
    clearInputBuffer();

    if (validate_Phone(addressBook, newPhone)) {
        strcpy(addressBook->contacts[indexMap[Index - 1]].phone, newPhone);
        printf("\nPhone number changed successfully!\n");
    } else {
        printf("\nInvalid input please enter valid phone number.\n");
        return;
    }

    printf("\nEnter the new Email : ");
    scanf("%49[^\n]", newEmail);
    clearInputBuffer();

    if (validate_Email(addressBook, newEmail)) {
        strcpy(addressBook->contacts[indexMap[Index - 1]].email, newEmail);
        printf("\nEmail changed successfully!\n");
    } else {
        printf("\nInvalid input please enter valid email.\n");
        return;
    }
}

// Use the results of the previous search to select a contact and choose which field to edit.
void edit(AddressBook *addressBook) {

    if (!srNo) {
        printf("\nNo match found search first.\n");
        return;
    }

    printf("\nEnter the serial no to edit (1 - %d): ", srNo);
    scanf("%d", &Index);
    putchar('\0');
    clearInputBuffer();

    if (Index < 1 || Index > srNo) {
        printf("\nInvalid serial number!\n");
        return;
    }
    
    printf("\n----------------------------------------------------\n");
    printf("Edit contact\n");
    printf("----------------------------------------------------\n");

    // Stores the user's edit or delete confirmation choice.
    char choice;
    printf("\nSelect edit criteria:\n");
    printf("1. Edit name\n");
    printf("2. Edit number\n");
    printf("3. Edit email\n");
    printf("4. Edit all\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%c", &choice);
    clearInputBuffer();
    switch (choice) {
    case '1':
        editName(addressBook);
        break;
    case '2':
        editPhone(addressBook);
        break;
    case '3':
        editEmail(addressBook);
        break;
    case '4':
        editAll(addressBook);
        break;
    case '5':
        break;
    default:
        printf("Invalid choice try again\n");
    }
}

// Use the previous search results to select a contact, ask for confirmation, and shift later contacts left to fill the removed slot.
void delete(AddressBook *addressBook) {
    if (!srNo) {
        printf("No match found search first.\n");
        return;
    }

    printf("\nEnter the serial no to delete (1 - %d): ", srNo);
    scanf("%d", &Index);
    putchar('\0');
    clearInputBuffer();

    if (Index < 1 || Index > srNo) {
        printf("Invalid serial number!\n");
        return;
    }

    printf("\n----------------------------------------------------\n");
    printf("Delete contact\n");
    printf("----------------------------------------------------\n");

    char choice;
    printf("\nDo you want to delete contact (Y/N): ");
    scanf("%c", &choice);

    switch (choice) {
    case 'Y':
        for (int i = indexMap[Index - 1]; i < addressBook->contactCount - 1;
             i++) {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--;
        printf("\nContact deleted successfully!\n");
        break;
    case 'N':
        break;
    default:
        printf("\nInvalid input! Enter (Y/N)\n");
    }
}

// Consume the remaining characters in the current input line so the next input operation starts cleanly.
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

// Return 1 when the supplied character is a lowercase English letter; otherwise return 0.
int my_islower(char a) {
    if (a >= 97 && a <= 122)
        return 1;
    return 0;
}

// Return 1 when the supplied character is an uppercase or lowercase English letter; otherwise return 0.
int my_isalpha(char a) {
    if ((a >= 65 && a <= 90) || (a >= 97 && a <= 122))
        return 1;
    return 0;
}

// Return 1 when the supplied character is a decimal digit; otherwise return 0.
int my_isdigit(char a) {
    if (a >= 48 && a <= 57)
        return 1;
    return 0;
}

// Convert an uppercase English letter to lowercase. Other characters are returned unchanged.
int my_tolower(int ch) {
    if (ch >= 'A' && ch <= 'Z')
        return ch + 32;

    return ch;
}

// Search for the needle inside the haystack without case sensitivity. Return a pointer to the first match, or NULL if no match exists.
char *my_strcasestr(const char *haystack, const char *needle) {
    if (*needle == '\0')
        return (char *)haystack;

    while (*haystack) {
        // h walks through the current candidate substring in the source text.
        const char *h = haystack;
        // n walks through the search text as characters are compared.
        const char *n = needle;

        while (*h && *n &&
               my_tolower((unsigned char)*h) == my_tolower((unsigned char)*n))
            h++, n++;

        if (*n == '\0')
            return (char *)haystack;

        haystack++;
    }

    return NULL;
}