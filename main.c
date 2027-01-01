/*
Project: AddressBook using C
Date:08/12/2025
Sample Input: (Name:Example User,Mobile:9876543210,Email:user@example.com)
Sample Output:Contact saved successfully
Description: 
Adressbook is program to store contact details like name,mobile number,email.
Name should be only alphabetic characters and spaces.
Mobile number should be exactly 10 digits.
Email should follow some standard format.
*/
#include <stdio.h>
#include "contact.h"
#define RESET  "\033[0m"
#define RED    "\033[31m"   
#define GREEN  "\033[32m"   
#define YELLOW "\033[33m"
#define BLUE "\033[94m"
#define CYAN "\033[96m"

int main()
{
     //Variable and structre defintion 
    AddressBook addressbook;
    loadContactsFromFile(&addressbook);
    int option;
    
    

    while (1)
    {
        printf(YELLOW "\n::: ADDRESS BOOK MENU :::\n" RESET);
        printf("\n1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n");
        printf("Enter the option : ");
        scanf("%d", &option);

        switch (option) 
        {
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
            //printf("Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\nEnter the option : "); /* Providing menu */
            search_contacts(&addressbook);
            break;
        }
        case 3:
           // printf("Edit Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); /* Providing menu */

            edit_contact(&addressbook);
            break;

        case 4:
        {
            printf("Delete Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); /* Providing menu */

            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
            printf(CYAN"Contact Lists:\n"RESET);
            list_contacts(&addressbook);
            break;
        }

        case 6:
            printf(GREEN"Saving contacts succesfully\n"RESET);
            save_contacts(&addressbook);
            break;

        case 7:
            printf(CYAN"Save and Exit...\n"RESET);
            return 0;

        default:
            printf(RED"Invalid option \n"RESET);
            break;
        }
        printf("\n");
    }
    return 0;
}
