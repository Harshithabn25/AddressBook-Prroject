/* NAME OF THE PROJECT: ADDRESSBOOK SYSTEM
 DONE BY: HARSHITHA BN
THIS IS A ADDRESSBOOK PROJECT IN THIS WE HAVE USED  MAIN 7 FUNCTIONS. 
/* ===================== FUNCTION DESCRIPTIONS =====================

   valid_name()  
   → Checks if the entered name contains only alphabets and spaces.  
   → Returns 1 if valid, otherwise prints error and returns 0.

   valid_number()  
   → Validates mobile number: only digits, starts with 6–9, length 10, unique.  
   → Returns 1 if valid, else prints error and returns 0.

   valid_email()  
   → Validates email format: lowercase, no spaces, exactly one '@' and '.', ends with ".com", unique.  
   → Returns 1 if valid, else prints detailed error.

   create_contact()  
   → Takes name, mobile, and email from user, validates them, and stores the new contact.  
   → Allows adding multiple contacts.

   list_contacts()  
   → Displays all contacts in a formatted yellow table with SL No, Name, Mobile, and Email.  
   → Enhances UI with styled borders and header.

   search_by_name()  
   → Searches all contacts for a matching name.  
   → Handles duplicates by asking user to identify using phone or email.

   search_by_mobile()  
   → Finds a contact whose mobile number matches exactly.  
   → Returns its index or -1 if not found.

   search_by_email()  
   → Searches for a contact using exact email match.  
   → Returns index of found contact, otherwise prints an error.

   search_contacts()  
   → Menu-driven search (name/mobile/email) that repeats until user exits.  
   → Returns the found contact’s index or -1.

   edit_contact()  
   → Allows editing a selected contact’s name, mobile, or email after searching.  
   → Continues editing until user chooses to stop.

   delete_contact()  
   → Searches and deletes a contact by shifting remaining contacts left.  
   → Allows multiple deletions based on user’s choice.

   save_contacts()  
   → Saves all contact details to 'data.txt' in comma-separated format.  
   → Returns 1 on success, or 0 if file cannot be opened.

   load_contacts()  
   → Loads all contacts from 'data.txt' when the program starts.  
   → Returns 1 on success, or 0 if the file is not found.

=================================================================== */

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

    // init_intitalization(&addressbook);

    while (1)
    {
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n");
        printf("Enter the option : ");
        scanf("%d", &option);

        switch (option) /* Based on choosed option */
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
            //printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\n"); /* Providing menu */
            search_contacts(&addressbook);
            break;
        }
        case 3:
           // printf("Edit Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n"); /* Providing menu */
            edit_contact(&addressbook);
            break;

        case 4:
        {
            //printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\n "); /* Providing menu */
            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
            printf("----List Contacts----\n");
            list_contacts(&addressbook);
            break;
        }

        case 6:
            printf("Saving contacts\n");
            save_contacts(&addressbook);
            break;

        case 7:
            printf("INFO : Save and Exit...\n");
            save_contacts(&addressbook);

            return 0;
        }
    }
    return 0;
}
