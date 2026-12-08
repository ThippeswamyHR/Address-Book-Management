
// Header file for Address Book file handling operations

// Prevent multiple inclusion of file.h
#ifndef FILE_H
#define FILE_H

// Include contact.h to access AddressBook structure definition
#include "contact.h"

// Function declaration to save all contact details into a file
void saveContactsToFile(AddressBook *addressBook);
// Function declaration to load previously saved contacts from a file   
void loadContactsFromFile(AddressBook *addressBook);
// End of header file inclusion guard
#endif
