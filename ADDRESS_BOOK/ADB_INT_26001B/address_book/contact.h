#ifndef CONTACT_H
#define CONTACT_H

#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define BLUE  "\033[1;34m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

// Structures for the Fields
typedef struct Contact_data
{
    char Name[32];
    char Mobile_number[11];
    char Mail_ID[35];

} Contacts;

// Structures for the Contact deatils
typedef struct AddressBook_Data
{
    // Array of structures for the Fields sturucture
    Contacts contact_details[100];
    // To keep the track no of contact count
    int contact_count;
} AddressBook;

typedef enum Status_info
{
    Failure,
    Success,
} Status;

/* Function declarations */

Status create_contact(AddressBook *);
void list_contacts(AddressBook *);
Status search_contacts(AddressBook *);
Status edit_contact(AddressBook *);
Status delete_contact(AddressBook *);
Status save_contacts(AddressBook *);
Status load_contacts(AddressBook *);

Status validate_name(char *, AddressBook *);
Status validate_mobile(char *, AddressBook *);
Status validate_email(char *, AddressBook *);

#endif
// CONTACT_H
// CONTACT_H