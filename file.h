#ifndef FILE_H
#define FILE_H

#include "contact.h"

// Writes the current contacts to the contacts data file.
void saveContactsToFile(AddressBook *addressBook);

// Reads previously saved contacts from the contacts data file into memory.
void loadContactsFromFile(AddressBook *addressBook);

#endif
