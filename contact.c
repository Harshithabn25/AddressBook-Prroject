#include <stdio.h>
#include<string.h>
#include "contact.h"
#include<ctype.h>

#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define RESET "\033[0m"


/* Function definitions */
// void init_intitalization(AddressBook *addressbook)
// {
// }

//*--------------------NAME VALIDATION----------------*//
int valid_name(char* name)
{
    int i = 0;

    while (name[i] != '\0')
    {
        if(isalpha(name[i]) || name[i] == ' ') 
        {
            i++;
        }
        else
        {
            printf(RED"Name should contain only alphabets and spaces! Please try again.\n"RESET);
            return 0;
        }
    }
    return 1;
}


//*--------------------PHONE NUMBER VALIDATION----------------*//
int valid_number(char *mob_num,AddressBook *addressbook)
{
    int i;
    for (i = 0; mob_num[i] != '\0'; i++)
    {
        if  (!isdigit(mob_num[i])) //SHOULD CONTAIN ONLY NUMBERS
        {
            printf(RED"Mobile number must contain only digits!\n"RESET);
            return 0;
        }
    }
    if (strlen(mob_num) != 10)
    {
        printf(RED"Mobile number must be exactly 10 digits! try again.\n"RESET); //NUMBER SHOULD BE EXACTLY 10 DIGITS ONLY
        return 0;
    }
    if (mob_num[0] < '6' || mob_num[0] > '9')
    {
        printf(RED"Mobile number must start with 6, 7, 8, or 9! try again.\n"RESET); // NUMBER SHOULD START WITH 6,7,8,9
        return 0;
    }
    
     for (i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mobile_number, mob_num) == 0)
        {
            printf(RED"This mobile number already exists! Enter a unique number.\n"RESET);
            return 0;
        }
    }
    return 1;
}

//*--------------------EMAIL VALIDATION----------------*//
int valid_email(char *email,AddressBook *addressbook)
{
    int i;
    int len = strlen(email);
    int at_pos = -1;
    int dot_pos = -1;
    int at_count = 0;
    int dot_count=0;

    
   if(!islower(email[0])) //SHOULD START WITH  LOWERCASE LETTERS
    {
        printf(RED"Email must start with a lowercase alphabet!\n"RESET);
        return 0;
    }

    for (i = 0; i < len; i++)
    {
        if(isupper(email[i])) //NO UPPERCASE
        {
            printf(RED"Email must contain only lowercase letters!\n"RESET);
            return 0;
        }
    }

    for (i = 0; i < len; i++)
    {
        if (email[i] == ' ') //NO SPACES
        {
            printf(RED"Email cannot contain spaces!\n"RESET);
            return 0;
        }

        if (!(islower(email[i]) || isdigit(email[i]) ||
                email[i] == '_' || email[i] == '@' || email[i] == '.'))  //NO SPECIAL CHARACTERS
        {
            printf(RED"Email contains invalid characters!\n"RESET);
            return 0;
        }
        
        if (email[i] == '@') // COUNT '@' 
        {
            at_count++;
            at_pos = i;
        }

        if (email[i] == '.')  // COUNT '.'
        {
            dot_count++;
            dot_pos = i;
        }

        if (email[i] == '.' && i + 1 < len && email[i + 1] == '.') // NO CONSECUTIVE '.'
        {
            printf(RED"Email cannot contain consecutive dots!\n"RESET);
            return 0;
        }
        
    }

    if (at_count != 1) // SHOULD CONTAIN EXACTLY ONE '@'
    {
        printf(RED"Email must contain exactly one '@' symbol!\n"RESET);
        return 0;
    }

    if (dot_count != 1)  // SHOULD CONTAIN EXACTLY ONE '.'
    {
        printf(RED"Email must contain exactly one '.' symbol!\n"RESET);
        return 0;
    }

    if (at_pos == 0 || at_pos == len - 1) // @ NOT AT START OR END
    {
        printf(RED"Invalid position of '@'!\n"RESET);
        return 0;
    }

    if (dot_pos < at_pos) // '.' MUST BE AFTER '@'
    {
        printf(RED"Email must contain '.' after '@'!\n"RESET);
        return 0;
    }

    if (dot_pos - at_pos <= 2) // DOMAIN NAME SHOULD BE B/W '@' AND '.' MUST BE >= 2 CHARACTERS 
    {
        printf(RED"Domain name must have at least 2 characters!\n"RESET);
        return 0;
    }

    if (dot_pos == len - 1)//'.' CANNOT BE AT LAST
    {
        printf(RED"Email cannot end with '.'!\n"RESET);
        return 0;
    }

    if (len < 4 || strcmp(email + (len - 4), ".com") != 0) // MUST END WITH '.COM' 
    {
        printf(RED"Email must end with '.com' only!\n"RESET);
        return 0;
    }

     for (i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0)
        {
            printf(RED"This email ID already exists! Enter a unique email.\n"RESET);
            return 0;
        }
    }

    return 1;  
    
}

//*--------------------CREATE CONTACT----------------*//
int create_contact(AddressBook *addressbook)
{
    char name[20];
    char mob_num[20];
    char email[50];
    int choose;
    while(1)
    {
        while (1)
        {
            printf(BLUE"Enter the Name: "RESET);
            scanf(" %[^\n]", name);
            if (valid_name(name))
            {
                break;
            }
        }
            strcpy(addressbook->contact_details[addressbook->contact_count].Name, name);

        while(1)
        {
            printf(BLUE"Enter the Mobile number: "RESET);
            scanf("%s", mob_num);
            if (valid_number(mob_num,addressbook))
            {
                break;
            }
        }
            strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, mob_num);

        while(1)
        {
            printf(BLUE"Enter the Email ID: "RESET);
            scanf(" %[^\n]",email);
            if(valid_email(email,addressbook))
            {
                break;
            }
        }
            strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID,email);

        addressbook->contact_count++;
        printf(GREEN"Contact added successfully!\n"RESET);

        printf(YELLOW"Do you want to add another contact? (1 = Yes, 0 = No): "RESET);
        scanf("%d", &choose);

        if (choose == 0)
        {
            break;
        }
    }
    return 0;
}

//*--------------------LIST CONTACTS----------------*//
void list_contacts(AddressBook *addressbook)
{
    printf(BLUE"\n                       ADDRESS BOOK SYSTEM\n\n"RESET);
    printf(YELLOW"+----+----------------------+--------------+------------------------------+\n"RESET);
    printf(YELLOW"| SL | Name                 | Mobile No    | Email ID                     |\n"RESET);
    printf(YELLOW"+----+----------------------+--------------+------------------------------+\n"RESET);
    
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        printf(YELLOW"| %-2d | %-20s | %-12s | %-28s |\n"RESET,i + 1,addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
    }

    printf(YELLOW"+----+----------------------+--------------+------------------------------+\n"RESET);

}


//*--------------------SEARCH BY NAME----------------*//
int search_by_name(AddressBook *addressbook, char *name)
{
    int dup[50], k = 0;
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Name, name) == 0) 
        {
            dup[k] = i;
            k++;
        }
    }

    if (k == 0)
    {
        return -1;
    }
   
    if (k == 1)
    {
        int idx = dup[0];
        printf(BLUE"\nContact found:\n"RESET);
        printf(BLUE"Name  : %s\n" RESET, addressbook->contact_details[idx].Name );
        printf(BLUE"Phone : %s\n" RESET, addressbook->contact_details[idx].Mobile_number );
        printf(BLUE"Email : %s\n" RESET, addressbook->contact_details[idx].Mail_ID );
        return idx;
    }

    printf(YELLOW"\nMultiple contacts found with the same name:\n"RESET);
    for (int i = 0; i < k; i++)
    {
        int idx = dup[i];
        printf(BLUE" Name: %s Phone: %s  Email: %s\n" RESET,addressbook->contact_details[idx].Name,addressbook->contact_details[idx].Mobile_number,addressbook->contact_details[idx].Mail_ID );
    }

    int ch;
    char key[50];
    int final_index = -1;

    printf(YELLOW"\nHow to identify?\n1. By Phone\n2. By Email\nEnter: "RESET);
    scanf("%d", &ch);

    if (ch == 1)
    {
        printf(BLUE"Enter phone: "RESET);
        scanf("%s", key);

        for (int i = 0; i < k; i++)
        {
            int idx = dup[i];
            if (strcmp(addressbook->contact_details[idx].Mobile_number, key) == 0)
            {
                final_index = idx;
                break;
            }
        }
    }
    else if (ch == 2)
    {
        printf(BLUE"Enter email: "RESET);
        scanf("%s", key);

        for (int i = 0; i < k; i++)
        {
            int idx = dup[i];
            if (strcmp(addressbook->contact_details[idx].Mail_ID, key) == 0)
            {
                final_index = idx;
                break;
            }
        }
    }

    if (final_index != -1)
    {
        printf(BLUE"\nExact contact found:\n"RESET);
        printf(BLUE"Name  : %s\n" RESET, addressbook->contact_details[final_index].Name );
        printf(BLUE"Phone : %s\n" RESET, addressbook->contact_details[final_index].Mobile_number );
        printf(BLUE"Email : %s\n" RESET, addressbook->contact_details[final_index].Mail_ID );
    }

    return final_index;
}

//*--------------------SEARCH BY MOBILE----------------*//
int search_by_mobile(AddressBook *addressbook, char *key)
{
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mobile_number, key) == 0)
        {
            printf(BLUE"\nContact Found:\n"RESET);
            printf(BLUE"Name   : %s\n" RESET, addressbook->contact_details[i].Name );
            printf(BLUE"Mobile : %s\n" RESET, addressbook->contact_details[i].Mobile_number );
            printf(BLUE"Email  : %s\n" RESET, addressbook->contact_details[i].Mail_ID );

            return i;
        }
    }

    printf(RED "Contact not found!\n" RESET);
    return -1;
}

//*--------------------SEARCH BY EMAIL----------------*//
int search_by_email(AddressBook *addressbook, char *key)
{
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mail_ID, key) == 0)
        {
            printf(BLUE"\nContact Found:\n"RESET);
            printf(BLUE"Name   : %s\n" RESET, addressbook->contact_details[i].Name );
            printf(BLUE"Mobile : %s\n" RESET, addressbook->contact_details[i].Mobile_number);
            printf(BLUE"Email  : %s\n" RESET, addressbook->contact_details[i].Mail_ID);

            return i;
        }
    }

    printf(RED"Contact not found!\n"RESET);
    return -1;
}

//*--------------------SEARCH CONTACTS----------------*//
int search_contacts(AddressBook *addressbook)
{
    int option, index;
    char key[50];
    int choose = 1;

    while (choose)
    {
        printf(YELLOW"\nSearch Menu:\n"RESET);
        printf("1. Search by Name\n");
        printf("2. Search by Mobile\n");
        printf("3. Search by Email\n");
        printf("4. Exit Search\n");
        printf(BLUE"Enter your option: "RESET);
        scanf("%d", &option);

        if (option == 4)
            return -1;

        if (option == 1)
            printf(BLUE"Enter Name: "RESET);
        else if (option == 2)
            printf(BLUE"Enter Mobile: "RESET);
        else if (option == 3)
            printf(BLUE"Enter Email: "RESET);
        else
        {
            printf(RED"Invalid option!\n"RESET);
            continue;
        }

        scanf(" %[^\n]", key);

        switch (option)
        {
            case 1: index = search_by_name(addressbook, key); 
            break;
            case 2: index = search_by_mobile(addressbook, key); 
            break;
            case 3: index = search_by_email(addressbook, key);
             break;
            default:
                printf(RED"Invalid option!\n"RESET);
                {
                continue;
                }
        }
        if (index != -1)
        {
            return index;
        }

        printf(RED"Contact not found!\n"RESET);
        printf(YELLOW"Do you want to search again? (1 = Yes, 0 = No): "RESET);
        scanf("%d", &choose);
    }

    return -1;
        
}

             
//*--------------------EDIT CONTACT----------------*//        
int edit_contact(AddressBook *addressbook)
{
    int again = 1;

    while (again)
    {
        int index, option;

        printf(BLUE"\nSearch the contact to edit:\n"RESET);
        index = search_contacts(addressbook);

        if (index == -1)
        {
            printf(RED"Contact not found!\n"RESET);
            return 0;
        }

        printf(YELLOW"\nWhat do you want to edit?\n"RESET);
        printf("1. Name\n");
        printf("2. Mobile\n");
        printf("3. Email\n");
        printf("4. Edit All (Name, Mobile, Email)\n");
        printf("Enter option: ");
        scanf("%d", &option);

        // ---- EDIT NAME ----
        if (option == 1 || option == 4)
        {
            char new_name[50];
            while (1)
            {
                printf("Enter new Name: ");
                scanf(" %[^\n]", new_name);

                if (valid_name(new_name))
                    break;
            }
            strcpy(addressbook->contact_details[index].Name, new_name);
            printf(GREEN"Name updated!\n"RESET);

            if (option != 4) goto END; // If editing only name, stop here
        }

        // ---- EDIT MOBILE ----
        if (option == 2 || option == 4)
        {
            char new_mobile[20];
            while (1)
            {
                printf("Enter new Mobile: ");
                scanf("%s", new_mobile);

                if (valid_number(new_mobile, addressbook))
                    break;
            }
            strcpy(addressbook->contact_details[index].Mobile_number, new_mobile);
            printf(GREEN"Mobile updated!\n"RESET);

            if (option != 4) goto END; // If editing only mobile, stop here
        }

        // ---- EDIT EMAIL ----
        if (option == 3 || option == 4)
        {
            char new_email[50];
            while (1)
            {
                printf("Enter new Email: ");
                scanf(" %[^\n]", new_email);

                if (valid_email(new_email, addressbook))
                    break;
            }
            strcpy(addressbook->contact_details[index].Mail_ID, new_email);
            printf(GREEN"Email updated!\n"RESET);
        }

END:
        printf(YELLOW"Do you want to continue editing? (1 = Yes, 0 = No): "RESET);
        scanf("%d", &again);
    }

    return 1;
}

//*--------------------DELETE CONTACT----------------*//
int delete_contact(AddressBook *addressbook)
{
    int again = 1;

    while (again)
    {
        int index;

        printf(BLUE"\nSearch the contact to delete:\n"RESET);
        index = search_contacts(addressbook);

        if (index == -1)
        {
            printf(RED"Contact not found!\n"RESET);
            return 0;
        }

        for (int i = index; i < addressbook->contact_count - 1; i++)// Shift contacts left
        {
            addressbook->contact_details[i] = addressbook->contact_details[i + 1];
        }

        addressbook->contact_count--;

        printf(GREEN"Contact deleted successfully!\n"RESET);

        printf(YELLOW"Do you want to delete another contact? (1 = Yes, 0 = No): "RESET);
        scanf("%d", &again);
    }

    return 1;
}

//*--------------------SAVE CONTACT----------------*//
int save_contacts(AddressBook *addressbook)
{
    FILE* fptr = fopen("data.txt","w");
    if(fptr == NULL)
    {
        printf(RED"File not found\n"RESET);
        return 0;
    }
    else
    {
        fprintf(fptr,"#%d\n",addressbook->contact_count);
    }
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
        
    }
    fclose(fptr);
    return 1;
}

//*--------------------LOAD CONTACT----------------*//
int load_contacts(AddressBook *addressbook)
{
    FILE* fptr = fopen("data.txt","r");
    if(fptr == NULL)
    {
        printf(RED"File not found\n"RESET);
        return 0;
    }
    else
    {
        fscanf(fptr,"#%d\n",&addressbook->contact_count);
    }
    for(int i=0;i<addressbook->contact_count;i++)
    {
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
        
    }
    fclose(fptr);
    return 1;
}