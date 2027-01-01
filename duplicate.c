#include <string.h>
#include "contact.h"
int is_duplicate_mobile(AddressBook *addressbook, char *mobile)
{
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mobile_number, mobile) == 0)
        {
            return 1;   // duplicate found it returns 1
        }
    }
    return 0;   // returns 0 for no duplicate
}
int is_duplicate_email(AddressBook *addressbook, char *email)
{
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mail_ID, email) == 0)
        {
            return 1;   // duplicate found it returns 1
        }
    }
    return 0;         // returns 0 for no duplicate
}
