#include <stdio.h>
#include "contact.h"
#include <stdlib.h>

int main() {
    int choice;
     // Declare an AddressBook structure variable
    AddressBook addressBook;

    // Initialize the contact count to zero
    addressBook.contactcount = 0;

    // Load previously saved contacts from the file
    loadContactsFromFile(&addressBook);

    // Display the total number of contacts loaded
    printf("Total contacts loaded: %d\n",addressBook.contactcount);

    // Display the menu repeatedly until the user chooses Exit
    do {
        printf("|======================================|");
        printf("\n         Address Book Menu:          \n");
        printf("|======================================|\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("|======================================|\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {   
            case 1:
            // Add a new contact to the address book
                createContact(&addressBook);
                break;
            case 2:
            // Search for an existing contact
                searchContact(&addressBook);
                break;
            case 3:
            // Modify the details of an existing contact
                editContact(&addressBook);
                break;
            case 4:
            // Delete a contact from the address book
                deleteContact(&addressBook);
                break;
            case 5:
            // Display all available contacts
                listContacts(&addressBook);
                break;
            case 6:
            // Save all contacts to the file before exiting
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);

            // Terminate the program
                exit(0);
                break;
            default:
            //Display an error message for an invalid menu choice
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
