#include <stdio.h>
#include "contact.h"
#include <string.h>
#include <ctype.h>

// NAME VALIDATION
Status validate_name(char *name, AddressBook *addressbook)
{
    for (int i = 0; name[i] != '\0'; i++) // traverse each character in name
    {
        if (!(isalpha(name[i]) || name[i] == ' ')) // allow only alphabets and spaces
        {
            printf(RED "Error: Name should contain only alphabets and spaces\n" RESET);
            return Failure; // return failure if invalid character found
        }
    }
    return Success; // return success if all characters are valid
}

// MOBILE VALIDATION
Status validate_mobile(char *mobile, AddressBook *addressbook)
{
    if (strlen(mobile) != 10) // length check
    {
        printf(RED "Error: Mobile number must be 10 digits\n" RESET);
        return Failure; // invalid length
    }

    for (int i = 0; i < 10; i++) // digit check
    {
        if (!isdigit(mobile[i]))
        {
            printf(RED "Error: Mobile number should contain only digits\n" RESET);
            return Failure; // invalid character found
        }
    }

    if (mobile[0] < '6' || mobile[0] > '9') // first digit check
    {
        printf(RED "Error: Mobile number should start from 6 to 9\n"RESET);
        return Failure; // invalid starting digit
    }

    for (int i = 0; i < addressbook->contact_count; i++) // uniqueness check
    {
        if (strcmp(addressbook->contact_details[i].Mobile_number, mobile) == 0)
        {
            printf(RED "Error: Mobile number already exists\n" RESET);
            return Failure; // duplicate mobile number found
        }
    }
    return Success; // mobile number is valid
}

// EMAIL VALIDATION
Status validate_email(char *email, AddressBook *addressbook)
{
    int at = -1, dot = -1; // store positions of '@' and '.'

    for (int i = 0; email[i] != '\0'; i++)   // check lowercase + find @ and .
    {
        if (!islower(email[i]) && !isdigit(email[i]) && email[i] != '@' && email[i] != '.')
        {
            printf(RED "Error: Email should contain only lowercase letters\n" RESET);
            return Failure;
        }

        if (email[i] == '@') // store position of '@'
            at = i;

        if (email[i] == '.') // store position of '.'
            dot = i;
    }

    if (at == -1 || dot == -1 || dot < at) // check presence and correct order of '@' and '.'
    {
        printf(RED "Error: Email must contain @ and .com\n" RESET);
        return Failure;
    }

    if (strcmp(&email[dot], ".com") != 0) // check if email ends with ".com"
    {
        printf(RED "Error: Email must end with .com\n" RESET);
        return Failure;
    }

    if (dot - at <= 1)  // domain between @ and .com
    {
        printf(RED "Error: Domain name missing\n" RESET);
        return Failure;
    }

    int digit_found = 0;  // digits before @
    for (int i = 0; i < at; i++)
    {
        if (isdigit(email[i]))
        {
            digit_found = 1;
            break;
        }
    }

    if (!digit_found)
    {
        printf(RED "Error: Email must contain digits before @\n" RESET);
        return Failure;
    }

    for (int i = 0; i < addressbook->contact_count; i++) // uniqueness
    {
        if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0)
        {
            printf(RED "Error: Email already exists\n" RESET);
            return Failure;
        }
    }
    return Success;
}

// CREATE CONTACT FUNCTION
Status create_contact(AddressBook *addressbook)
{
    char choice;

    while (1) // loop to allow multiple contact creation
    {
        if (addressbook->contact_count >= 100) // check if contact list is full
        {
           printf(RED "\nError: Address book is full! Cannot add more contacts.\n" RESET);
           return Failure; // stop further insertion
        }
        
        int i = addressbook->contact_count;

        while (1) // NAME validation loop
        {
            printf("Enter Name: ");
            scanf(" %[^\n]", addressbook->contact_details[i].Name);

            if (validate_name(addressbook->contact_details[i].Name, addressbook) == Success) // validate name
                break;
        }

        while (1) // MOBILE validation loop
        {
            printf("Enter Mobile Number: ");
            scanf("%s", addressbook->contact_details[i].Mobile_number);

            if (validate_mobile(addressbook->contact_details[i].Mobile_number, addressbook) == Success) // validate number
                break;
        }

        while (1) // EMAIL validation loop
        {
            printf("Enter Email ID: ");
            scanf("%s", addressbook->contact_details[i].Mail_ID);

            if (validate_email(addressbook->contact_details[i].Mail_ID, addressbook) == Success) // validate mail_id
                break;
        }

        printf(GREEN "\nContact created successfully!\n" RESET);

        addressbook->contact_count++;

        printf(BLUE "\nDo you want to create another contact? (y/n): " RESET); // ASK USER
        scanf(" %c", &choice);

        if (choice == 'n' || choice == 'N') // check if user wants to stop
            break;
    }
    return Success;
}

// SEARCH CONTACT FUNCTION
Status search_contacts(AddressBook *addressbook)
{
    int choice;

    scanf("%d", &choice);

    int found = 0; // flag to check if contact is found

    if (choice == 1) // SEARCH BY NAME
    {
      char name[32];
      printf("\nEnter name: ");
      scanf(" %[^\n]", name);

      int matches[100], count = 0;

      for (int i = 0; i < addressbook->contact_count; i++)
      {
          if (strcasecmp(addressbook->contact_details[i].Name, name) == 0) // compare names
           {
              matches[count++] = i; // store matching index

              printf(GREEN "\nMatch %d\n" RESET, count);
              printf("Name   : %s\n", addressbook->contact_details[i].Name);
              printf("Mobile : %s\n", addressbook->contact_details[i].Mobile_number);
              printf("Email  : %s\n", addressbook->contact_details[i].Mail_ID);
           }
      }

      if (count == 1) // only one match found
      {
         int idx = matches[0]; // get index

         printf(GREEN "\nContact Found:\n" RESET);
         printf("Name   : %s\n", addressbook->contact_details[idx].Name);
         printf("Mobile : %s\n", addressbook->contact_details[idx].Mobile_number);
         printf("Email  : %s\n", addressbook->contact_details[idx].Mail_ID);
         found = 1;
      }
      
      else if (count > 1) // multiple matches found
      {
        char key[35];

        printf("\nEnter mobile or email to select: ");
        scanf("%s", key);

        for (int i = 0; i < count; i++) // search among matched contacts
        {
           int idx = matches[i];

           if (strcmp(addressbook->contact_details[idx].Mobile_number, key) == 0 ||
              strcmp(addressbook->contact_details[idx].Mail_ID, key) == 0)  // match mobile or email
           {
              printf(GREEN "\nContact Found:\n" RESET);
              printf("Name   : %s\n", addressbook->contact_details[idx].Name);
              printf("Mobile : %s\n", addressbook->contact_details[idx].Mobile_number);
              printf("Email  : %s\n", addressbook->contact_details[idx].Mail_ID);
              return Success;
           }
        }

        printf(RED "\nInvalid selection!\n" RESET);
      }
    }

    // SEARCH BY PHONE
    else if (choice == 2)
     {
        char phone[11];
        printf("\nEnter phone number: ");
        scanf("%s", phone);

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mobile_number, phone) == 0) // match phone
            {
                printf(GREEN "\nContact Found:\n" RESET);
                printf("Name   : %s\n", addressbook->contact_details[i].Name);
                printf("Mobile : %s\n", addressbook->contact_details[i].Mobile_number);
                printf("Email  : %s\n", addressbook->contact_details[i].Mail_ID);
                found = 1; // set flag
            }
        }
     }

    // SEARCH BY EMAIL
    else if (choice == 3)
    {
        char email[35];
        printf("\nEnter email: ");
        scanf("%s", email);

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0) // match email
            {
                printf(GREEN "\nContact Found:\n" RESET);
                printf("Name   : %s\n", addressbook->contact_details[i].Name);
                printf("Mobile : %s\n", addressbook->contact_details[i].Mobile_number);
                printf("Email  : %s\n", addressbook->contact_details[i].Mail_ID);
                found = 1; // set flag
            }
        }
    }

    if (!found)
        printf(RED "\nContact not found!\n" RESET);

    return Success;
}

// EDIT CONTACT FUNCTION
Status edit_contact(AddressBook *addressbook)
{
    int choice;
    scanf("%d", &choice);

    int found = 0;

    if (choice == 1)  // EDIT BY NAME
    {
        char name[32];
        printf("\nEnter name to edit: ");
        scanf(" %[^\n]", name);

        int matches[100], count = 0; // store matching indices and count

        for (int i = 0; i < addressbook->contact_count; i++) // find matches
        {
            if (strcasecmp(addressbook->contact_details[i].Name, name) == 0) // compare names
            {
                matches[count++] = i; // store matched index

                printf(BLUE "\nMatch %d\n" RESET, count);
                printf("Name   : %s\n", addressbook->contact_details[i].Name);
                printf("Mobile : %s\n", addressbook->contact_details[i].Mobile_number);
                printf("Email  : %s\n", addressbook->contact_details[i].Mail_ID);
            }
        }

        if (count == 0) // no matches found
        {
            printf(RED "\nContact not found!\n" RESET);
            return Success;
        }

        int idx;

        if (count == 1) // only one match found
        {
            idx = matches[0];
        }
        else
        {
            char key[35];
            printf("\nEnter mobile or email to select: ");
            scanf("%s", key);

            int selected = 0; // flag to check valid selection

            for (int i = 0; i < count; i++) // search among matched contacts
            {
                if (strcmp(addressbook->contact_details[matches[i]].Mobile_number, key) == 0 ||
                    strcmp(addressbook->contact_details[matches[i]].Mail_ID, key) == 0) // match mobile or email
                {
                    idx = matches[i]; // store selected index
                    selected = 1;
                    break;
                }
            }

            if (!selected)
            {
                printf(RED "\nInvalid selection!\n" RESET);
                return Success;
            }
        }

        while (1)  // VALIDATE NEW NAME
        {
            char new_name[32];

            printf("\nEnter new name: ");
            scanf(" %[^\n]", new_name);

            if (validate_name(new_name, addressbook) == Success) // validate new name
            {
                strcpy(addressbook->contact_details[idx].Name, new_name); // update name
                break;
            }
        }

        printf(GREEN "\nName updated successfully!\n" RESET);
    }

    // EDIT MOBILE
    else if (choice == 2)
    {
        char phone[11];
        printf("\nEnter phone number to edit: ");
        scanf("%s", phone);

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mobile_number, phone) == 0) // match mobile
            {
                found = 1; // contact found

                while (1) // loop until valid new mobile
                {
                    char new_mobile[11];

                    printf("\nEnter new phone number: ");
                    scanf("%s", new_mobile);

                    if (validate_mobile(new_mobile, addressbook) == Success) // validate mobile
                    {
                        strcpy(addressbook->contact_details[i].Mobile_number, new_mobile); // update mobile
                        break;
                    }
                }

                printf(GREEN "\nPhone number updated successfully!\n" RESET);
                return Success;
            }
        }

        if (!found) // mobile not found
            printf(RED "\nContact not found!\n" RESET);
    }

    // EDIT EMAIL
    else if (choice == 3)
    {
        char email[35];
        printf("\nEnter mail ID to edit: ");
        scanf("%s", email);

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0) // match email
            {
                found = 1; // contact found

                while (1) // loop until valid new email
                {
                    char new_email[35];

                    printf("\nEnter new mail ID: ");
                    scanf("%s", new_email);

                    if (validate_email(new_email, addressbook) == Success)  // validate email
                    {
                        strcpy(addressbook->contact_details[i].Mail_ID, new_email); // update email
                        break;
                    }
                }

                printf(GREEN "\nMail ID updated successfully!\n" RESET);
                return Success;
            }
        }

        if (!found) // email not found
            printf(RED "\nContact not found!\n" RESET);
    }

    return Success;
}

// LIST CONTACT FUNCTION
void list_contacts(AddressBook *addressbook)
{
    // Check if no contacts
    if (addressbook->contact_count == 0)
    {
        printf(RED "\n\nNo contacts found!\n" RESET);
        return;
    }

    // Display contacts
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        printf(GREEN "\nContact %d\n" RESET, i + 1);

        printf("Name   : %s\n", addressbook->contact_details[i].Name);
        printf("Mobile : %s\n", addressbook->contact_details[i].Mobile_number);
        printf("Email  : %s\n", addressbook->contact_details[i].Mail_ID);
    }
}

// DELETE CONTACT FUNCTION
Status delete_contact(AddressBook *addressbook)
{
    int choice;
    scanf("%d", &choice);

    int found = 0; // flag to check if contact is found

    // DELETE BY NAME
    if (choice == 1)
    {
        char name[32];
        printf("\nEnter name to delete: ");
        scanf(" %[^\n]", name);

        int matches[100], count = 0;

        // find matching contacts by name
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcasecmp(addressbook->contact_details[i].Name, name) == 0) // cpmpare names
            {
                matches[count++] = i; // store matched index

                printf(BLUE "\nMatch %d\n" RESET, count);
                printf("Name   : %s\n", addressbook->contact_details[i].Name);
                printf("Mobile : %s\n", addressbook->contact_details[i].Mobile_number);
                printf("Email  : %s\n", addressbook->contact_details[i].Mail_ID);
            }
        }

        if (count == 0) // no matches found
        {
            printf(RED "\nContact not found!\n" RESET);
            return Success;
        }

        int idx;

        if (count == 1) // only one match found
        {
            idx = matches[0];
        }
        else
        {
            char key[35];
            printf("\nEnter mobile or email to delete: ");
            scanf("%s", key);

            int selected = 0;

            for (int i = 0; i < count; i++)
            {
                if (strcmp(addressbook->contact_details[matches[i]].Mobile_number, key) == 0 ||
                    strcmp(addressbook->contact_details[matches[i]].Mail_ID, key) == 0) // match mobile or email
                {
                    idx = matches[i]; // store selected index
                    selected = 1;
                    break;
                }
            }

            if (!selected) // invalid selection
            {
                printf(RED "\nInvalid selection!\n" RESET);
                return Success;
            }
        }

        // CONFIRM DELETE
        char confirm;
        printf(BLUE "\nAre you sure? (y/n): " RESET);
        scanf(" %c", &confirm);

        if (confirm == 'y' || confirm == 'Y') // check confirmation
        {
            for (int j = idx; j < addressbook->contact_count - 1; j++) // shift contacts left
            {
                addressbook->contact_details[j] = addressbook->contact_details[j + 1];
            }

            addressbook->contact_count--;
            printf(GREEN "\nContact deleted successfully!\n" RESET);
        }
        else // cancellation case
        {
            printf(RED "\nDeletion cancelled\n" RESET);
        }
    }

    // DELETE BY PHONE
    else if (choice == 2)
    {
        char phone[11];
        printf("\nEnter phone number to delete: ");
        scanf("%s", phone);

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mobile_number, phone) == 0) // match phone
            {
                char confirm;
                printf(BLUE "\nAre you sure? (y/n): " RESET);
                scanf(" %c", &confirm);

                if (confirm == 'y' || confirm == 'Y') // check confirmation
                {
                    for (int j = i; j < addressbook->contact_count - 1; j++) // shift contacts
                    {
                        addressbook->contact_details[j] = addressbook->contact_details[j + 1];
                    }

                    addressbook->contact_count--;
                    printf(GREEN "\nContact deleted successfully!\n" RESET);
                }
                else // cancellation case
                {
                    printf(RED "\nDeletion cancelled\n" RESET);
                }

                return Success;
            }
        }

        printf(RED "\nContact not found!\n" RESET);
    }

    // DELETE BY EMAIL
    else if (choice == 3)
    {
        char email[35];
        printf("\nEnter email to delete: ");
        scanf("%s", email);

        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0) // match email
            {
                char confirm;
                printf(BLUE "\nAre you sure? (y/n): " RESET);
                scanf(" %c", &confirm);

                if (confirm == 'y' || confirm == 'Y') // check confirmation
                {
                    for (int j = i; j < addressbook->contact_count - 1; j++) // shift contacts
                    {
                        addressbook->contact_details[j] = addressbook->contact_details[j + 1];
                    }

                    addressbook->contact_count--;
                    printf(GREEN "\nContact deleted successfully!\n" RESET);
                }
                else // cancellation case
                {
                    printf(RED "\nDeletion cancelled\n" RESET);
                }

                return Success;
            }
        }

        printf(RED "\nContact not found!\n" RESET);
    }

    return Success;
}

// SAVE CONTACT FUNCTION
Status save_contacts(AddressBook *addressbook)
{
    FILE *fp = fopen("contacts.txt", "w"); // open file in write mode

    if (fp == NULL) // check if file opened successfully
    {
        printf(RED "\nError: Unable to open file!\n" RESET);
        return Failure;
    }

    // write total number of contacts
    fprintf(fp, "#%d\n", addressbook->contact_count);

    // loop through all contacts
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fprintf(fp, "%s, %s, %s\n",
                addressbook->contact_details[i].Name,
                addressbook->contact_details[i].Mobile_number,
                addressbook->contact_details[i].Mail_ID); // write each contact in file
    }

    fclose(fp); // close the file after writing

    printf(GREEN "\nContacts saved successfully!\n\n" RESET);
    return Success;
}

Status load_contacts(AddressBook *addressbook)
{
    FILE *fp = fopen("contacts.txt", "r"); // open file in read mode

    if (fp == NULL) // check if file exists
    {
        return Failure;
    }

    fscanf(fp, "#%d\n", &addressbook->contact_count); // read contact count (#count)

    for (int i = 0; i < addressbook->contact_count; i++) // loop through all contacts
    {
        fscanf(fp, "%[^,], %[^,], %s\n",
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID); // read name, mobile, email from file
    }

    fclose(fp); // close the file after reading

    return Success;
}