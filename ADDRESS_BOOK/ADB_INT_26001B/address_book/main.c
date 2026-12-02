/*
Project Description :
The Address Book Management System is a console-based application developed using the C programming language that allows users to efficiently store, manage, and manipulate contact details.
The system maintains a collection of contacts, where each contact consists of:
Name
Mobile Number
Email ID
This project demonstrates the use of structures, arrays, file handling, and string manipulation in C.

Description of the functions : 
1. create_contact(AddressBook *)
Creates a new contact by taking user input for name, mobile, and email.
Validates the details and stores the contact in the address book.

2. list_contacts(AddressBook *)
Displays all the contacts stored in the address book.
Shows details like name, mobile number, and email in a formatted way.

3. search_contacts(AddressBook *)
Searches for contacts based on a key (name, mobile, or email).
Displays matching contact(s) if found, otherwise shows a not found message.

4. edit_contact(AddressBook *)
Modifies an existing contact’s details based on user selection.
Allows updating name, mobile number, or email after validation.

5. delete_contact(AddressBook *)
Deletes a contact from the address book based on user input.
Shifts remaining contacts to maintain proper structure.

6. save_contacts(AddressBook *)
Saves all contacts from memory into a file for permanent storage.
Ensures data persistence even after program termination.

7. load_contacts(AddressBook *)
Loads contacts from a file into the address book structure.
Restores previously saved data when the program starts.

8. validate_name(char *, AddressBook *)
Checks if the entered name is valid and not empty or invalid format.
Ensures proper naming conventions before storing.

9. validate_mobile(char *, AddressBook *)
Validates the mobile number format (digits, length, uniqueness).
Prevents duplicate or incorrect phone numbers.

10. validate_email(char *, AddressBook *)
Checks whether the email follows proper format (e.g., contains '@').
Ensures uniqueness and correctness before saving.
*/

#include <stdio.h>
#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;
    load_contacts(&addressbook);

    while (1)
    {
        printf(YELLOW "\n#----Address book menu----#\n\n" RESET); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Save and Exit\n");
        printf("\n");
        printf(BLUE "Enter the option : " RESET);
        scanf("%d", &option);
        printf("\n");

        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
            printf("Search Contact menu : \n");
            printf("1.Search by Name \n2.Search by Mobile number\n3.Search by Mail ID\n4.Exit\n");
            printf(BLUE "\nEnter the option : " RESET); /* Providing menu */
            
            search_contacts(&addressbook);
            break;
        }
        case 3:
            printf(YELLOW "Edit Contact menu : \n" RESET);
            printf("1.Edit Name \n2.Edit Mobile number\n3.Edit Mail ID\n4.Exit\n");
            printf(BLUE "\nEnter the option : " RESET); /* Providing menu */

            edit_contact(&addressbook);
            break;

        case 4:
        {
            printf(YELLOW "Delete Contact menu : \n" RESET);
            printf("1.Delete by Name \n2.Delete by Mobile number\n3.Delete by Mail ID\n4.Exit\n");
            printf(BLUE "\nEnter the option : " RESET); /* Providing menu */

            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
            printf(YELLOW "#----List Contacts----#\n" RESET);
            list_contacts(&addressbook);
            break;
        }

        case 6:
            printf("Saving contacts\n");
            save_contacts(&addressbook);
            break;

        case 7:
            printf("Saving and exiting...\n");
            save_contacts(&addressbook);
            return 0;

        default:
            printf(RED "Invalid option \n" RESET);
            break;
        }
    }
    return 0;
}