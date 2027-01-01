#include <stdio.h>
#include <string.h>
#include "contact.h"
#define RESET  "\033[0m"
#define RED    "\033[31m"   
#define GREEN  "\033[32m"   
#define YELLOW "\033[33m"
#define BLUE "\033[94m"
#define CYAN "\033[96m"
int create_contact(AddressBook *addressbook)
{
    char name[20];
    char mob[11];
    char mail[30];

    while (1)  // infinite loop until user gives 0 as input
    {
        // Name input 
        while (1) {
            printf("Enter the Name: ");
            scanf(" %[^\n]", name);
            if (name_validation(name)) {
                strcpy(addressbook->contact_details[addressbook->contact_count].Name, name);
                break; // valid name entered
            }
        }

        //  Mobile Input 
        while (1) {
            printf("Enter the Mobile Number: ");
            scanf(" %[^\n]", mob);
            if (!number_validation(mob))
                continue; // if invalid format, ask again the user

            if (is_duplicate_mobile(addressbook, mob)) {
                printf(RED"Same Mobile Number already exists! Please Enter a new number.\n"RESET);
                continue; // duplicate found, ask again the user
            }

            strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, mob);
            break; //if valid and unique number entered
        }

        // Email Input 
        while (1) {
            printf("Enter the Mail ID: ");
            scanf(" %[^\n]", mail);
            if (!email_validation(mail))
                continue; // invalid format, ask again the user

            if (is_duplicate_email(addressbook, mail)) {
                printf(RED"Email already exists! Enter a new Email.\n"RESET);
                continue; // duplicate, ask again the user
            }

            strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID, mail);
            break; // valid and unique email entered
        }

        addressbook->contact_count++; // incrementing contact count

        // Ask user to continue or not
        int cont;
        printf(BLUE"Do you want to add any other contacts? YES-1 / NO-0: "RESET);
        scanf("%d", &cont);
        getchar(); 

        if (cont == 0)
            break; // stop adding contacts
    }

    return 0;
}
// Function to list all contacts in the address book
// Sorts contacts alphabetically by name before printing
void list_contacts(AddressBook *addressBook) 
{
    if (addressBook->contact_count == 0) {
        printf(RED"\nNo contacts to display.\n"RESET);
        return;
    }

    // Sort contacts alphabetically
    for (int i = 0; i < addressBook->contact_count - 1; i++) {
        for (int j = i + 1; j < addressBook->contact_count; j++) {
            if (strcasecmp(addressBook->contact_details[i].Name,
                           addressBook->contact_details[j].Name) > 0) 
            {
                Contacts temp = addressBook->contact_details[i];
                addressBook->contact_details[i] = addressBook->contact_details[j];
                addressBook->contact_details[j] = temp;
            }
        }
    }
    printf("---------------------------------------------------------------------------\n");
    printf("Sl No   %-15s %-18s %-25s\n", "Name", "Mobile Number", "Email");
    printf("---------------------------------------------------------------------------\n");

    // Print contacts list
    for (int i = 0; i < addressBook->contact_count; i++) {
        printf("%-7d %-15s %-18s %-25s\n",
               i + 1,
               addressBook->contact_details[i].Name,
               addressBook->contact_details[i].Mobile_number,
               addressBook->contact_details[i].Mail_ID);
    }
    printf("---------------------------------------------------------------------------\n");
}


int search_contacts(AddressBook *addressbook)
{
    while (1)
    {
        printf(CYAN"\n------ SEARCH MENU ------\n"RESET);
        printf("1. Search by Name\n");
        printf("2. Search by Mobile\n");
        printf("3. Search by Mail\n");
        printf("4. Exit search menu\n");
        printf("Enter your option: ");

        int option;
        scanf("%d", &option);
        getchar();

        if (option == 4)
            return 0;

        char input[40];
        int matches[50];
        int count = 0;

        if (option == 1)
        {
            printf("Enter Name to search: ");
            scanf("%[^\n]", input);
            getchar();

            if (!name_validation(input))
                continue;
        }
        else if (option == 2)
        {
            printf("Enter Mobile to search: ");
            scanf("%[^\n]", input);
            getchar();

            if (!number_validation(input))
                continue;
        }
        else if (option == 3)
        {
            printf("Enter Email to search: ");
            scanf("%[^\n]", input);
            getchar();

            if (!email_validation(input))
                continue;
        }
        else
        {
            printf(RED"Invalid option!\n"RESET);
            continue;
        }

        // SEARCH MATCHES
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if ((option == 1 && strncasecmp(input, addressbook->contact_details[i].Name, strlen(input)) == 0) ||
                (option == 2 && strncasecmp(input, addressbook->contact_details[i].Mobile_number, strlen(input)) == 0) ||
                (option == 3 && strncasecmp(input, addressbook->contact_details[i].Mail_ID, strlen(input)) == 0))
            {
                matches[count++] = i;
            }
        }

        if (count == 0)
        {
            printf(RED"No matching contacts found.\n"RESET);
            continue;
        }

        // DISPLAY MATCHES
        printf(BLUE"\nMatching Contacts:\n"RESET);
        for (int i = 0; i < count; i++)
        {
            int idx = matches[i];
            printf("%d) %s | %s | %s\n",
                   i + 1,
                   addressbook->contact_details[idx].Name,
                   addressbook->contact_details[idx].Mobile_number,
                   addressbook->contact_details[idx].Mail_ID);
        }

        // Ask user which one to view
        int choice;
        printf("\nSelect a contact to view details: ");
        scanf("%d", &choice);
        getchar();

        if (choice < 1 || choice > count)
        {
            printf(RED"Invalid selection!\n"RESET);
            continue;
        }

        int index = matches[choice - 1];

        // Display full details
        printf(GREEN"\nContact Details:\n"RESET);
        printf("Name   : %s\n", addressbook->contact_details[index].Name);
        printf("Mobile : %s\n", addressbook->contact_details[index].Mobile_number);
        printf("Email  : %s\n", addressbook->contact_details[index].Mail_ID);

        int more;
        printf(BLUE"\nDo you want to search again? (1 = Yes / 0 = No): "RESET);
        scanf("%d", &more);
        getchar();

        if (more == 0)
            break;
    }

    return 0;
}

int edit_contact(AddressBook *addressbook)
{
    while (1)
    {
        printf(CYAN"\n-----Edit Contact Menu------\n"RESET);
        printf("1. Edit by Name\n");
        printf("2. Edit by Mobile Number\n");
        printf("3. Edit by Mail ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 4)
        {
            printf("Exiting edit menu...\n");
            return 0;
        }

        char input[40];
        int matches[50];
        int count = 0;

        // Take input based on choice given by the user
        if (choice == 1)
        {
            printf("Enter the Name to search: ");
            scanf("%[^\n]", input);
            getchar();

            if (!name_validation(input))
                continue;
        }
        else if (choice == 2)
        {
            printf("Enter the Mobile Number to search: ");
            scanf("%[^\n]", input);
            getchar();

            if (!number_validation(input))
                continue;
        }
        else if (choice == 3)
        {
            printf("Enter the Mail ID to search: ");
            scanf("%[^\n]", input);
            getchar();

            if (!email_validation(input))
                continue;
        }
        else
        {
            printf(RED"Invalid choice!\n"RESET);
            continue;
        }

        // SEARCH the contacts
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if ((choice == 1 && strncasecmp(input, addressbook->contact_details[i].Name, strlen(input)) == 0) ||
                (choice == 2 && strncasecmp(input, addressbook->contact_details[i].Mobile_number, strlen(input)) == 0) ||
                (choice == 3 && strncasecmp(input, addressbook->contact_details[i].Mail_ID, strlen(input)) == 0))
            {
                matches[count++] = i;
            }
        }

        if (count == 0)
        {
            printf(RED"No matching contacts found.\n"RESET);
            continue;
        }

        // Print matches contacts
        printf(BLUE"\nMatching Contacts:\n"RESET);
        for (int i = 0; i < count; i++)
        {
            int idx = matches[i];
            printf("%d) %s | %s | %s\n",
                   i + 1,
                   addressbook->contact_details[idx].Name,
                   addressbook->contact_details[idx].Mobile_number,
                   addressbook->contact_details[idx].Mail_ID);
        }

        // Select matches contacts
        int select;
        printf("\nSelect which contact to edit: ");
        scanf("%d", &select);
        getchar();

        if (select < 1 || select > count)
        {
            printf(RED"Invalid selection!\n"RESET);
            continue;
        }

        int editIndex = matches[select - 1];

        // Ask the user what to edit
        printf("\nWhat do you want to edit?\n");
        printf("1. Name\n");
        printf("2. Mobile Number\n");
        printf("3. Mail ID\n");
        printf("4. Edit ALL (Name, Mobile, Mail)\n"); 
        printf("Enter your choice: ");

        int editChoice;
        scanf("%d", &editChoice);
        getchar();

        char newVal[40];

        // Perform editt
        switch (editChoice)
        {
        case 1:
            while (1)
            {
                printf("Enter new Name: ");
                scanf("%[^\n]", newVal);
                getchar();

                if (!name_validation(newVal))
                    continue;

                strcpy(addressbook->contact_details[editIndex].Name, newVal);
                break;
            }
            break;

        case 2:
            while (1)
            {
                printf("Enter new Mobile Number: ");
                scanf("%[^\n]", newVal);
                getchar();

                if (!number_validation(newVal))
                    continue;

                int duplicate = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (i != editIndex &&
                        strcmp(newVal, addressbook->contact_details[i].Mobile_number) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate)
                {
                    printf(RED"Mobile number already exists!\n"RESET);
                    continue;
                }

                strcpy(addressbook->contact_details[editIndex].Mobile_number, newVal);
                break;
            }
            break;

        case 3:
            while (1)
            {
                printf("Enter new Mail ID: ");
                scanf("%[^\n]", newVal);
                getchar();

                if (!email_validation(newVal))
                    continue;

                int duplicate = 0;
                for (int i = 0; i < addressbook->contact_count; i++)
                {
                    if (i != editIndex &&
                        strcmp(newVal, addressbook->contact_details[i].Mail_ID) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate)
                {
                    printf(RED"Mail ID already exists!\n"RESET);
                    continue;
                }

                strcpy(addressbook->contact_details[editIndex].Mail_ID, newVal);
                break;
            }
            break;
            case 4:
{
    // Edit Name 
    while (1)
    {
        printf("Enter new Name: ");
        scanf("%[^\n]", newVal);
        getchar();

        if (!name_validation(newVal))
            continue;

        strcpy(addressbook->contact_details[editIndex].Name, newVal);
        break;
    }

    // Edit Mobile 
    while (1)
    {
        printf("Enter new Mobile Number: ");
        scanf("%[^\n]", newVal);
        getchar();

        if (!number_validation(newVal))
            continue;

        int duplicate = 0;
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (i != editIndex &&
                strcmp(newVal, addressbook->contact_details[i].Mobile_number) == 0)
            {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
        {
            printf(RED"Mobile number already exists!\n"RESET);
            continue;
        }

        strcpy(addressbook->contact_details[editIndex].Mobile_number, newVal);
        break;
    }

    // Edit Email 
    while (1)
    {
        printf("Enter new Mail ID: ");
        scanf("%[^\n]", newVal);
        getchar();

        if (!email_validation(newVal))
            continue;

        int duplicate = 0;
        for (int i = 0; i < addressbook->contact_count; i++)
        {
            if (i != editIndex &&
                strcmp(newVal, addressbook->contact_details[i].Mail_ID) == 0)
            {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
        {
            printf(RED"Mail ID already exists!\n"RESET);
            continue;
        }

        strcpy(addressbook->contact_details[editIndex].Mail_ID, newVal);
        break;
    }

    break;
}


        default:
            printf(RED"Invalid option!\n"RESET);
            continue;
        }

        printf(GREEN"\nContact updated successfully!\n"RESET);

        int more;
        printf(BLUE"\nDo you want to edit another contact? (1 = Yes / 0 = No): "RESET);
        scanf("%d", &more);
        getchar();

        if (more == 0)
            break;
    }

    return 0;
}

int delete_contact(AddressBook *addressbook)
{
    while (1)
    {
        if (addressbook->contact_count == 0)
        {
            printf(RED"No contacts to delete.\n"RESET);
            return 0;
        }

        printf(CYAN"\n------ DELETE MENU ------\n"RESET);
        printf("1. Delete by Name\n");
        printf("2. Delete by Mobile Number\n");
        printf("3. Delete by Mail ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 4)
        {
            printf(RED"Exiting delete menu...\n"RESET);
            return 0;
        }

        char input[40];
        int matches[50];   // Store indexes of matched contacts
        int count = 0;

        // TAKE INPUT BASED ON USER CHOICE
        if (choice == 1)
        {
            printf("Enter Name to delete: ");
            scanf("%[^\n]", input);
            getchar();

            if (!name_validation(input))
                continue;
        }
        else if (choice == 2)
        {
            printf("Enter Mobile Number to delete: ");
            scanf("%[^\n]", input);
            getchar();

            if (!number_validation(input))
                continue;
        }
        else if (choice == 3)
        {
            printf("Enter Mail ID to delete: ");
            scanf("%[^\n]", input);
            getchar();

            if (!email_validation(input))
                continue;
        }
        else
        {
            printf(RED"Invalid choice!\n"RESET);
            continue;
        }

        // Search for matching contacts
        for (int i = 0; i < addressbook->contact_count; i++)
        {
           if ((choice == 1 && strncasecmp(input, addressbook->contact_details[i].Name, strlen(input)) == 0) ||
                (choice == 2 && strncasecmp(input, addressbook->contact_details[i].Mobile_number, strlen(input)) == 0) ||
                (choice == 3 && strncasecmp(input, addressbook->contact_details[i].Mail_ID, strlen(input)) == 0))
            {
                matches[count++] = i;
            }
        }

        if (count == 0)
        {
            printf(RED"No matching contacts found.\n"RESET);
            continue;
        }

        // Print matching contacts
        printf(BLUE"\nMatching Contacts:\n"RESET);
        for (int i = 0; i < count; i++)
        {
            int idx = matches[i];
            printf("%d) %s | %s | %s\n",
                   i + 1,
                   addressbook->contact_details[idx].Name,
                   addressbook->contact_details[idx].Mobile_number,
                   addressbook->contact_details[idx].Mail_ID);
        }

        // SELECT WHICH ONE TO DELETE
        int sel;
        printf("\nSelect the contact to delete: ");
        scanf("%d", &sel);
        getchar();

        if (sel < 1 || sel > count)
        {
            printf(RED"Invalid selection!\n"RESET);
            continue;
        }

        int deleteIndex = matches[sel - 1];

        // DELETE
        for (int i = deleteIndex; i < addressbook->contact_count - 1; i++)
        {
            addressbook->contact_details[i] = addressbook->contact_details[i + 1];
        }

        addressbook->contact_count--;

        printf(GREEN"\nContact deleted successfully!\n"RESET);

        int more;
        printf(BLUE"\nDo you want to delete another contact? (1 = Yes / 0 = No): "RESET);
        scanf("%d", &more);
        getchar();

        if (more == 0)
            break;
    }

    return 0;
}
// Function to save contacts to a file
// This function writes the contacts from the address book to a txt file
void save_contacts(AddressBook *addressbook)
{
    // Open the file in write mode 
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    // Write the total number of contacts at the top of the file
    fprintf(file, "#%d\n", addressbook->contact_count);

    for (int i = 0; i < addressbook->contact_count; i++) {
        fprintf(file, "%s,%s,%s\n",
                addressbook->contact_details[i].Name,
                addressbook->contact_details[i].Mobile_number,
                addressbook->contact_details[i].Mail_ID);
    }

    fclose(file);
}
void loadContactsFromFile(AddressBook *addressBook)
{
    // Open the contacts file in read mode
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    // Read number of contacts stored in the file
    fscanf(file, "#%d\n", &addressBook->contact_count);

    for (int i = 0; i < addressBook->contact_count; i++) {
        fscanf(file, "%[^,],%[^,],%[^\n]\n",
            addressBook->contact_details[i].Name,
            addressBook->contact_details[i].Mobile_number,
            addressBook->contact_details[i].Mail_ID);
    }

    fclose(file);
}
