#include <stdio.h>
#include "file.h"
/*
 * Function Name: saveContactsToFile
 * Description: Saves all contact details from the address book
 *              into a CSV file for permanent storage.
 */
void saveContactsToFile(AddressBook *addressBook) {
    // Open the contacts.csv file in write mode
    // Existing file contents will be overwritten
    FILE* fp=fopen("contacts.csv","w+");
    if(fp==NULL)
    {   
        // Check whether the file was opened successfully
        printf("File not exist\n");
    }
    // Traverse all available contacts in the address book
    for(int i=0;i<addressBook->contactcount;i++)
    {
        // Write name, phone number and email ID into the file
        // Store each contact record on a separate line
        fprintf(fp,"%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    // Close the file after completing the writing operation
    fclose(fp);
}
/*
 * Function Name: loadContactsFromFile
 * Description: Reads previously saved contact details from
 *              the contacts.csv file and loads them into
 *              the address book.
 */
void loadContactsFromFile(AddressBook *addressBook) {
    // Open the contacts.csv file in read mode
    FILE* fp=fopen("contacts.csv","r");

    if(fp==NULL)
    {
        // Check whether the file exists and was opened successfully
        printf("File not exist\n");
        return;
    }

    addressBook->contactcount=0;// Initialize the contact count before loading records
    // Read contact records until the maximum capacity is reached
    for(int i=0;i<MAX_CONTACTS;i++)
    {
        // Read name, phone number and email ID from the file
        // Stop reading if all three fields are not successfully read
       if(fscanf(fp,"%s %s %s",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email)!=3)
       {
            break;
       }
        // Increment the contact count after successfully loading a record
        addressBook->contactcount++;
    }  
    // Close the file after completing the reading operation
    fclose(fp); 

}
