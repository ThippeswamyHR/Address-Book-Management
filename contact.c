#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
//#include "file.h"
#include <ctype.h>


// Global variables used for performing different validation operations 
int i,j,len,flag,count,attempt_count,k,m,res;

// Temporary character array used to store the input name
char temp[50];

// Function to check whether a character is an alphabet
int my_isalpha(char *temp)
{
// Return 1 if the character is an alphabet, otherwise return 0
    if (isalpha(*temp))
        return 1;
    else
        return 0;
}

// Function to check whether a character is a numeric digit
int my_isdigit(char *temp)
{
    if(isdigit(*temp))
        return 1;
    else
        return 0;
}

// Return 1 if the character is lowercase, otherwise return 0
int my_islower(char *temp)
{

    if(islower(*temp))
        return 1;
    else
        return 0;
}

// Function to validate the contact name 
int name_validation(AddressBook *addressBook,int i)
{

    attempt_count=0;// Initialize the number of validation attempts
     do
    {
        flag=0;// Reset the validation flag before checking the name
       
        scanf(" %[^\n]",addressBook->contacts[i].name);// Read the name entered by the user
        strcpy(temp,addressBook->contacts[i].name);// Copy the entered name into a temporary array
        len=(int)strlen(temp);// Calculate the length of the entered name

        if(len>3) // Check whether the name contains more than 3 characters
        {
            for(j=0;temp[j]!='\0';j++) // Traverse each character of the entered name
            {
                
                if(my_isalpha(&temp[j])==1||temp[j]==' ')// Check whether the current character is an alphabet by calling the is_alpha function
                {                                        //or its also allowed the space
                    flag=1; // Mark the name as valid so far
                }
                else
                {
                    flag=0;// Reject the name if a non-alphabet character is found
                    break;
                }
            }
        }
        else
        {
            printf("Invalid name please re-entered name: ");  
        }
        if(flag==0)
        {
            printf("Invalid name please re-enterd name: ");
        }
         attempt_count++;// Increment the validation attempt counter

    } while (flag==0&&attempt_count<3);//condtion not true againe run the loop enter the currect name 

    if(attempt_count==3)
    {
        printf("Maximum attempts reached\n");
        return 1;
    }
    else
    {
     // Return 0 when the entered name is valid
        return 0;
    }
    
}

// Function to validate the mobile number of a contact
int number_validation(AddressBook *addressBook,int i)
{
    
     attempt_count = 0; // Initialize the number of validation attempts
    // Repeat validation until a valid number is entered or maximum attempts are reached    
    do
    {
    // Reset validation flag and digit counter for each attempt
        flag = 0;
        count = 0;
        scanf(" %19[^\n]", addressBook->contacts[i].phone); // Read the mobile number entered by the user

        strcpy(temp, addressBook->contacts[i].phone);// Copy the entered mobile number into a temporary array

        // Check whether all characters in the mobile number are digits
        for(j = 0; temp[j] != '\0'; j++)
        {
            if(my_isdigit(&temp[j]) == 1)
                count++;
            else
            {
                flag = 1;
                break;
            }
        }

        // Validate the mobile number length and first digit
        // The number must contain exactly 10 digits
        // The first digit must be between 6 and 9
        if(count != 10 || temp[0] < '6' || temp[0] > '9')
            flag = 1;

         // Check whether the entered mobile number already exists
        // in the address book
        if(flag == 0)
        {
            for(k = 0; k < addressBook->contactcount; k++)
            {
                if(k == i)
                {
                    continue;
                }
                if(strcmp(temp, addressBook->contacts[k].phone) == 0) // Compare the entered number with existing contact numbers
                {
                    flag = 2;
                    break;
                }
            }
        }
        // Display an appropriate error message based on validation result
        if(flag == 2)
            printf("Mobile number already exists. Enter another number: ");
        else if(flag == 1)
            printf("Invalid mobile number. Enter again: ");

        attempt_count++;

    } while(flag != 0 && attempt_count < 3);

    if(attempt_count==3)
    {
        printf("Maximum attempts reached\n");
        return 1;
    }
     else
    {
    // Return 0 if the mobile number is valid and unique
        return 0;
    }
}

// Function to validate the email ID of a contact
int email_validation(AddressBook *addressBook,int i)
{
// Initialize the number of validation attempts
    attempt_count=0;
 // Repeat validation until a valid email is entered or maximum attempts are reached
    do
    {
    // Reset validation flag and @ symbol counter for each attempt
        flag=0;
        count=0;
         scanf(" %49[^\n]", temp);// Read the email ID entered by the user
        strcpy(addressBook->contacts[i].email,temp); // Copy the entered email ID into the current contact's email field
        len=strlen(temp);
        for(k=0;temp[k]!='\0';k++)// Traverse each character of the entered email ID
        {
            if(temp[k]=='@')// Count the number of one @ symbols present in the email ID
            {
                count++;
            }
            // Allow only lowercase alphabets, digits, dot, underscore and @
            if((my_islower(&temp[k])||my_isdigit(&temp[k])||temp[k]=='.'||temp[k]=='_'||temp[k]=='@')!=1)
            {
                flag=1;
                printf("Email must containe alphabet and numeric also include(.),(_),(@): ");
                break;
            }
        }
        char *ptr=strrchr(temp,'.');
        if(ptr==NULL||strcmp(ptr,".com")!=0)
        {
            flag=1;
            printf("email not end with '.com', enter again: ");
        }
        // Check whether the email contains exactly one @ symbol
        if(count!=1)
        {
            flag=1;
            printf("Multiplr @ symble are not allowed (or) Missing @ symble: ");
        }
        for(k=0;k<addressBook->contactcount;k++) // Check whether the entered email ID already exists in the address book
        {
            if(k==i)
            continue;
            if(strcmp(temp,addressBook->contacts[k].email)==0)
            {
                flag=1;
                printf("This emaile id already existing re enter: ");
                break;
            }
        }

        attempt_count++;
        
        } while (flag!=0 && attempt_count<3);
        // Check whether the entered email ID passed all validation conditions
        if (flag == 0)
        {
        // Store the validated email ID in the current contact
            strcpy(addressBook->contacts[i].email, temp);
        // Return 0 to indicate successful validation
            return 0;
        }
        // Return 1 if email validation fails
        return 1;

}

//List the all contacats
void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    printf("By mistake enter 5 in main function  press(1)->Return back to main function or press(0)-> 'CONTINUE': ");
    scanf("%d",&m);
    if(m)
    {
        return;
    }
    //list the alla contats addres,email,phone number
    printf("===============================================================================\n");
    printf("                         ::: LIST ALL CONTACTS :::\n");
    printf("===============================================================================\n");
    printf("%-5s %-20s %-15s %-30s\n","Sl.No", "Name", "Phone Number", "Email Id");
    printf("===============================================================================\n");
    for( k=0;k<addressBook->contactcount;k++)
    {
        printf("%-5d.%-20s %-15s %-30s\n",k+1,addressBook->contacts[k].name,addressBook->contacts[k].phone,addressBook->contacts[k].email);
        
    }
    printf("===============================================================================\n");
}

//Define the logic for Creates new contacts
void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    
    printf("By mistake enter 1 in main function  press(1)->'EXIT' or press(0)-> 'CONTINUE': ");
    scanf("%d",&m);
    if(m)
    {
        return;
    }
    int i=addressBook->contactcount;
    // int j,len,flag,count,attempt_count=0,res;
    // char temp[50];
    printf("Enter the Name: ");
     res=name_validation(addressBook,i);//check name is valid or not done by calling the function
    if(res==1)//res =0 name not valid return main menu
    {
        return;
    }
    printf("Enter the number: ");
    res=number_validation(addressBook,i);//number validation done by calling to number validation function
    if(res==1)//if res =0 number bot valide return to main menu
    {
        return;
    }
   
    printf("Enter the Emaile id: ");
    res = email_validation(addressBook,i);//emaile validation done by calling to emaile validation funtion
    
        if(res== 0)//res if res=1 email not valid
        {
            addressBook->contactcount++;
            printf("Contact created successfully\n");
        }
        else
        {
            printf("Number not saved. Maximum attempts reached.\n");
            
        } 
}


//Define the logc for Search the contacts
void searchContact(AddressBook *addressBook) 
{
    printf("By mistake enter 2 in main function  press(1)->'EXIT' or press(0)-> 'CONTINUE': ");
    scanf("%d",&m);
    if(m)// Exit the search function if the user chooses 1
    {
        return;
    }
    /* Display the search menu and allow the user to select a search option */
    printf("====================\n");
    printf("    :::MENU:::    \n\n");
    printf("====================\n");
    printf("1.Search by Name\n");
    printf("2.Search by Phone\n");
    printf("3.Search by Emaile id\n");
    printf("====================\n");
    int choice;// Declare a variable to store the user's search choice
    printf("Choose choice\n");
    scanf("%d",&choice);
    // Read the search option selected by the user
    char name[50];
    char phone[20];
    char email[50];
    int i,flag=0,attempt_count=0;// Declare variables used for searching and validation
    if(addressBook->contactcount==0)
    {
        printf("Contact not svaed please creat contact\n");// Display a message if no contacts are available
        return;
    }
    // Repeat the search operation until a contact is found
    // or the maximum number of attempts is reached
    do
    {   // Perform the search operation based on the user's choice  
        switch(choice)
        {
            case 1:
                printf("Enter the name: ");
                scanf(" %[^\n]",name);
                printf("|========================================================================|\n");
                printf("                         SEARCHED NAME                                    \n");
                printf("|========================================================================|\n");
                for( i=0;i<addressBook->contactcount;i++)// Traverse all contacts to find a matching name
                {
                    if(strcasecmp(name,addressBook->contacts[i].name)==0)
                    {
                        printf("%d. %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        
                        flag=1;
                    }
                    
                }
                if(flag==1)
                printf("|========================================================================|\n");
                
                if(flag==0)
                {
                    printf("Name is not found: ");
                }
               break;
            case 2:
                scanf(" %[^\n]",phone);// Search for a contact using the mobile number
                for( i=0;i<addressBook->contactcount;i++)// Traverse all contacts to find a matching phone number
                {
                    if(strcasecmp(phone,addressBook->contacts[i].phone)==0)
                    {
                        printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        flag=1;
                        break;
                        
                    }
                    
                }
                if(flag==0)
                {
                    printf("phone number not found: ");
                }
            break;
            case 3:
                scanf(" %[^\n]",email);// Search for a contact using the email ID
                for( i=0;i<addressBook->contactcount;i++) // Traverse all contacts to find a matching email ID
                {
                    if(strcasecmp(email,addressBook->contacts[i].email)==0)
                    {
                        printf("%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        flag=1;
                        break;
                    }
                    
                }
                if(flag==0)
                {
                    printf("emaile id not found: ");
                }
                break;
            default:// Display an error message for an invalid search option
                printf("invalid choice enter againe: ");
                flag=0;
        }
        attempt_count++;//Increment the number of search attempts

    }while(flag!=1&&attempt_count<3);
    // Exit the search function after three unsuccessful attempts
    if(attempt_count==3)
    {
        return;
    }
}

/* Function to edit the details of an existing contact */
void editContact(AddressBook *addressBook)
{
// Ask the user whether they want to return to the main menu
    printf("By mistake enter 3 in main function  press(1)->Return back to main function or press(0)-> 'CONTINUE': ");
    scanf("%d",&m);
    if(m)
    {
        return;
    }
// Declare temporary arrays to store the contact details
    char name[50];
    char phone[50];
    char emaile[50];
    int index=0,temp_var[5],val;// Declare variables for storing contact positions and validation results
    printf("\nsearch contact: \n");
    printf("Enter name: ");
    do
    {
        flag=0;// Reset the search flag before checking
        scanf("%s",name);// Read the contact name entered by the user
        for(int k=0;k<addressBook->contactcount;k++) // Traverse all existing contacts to find matching names    
        {
        // Compare names without considering uppercase or lowercase differences    
            if(strcasecmp(name,addressBook->contacts[k].name)==0)
            {
                temp_var[index++]=k;// Store the index of the matching contact
                printf("Name: %s\nPhone number: %s\nEmail id: %s\n",addressBook->contacts[k].name,addressBook->contacts[k].phone,addressBook->contacts[k].email);
                printf("position:-  %d\n",k); 
                printf("---------------------------------------------------------------------------\n");
                flag=1;
            }
        }
        if(flag==0) // Display an error message if the entered name is not found
        printf("Name not found re enter: ");
    }while(flag!=1);
     // Display the available editing options
    printf("|-----::: MENU :::-----|\n");
    printf("========================\n");
    printf("1.Edit by Name\n");
    printf("2.Edit by Phone\n");
    printf("2.Edit by Maile id\n");
    printf("4.Edit all\n");
    printf("************************\n");
    int choise;
    printf("Enter choise: ");
    scanf("%d",&choise);// Read the editing option selected by the user
    // Repeat the editing operation until the required operation succeeds
    do
    {
           
        switch(choise)// Perform the editing operation based on the selected option
        {
            case 1:// Edit the name of the selected contact
                printf("Enter the position: ");
                scanf("%d",&val);
                // Verify whether the entered position belongs to a matching contact
                do{
                    flag=0;
                    for(k=0;k<index;k++)
                    {
                    // Check whether the entered position matches a stored index
                        if(temp_var[k]==val)
                        {
                            flag=1;
                            j=val;
                            break;
                        }
                    }
                    if(flag==0) // Ask the user to enter a valid contact position
                    {
                        printf("index not found re enter proper position\n");
                    }
                }while(flag!=1);
                if(flag==1)  // Perform name validation and update the selected contact
                {
                    for(k=j;k<addressBook->contactcount;k++)
                    {
                    res=name_validation(addressBook,k);// Validate the new name before updating the contact
                        if(res==1)
                        {
                            printf("Name Edit not successfully completed\n");
                            return;
                        }
                        else
                        {
                            printf("Name edit successfully\n");
                           
                        }
                        
                    }
                }
                break;
            case 2: 
            // Edit the mobile number of the selected contact
                printf("Enter position: ");
                scanf("%d",&val);
                for(k=0;k<index;k++)
                {
                    if(temp_var[k]==val)
                    {
                        flag=1;
                        j=val;
                        break;
                    }
                }
                if(flag==0)// Display an error message if the position is invalid
                {
                    printf("index not found re enter proper position\n");
                }
                if(flag==1)// Update the mobile number if the position is valid
                {
                    for(k=j;k<addressBook->contactcount;k++)
                    {   
                        printf("Enter the new number: ");
                        res=number_validation(addressBook,k);// Read and validate the new mobile number
                        if(res==1)
                        {
                            printf("number Edit not successfully completed\n");
                           flag=0;
                        }
                        else
                        {
                            printf("number Edit successfully\n");
                            return;
                        }
                                        
                    }
                }
                break;
            case 3:
                printf("Enter position: ");// Edit the email ID of the selected contact
                scanf("%d",&val);
                for(k=0;k<index;k++)// Check whether the entered position belongs to a matching contact
                {
                    if(temp_var[k]==val)
                    {
                        flag=1;
                        j=val;
                        break;
                    }
                }
                if(flag==0)
                {
                    printf("index not found re enter proper poition\n");
                }
                if(flag==1)
                {
                    for(k=j;k<addressBook->contactcount;k++) // Update the email ID if the position is valid
                    {
                        printf("Enter the new Email id: ");
                        res = email_validation(addressBook,k);// Read and validate the new email ID

                        if(res==0)
                        {
                            printf("Email edited succesfully\n");
                            return;
                        }
                        else
                        {
                            printf("Email Edit not successfully completed\n");
                            flag=0;
                        }
                        
                    }
                }
                break;
            case 4:
               // Edit all details of the selected contact
                int sel;
                printf("Enter position: ");
                scanf("%d",&val);// Read the position of the contact to be modified
                for(k=0;k<index;k++) // Verify whether the entered position belongs to a matching contact
                {
                    if(temp_var[k]==val)
                    {
                        flag=1;
                        sel=val;
                        break;
                    }
                }
                if(flag==0)
                {
                    printf("index not found re enter proper poition\n");
                }
                if(flag==1)// Update all three fields if the selected position is valid
                {
                        
                    printf("Enter new name: ");// Read and validate the new contact name
                    res=name_validation(addressBook,sel);//function calling for validae the name
                    if(res==1)
                    {
                        printf("Name Edit not successfully completed\n");
                        flag=0;
                        // break;
                    }
                    else
                    {
                        printf("Name edit successfully\n");
                        flag=1;
                        
                    }
                    printf("Enter the new number: ");// Read and validate the new contact phone number
                    res=number_validation(addressBook,sel);//function calling for validate the phone number
                    if(res==1)
                    {
                        printf("number Edit not successfully completed\n");
                        flag=0;
                        // break;
                    }
                    else
                    {
                        printf("number Edit successfully\n");
                        flag=1;                                                       
                    }
                    printf("Enter the new Email id: ");// Read and validate the new contact email
                    res = email_validation(addressBook,sel);//function callinf for validate the email
                    if(res==0)
                    {
                        printf("Email edited succesfully\n");
                        flag=1;
                    }
                    else
                    {
                        printf("Email Edit not successfully completed\n");
                        flag=0;
                    }
                        
                    
                }       
        }
    }while(flag!=1);
    
}
/* Function to delete a single contact or all contacts from the address book */
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    printf("By mistake enter 4 in main function  press(1)->Return back to main function or press(0)-> 'CONTINUE': ");
    scanf("%d",&m);
    if(m)
    {
        return;
    }
    // Declare temporary arrays to store contact details
    char name[50];
    char phone[50];
    char emaile[50];
    char ch;// Variable to store the user's confirmation character
    int index=0,temp_var[5],val,sel;// Declare variables for storing matching contact positions and selection
    // Repeat the deletion operation until it is completed or cancelled
    do
    {   // Display the contact deletion menu 
        printf("========================\n");
        printf("|-----::: MENU :::-----|\n");
        printf("========================\n");
        printf("1.Delet perticuler contact\n");
        printf("2.Delet all contact\n");
        printf("========================\n");
        int choise;
        printf("Enter the choise: ");
        scanf("%d",&choise); // Declare a variable to store the user's menu choice
        flag=0;
        switch(choise)
        {
            case 1:// Repeat the deletion operation until it is completed or cancelled
                do
                {   
                    printf("Enter the name: ");
                    scanf("%s",name);// Read the deletion option selected by the user
                    for(int k=0;k<addressBook->contactcount;k++)// Traverse all existing contacts to find matching names
                    {
                        
                        if(strcasecmp(name,addressBook->contacts[k].name)==0)
                        {
                            temp_var[index++]=k;
                            printf("Name: %s\nPhone number: %s\nEmail id: %s\n",addressBook->contacts[k].name,addressBook->contacts[k].phone,addressBook->contacts[k].email);
                            printf("position:-  %d\n",k); 
                            printf("---------------------------------------------------------------------------\n");
                            flag=1; // Set flag to 1 when a valid position is found
                        }
                    }
                    if(flag==0)// Display an error message if the contact is not found
                    printf("Name not found re enter: ");
                }while(flag!=1);
                printf("Enter the position of the  deleted contact: ");
                scanf("%d",&val);// Read the position of the contact selected for deletion
                for(j=0;j<index;j++) // Verify whether the entered position belongs to a matching contact
                {
                    if(val==temp_var[j])
                    {
                        sel=temp_var[j]; // Store the selected contact position
                        flag=1;
                        break;
                    }
                }
                if(flag==0)
                {
                    printf("You entered an invalid position.\n");
                    flag=0;
                }
                // Ask the user to confirm the deletion operation
                printf("Are you confirm to delet perticuler contact\n");
                printf("if Delete-->Y on if no-- N: ");
                scanf(" %c",&ch);
                if(ch=='Y'||ch=='y')// Delete the selected contact if the user confirms
                {
                    // Shift all subsequent contacts one position to the left
                    // to overwrite the deleted contact
                    for(k=sel;k<addressBook->contactcount-1;k++)
                    {
                            addressBook->contacts[k] = addressBook->contacts[k+1];
                                    
                    }
                    addressBook->contactcount--; // Decrease the total contact count by one
                    printf("Contact is deleted successfully\n");
                    return;
                    flag=1;
                }
                else if(ch=='N'||ch=='n')// Cancel the deletion if the user selects N
                {
                    printf("Deletion cancelled\n");
                    flag=1;
                }  
                else
                printf("Invalid choise\n");
                flag=0;
                break;
            case 2:// Ask the user to confirm deletion of all contacts
                printf("Are you confirm to delet all contacts Yes-->(Y) or No-->(N): ");
                scanf(" %c",&ch);
                if(ch=='Y'||ch=='y')// Delete all contacts if the user confirms
                {
                    addressBook->contactcount=0;
                    printf("All contacts deleted successfully.\n");
                    return;
                    flag=1;
                }
                else if(ch=='N'||ch=='n')// Cancel the deletion if the user selects N
                {
                    printf("Deletion cancelled.\n");
                    return;
                }
                
                break;
            default:// Display an error message for an invalid menu selection
                printf("Invalid chois reenter: ");
                flag=0;
        }
             
    }while(flag!=1);
}
