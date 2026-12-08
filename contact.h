/*
 * File Name: contact.h
 * Description: Header file for the Address Book project.
 *              Contains structure definitions, constants
 *              and function declarations.
 */
// Prevent multiple inclusion of this header file
#ifndef CONTACT_H
#define CONTACT_H
// Define the maximum number of contacts that can be stored
#define MAX_CONTACTS 100
// Structure to store individual contact information
typedef struct {
    char name[50];  // Array to store the contact name
    char phone[20]; // Array to store the contact mobile number
    char email[50]; // Array to store the contact email ID
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];// Structure to manage the complete address book
    int contactcount;// Variable to maintain the total number of contacts
} AddressBook;
// Function declarations for Address Book operations
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
//void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
void loadContactsFromFile(AddressBook *addressBook);
//name validation defination


// End of header file inclusion guard
#endif
