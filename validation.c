#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>
#include "contact.h"
#define RESET  "\033[0m"
#define RED    "\033[31m"   
#define GREEN  "\033[32m"   
#define YELLOW "\033[33m"
#define BLUE "\033[94m"
#define CYAN "\033[36m"
//name validation
int name_validation(char *name)
{
    while (1)
    {
        int valid = 1;

        // Check if name starts with space
        if (name[0] == ' ')
        {
            printf(RED"Name should not start with a space.\n"RESET);
            valid = 0;
        }

        // Check all characters
        for (int i = 0; name[i] != '\0'; i++)
        {
            if (!((name[i] >= 'a' && name[i] <= 'z') ||
                  (name[i] >= 'A' && name[i] <= 'Z') ||
                  name[i] == ' '))
            {
                printf(RED"Invalid name! Name should contain only alphabets and spaces.\n"RESET);
                valid = 0;
                break;
            }
        }

        if (valid==1)
            return 1; // Valid name

        printf("Enter the Name again: ");
        getchar();
        scanf("%[^\n]", name);
    }
}
int number_validation(char *number)
{
    while (1)
    {
        int valid = 1;
        // Check if the number is 10 digits long and contains only digits

        // number Cannot start with space
        if (number[0] == ' ')
        {
            printf(RED"Number should not start with a space!\n"RESET);
            valid = 0;
        }

        // Number should contain only digits
        for (int i = 0; valid && number[i] != '\0'; i++)
        {
            if (!(isdigit(number[i])))
            {
                printf(RED"Number should contain only digits!\n"RESET);
                valid = 0;
            }
        }

        // Check length is exactly 10 digits
        if (valid && strlen(number) != 10)
        {
            printf(RED"Number must be exactly 10 digits!\n"RESET);
            valid = 0;
        }

        //  First digitin the number must be 6/7/8/9
        if (valid && !(number[0] == '6' || number[0] == '7' ||
                       number[0] == '8' || number[0] == '9'))
        {
            printf(RED"Number must start with 6,7,8 or 9!\n"RESET);
            valid = 0;
        }

        // VALID
        if (valid)
            return 1;

        // ASK AGAIN to re-enter the number
        printf("Enter the number again: ");
        scanf(" %[^\n]", number);
    }
}
int email_validation(char *mail)
{
    while (1)
    {
        int valid = 1;

        // empty
        if (mail[0] == '\0' || mail[0] == ' ')
        {
            printf(RED"Mail ID cannot be empty! Try again.\n"RESET);
            valid = 0;
        }
        // cannot start with @ or .
        else if (mail[0] == '@' || mail[0] == '.')
        {
            printf(RED"Mail ID cannot start with '@' or '.'! Try again.\n"RESET);
            valid = 0;
        }

        // check @
        char *at = strchr(mail, '@');
        if (valid && !at)
        {
            printf(RED"Mail ID must contain '@'! Try again.\n"RESET);
            valid = 0;
        }

        // check .com
        char *dotcom = strstr(mail, ".com");
        if (valid && !dotcom)
        {
            printf(RED"Mail ID must contain '.com'! Try again.\n"RESET);
            valid = 0;
        }

        // order check
        if (valid && at > dotcom)
        {
            printf(RED"'.com' must come after '@'! Try again.\n"RESET);
            valid = 0;
        }
        int at_count = 0;
        for(int i = 0; mail[i] != '\0'; i++)
        {
            if(mail[i] == '@')
            {
                at_count++;
            }
        }
        if(at_count > 1)
        {
            printf(RED"Multiple '@' symbols are present!!! Use only one '@'\n"RESET);
            valid = 0;
        }

        int dot_count = 0;
        for(int i = 0; mail[i] != '\0'; i++)
        {
            if(mail[i] == '.')
            {
                dot_count++;
            }
        }
        if(dot_count > 1)
        {
            printf(RED"Multiple '.' are present!!! Use only one '.'\n"RESET);
            valid = 0;
        }

        // domain validation
        if (valid && at < dotcom)
        {
            char domain[30];
            int idx = 0;

            for (char *p = at + 1; p < dotcom; p++)
                domain[idx++] = *p;

            domain[idx] = '\0';

            // empty domain
            if (idx == 0)
            {
                printf(RED"Domain name cannot be empty! Try again.\n"RESET);
                valid = 0;
            }

            // domain characters
            for (int i = 0; valid && i < idx; i++)
            {
                if (!islower(domain[i]))
                {
                    printf(RED"Domain must contain lowercase letters only! Try again.\n" RESET);
                    valid = 0;
                }
            }
        }
        // Username before @ must not be only digits 
        int at_pos = 0;
       while (mail[at_pos] != '@' && mail[at_pos] != '\0')
       at_pos++;

       int only_digits = 1;
       for (int i = 0; i < at_pos; i++)
       {
         if (mail[i] < '0' || mail[i] > '9')
         only_digits = 0;
       }

       if (only_digits == 1)
       {
         printf(RED"Email username must not be only numbers it should contain alphabet also!\n"RESET);
         printf("Re-enter Email: ");
         scanf(" %39s", mail);
         continue;
       }

        // uppercase check
        if (valid)
        {
            for (int i = 0; mail[i] != '\0'; i++)
            {
                if (isupper(mail[i]))
                {
                    printf( RED"Mail ID must not contain uppercase letters! Try again.\n" RESET);
                    valid = 0;
                    break;
                }
            }
        }

        if (valid)
            return 1;

        printf("Enter Mail ID again: ");
        //getchar();
        scanf(" %[^\n]", mail);
    }
}
