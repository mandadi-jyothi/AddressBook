#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n");
        return;
    }

    printf("\n");

    printf("%-10s %-15s %-15s %-15s\n", "S.NO", "NAME", "PHONE NO", "EMAIL ID");


    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-10d %-15s %-15s %-15s", i+1,addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        printf("\n");
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook);

    if(addressBook->contactCount == 0)
    {
        populateAddressBook(addressBook);
    }
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    int valid;
    int success;

    // NAME VALIDATION 
    success = 0;

    for(int attempt = 0; attempt < 3; attempt++)
    {
        valid = 1;

        printf("\n");
        printf("Enter the name: ");
        scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);

        if(strlen(addressBook->contacts[addressBook->contactCount].name) < 4)
        {
            printf("Name must contain at least 4 characters.\n");
            valid = 0;
        }

        for(int i = 0;
            addressBook->contacts[addressBook->contactCount].name[i] != '\0';
            i++)
        {
            if(!((addressBook->contacts[addressBook->contactCount].name[i] >= 'A' &&
                  addressBook->contacts[addressBook->contactCount].name[i] <= 'Z') ||
                 (addressBook->contacts[addressBook->contactCount].name[i] >= 'a' &&
                  addressBook->contacts[addressBook->contactCount].name[i] <= 'z' ||
                  addressBook->contacts[addressBook->contactCount].name[i] <= ' ')))
            {
                printf("Name should contain only alphabets and spaces.\n");
                valid = 0;
                break;
            }
        }

        if(valid)
        {
            success = 1;
            break;
        }
    }

    if(!success)
    {
        printf("Failed to create contact.\n");
        return;
    }


    // PHONE VALIDATION
    success = 0;

    for(int attempt = 0; attempt < 3; attempt++)
    {
        valid = 1;

        printf("Enter the phone number: ");
        scanf("%s", addressBook->contacts[addressBook->contactCount].phone);

        if(strlen(addressBook->contacts[addressBook->contactCount].phone) != 10)
        {
            printf("Phone number must contain exactly 10 digits.\n");
            valid = 0;
        }

        if(addressBook->contacts[addressBook->contactCount].phone[0] < '6' ||
           addressBook->contacts[addressBook->contactCount].phone[0] > '9')
        {
            printf("Phone number must start with 6, 7, 8, or 9.\n");
            valid = 0;
        }

        for(int i = 0;
            addressBook->contacts[addressBook->contactCount].phone[i] != '\0';
            i++)
        {
            if(addressBook->contacts[addressBook->contactCount].phone[i] < '0' ||
               addressBook->contacts[addressBook->contactCount].phone[i] > '9')
            {
                printf("Phone number should contain only digits.\n");
                valid = 0;
                break;
            }
        }

        // Check duplicate phone number
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone,
                      addressBook->contacts[addressBook->contactCount].phone) == 0)
            {
                printf("Phone number already exists.\n");
                valid = 0;
                break;
            }
        }

        if(valid)
        {
            success = 1;
            break;
        }
    }

    if(!success)
    {
        printf("Failed to create contact.\n");
        return;
    }


    // EMAIL VALIDATION
    success = 0;

    for(int attempt = 0; attempt < 3; attempt++)
    {
        valid = 1;

        printf("Enter the email: ");
        scanf("%s", addressBook->contacts[addressBook->contactCount].email);

        int at_count = 0;
        int at_position = -1;
        int dot_position = -1;

        for(int i = 0;
            addressBook->contacts[addressBook->contactCount].email[i] != '\0';
            i++)
        {
            if(addressBook->contacts[addressBook->contactCount].email[i] == '@')
            {
                at_count++;
                at_position = i;
            }
        }

        if(at_count != 1)
        {
            printf("Email must contain exactly one @ symbol.\n");
            valid = 0;
        }

        for(int i = at_position + 1;
            addressBook->contacts[addressBook->contactCount].email[i] != '\0';
            i++)
        {
            if(addressBook->contacts[addressBook->contactCount].email[i] == '.')
            {
                dot_position = i;
                break;
            }
        }

        if(dot_position == -1)
        {
            printf("Email must contain a dot after @.\n");
            valid = 0;
        }

        if(dot_position == at_position + 1)
        {
            printf("There must be at least one character between @ and dot.\n");
            valid = 0;
        }

        if(at_position <= 0)
        {
            printf("Email must contain characters before @.\n");
            valid = 0;
        }

        for(int i = 0;
            addressBook->contacts[addressBook->contactCount].email[i] != '\0';
            i++)
        {
            char ch = addressBook->contacts[addressBook->contactCount].email[i];

            if(!((ch >= 'a' && ch <= 'z') ||
                 (ch >= 'A' && ch <= 'Z') ||
                 (ch >= '0' && ch <= '9') ||
                 ch == '@' || ch == '.'))
            {
                printf("Email contains invalid characters.\n");
                valid = 0;
                break;
            }
        }

        // Check duplicate email
        for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].email,
                      addressBook->contacts[addressBook->contactCount].email) == 0)
            {
                printf("Email already exists.\n");
                valid = 0;
                break;
            }
        }

        if(valid)
        {
            success = 1;
            break;
        }
    }

    if(!success)
    {
        printf("Failed to create contact.\n");
        return;
    }


    // CONTACT CREATED
    addressBook->contactCount++;

    printf("Contact created successfully.\n");
    printf("Contact Saved Successfully.\n");

}

void searchContact(AddressBook *addressBook)
{
    int choice;

    while(1)
    {
        printf("\n1. Search by Name\n");
        printf("2. Search by Phone\n");
        printf("3. Search by Email\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if(choice == 4)
        {
            return;
        }

        switch(choice)
        {
            case 1:
            {
                char name[50];
                int found = 0;

                printf("Enter the name: ");
                scanf(" %[^\n]", name);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].name, name) == 0)
                    {
                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            case 2:
            {
                char phone[20];
                int found = 0;

                printf("Enter the phone number: ");
                scanf("%s", phone);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            case 3:
            {
                char email[50];
                int found = 0;

                printf("Enter the email: ");
                scanf("%s", email);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            default:
                printf("Invalid choice.\n");
        }
    }
}

void editContact(AddressBook *addressBook)
{
    int choice;

    while(1)
    {
        printf("\n1. Edit by Name\n");
        printf("2. Edit by Phone\n");
        printf("3. Edit by Email\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if(choice == 4)
        {
            return;
        }

        switch(choice)
        {
            case 1:
            {
                char name[50];
                int found = 0;

                printf("Enter the name to search: ");
                scanf(" %[^\n]", name);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].name, name) == 0)
                    {
                        printf("Contact found.\n");

                        printf("Enter new name: ");
                        scanf(" %[^\n]", addressBook->contacts[i].name);

                        printf("Enter new phone: ");
                        scanf("%s", addressBook->contacts[i].phone);

                        printf("Enter new email: ");
                        scanf("%s", addressBook->contacts[i].email);

                        printf("Contact updated successfully.\n");

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            case 2:
            {
                char phone[20];
                int found = 0;

                printf("Enter the phone number to search: ");
                scanf("%s", phone);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        printf("Contact found.\n");

                        printf("Enter new name: ");
                        scanf(" %[^\n]", addressBook->contacts[i].name);

                        printf("Enter new phone: ");
                        scanf("%s", addressBook->contacts[i].phone);

                        printf("Enter new email: ");
                        scanf("%s", addressBook->contacts[i].email);

                        printf("Contact updated successfully.\n");

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            case 3:
            {
                char email[50];
                int found = 0;

                printf("Enter the email to search: ");
                scanf("%s", email);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        printf("Contact found.\n");

                        printf("Enter new name: ");
                        scanf(" %[^\n]", addressBook->contacts[i].name);

                        printf("Enter new phone: ");
                        scanf("%s", addressBook->contacts[i].phone);

                        printf("Enter new email: ");
                        scanf("%s", addressBook->contacts[i].email);

                        printf("Contact updated successfully.\n");

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            default:
                printf("Invalid choice.\n");
        }
    }

} 

void deleteContact(AddressBook *addressBook)
{
    int choice;

    while(1)
    {
        printf("\n1. Delete by Name\n");
        printf("2. Delete by Phone\n");
        printf("3. Delete by Email\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if(choice == 4)
        {
            return;
        }

        switch(choice)
        {
            case 1:
            {
                char name[50];
                int found = 0;

                printf("Enter the name to delete: ");
                scanf(" %[^\n]", name);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].name, name) == 0)
                    {
                        char confirm;

                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        printf("Do you want to delete this contact? (y/n): ");
                        scanf(" %c", &confirm);

                        if(confirm == 'y' || confirm == 'Y')
                        {
                            for(int j = i; j < addressBook->contactCount - 1; j++)
                            {
                                addressBook->contacts[j] =
                                    addressBook->contacts[j + 1];
                            }

                            addressBook->contactCount--;

                            printf("Contact deleted successfully.\n");
                        }

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            case 2:
            {
                char phone[20];
                int found = 0;

                printf("Enter the phone number to delete: ");
                scanf("%s", phone);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        char confirm;

                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        printf("Do you want to delete this contact? (y/n): ");
                        scanf(" %c", &confirm);

                        if(confirm == 'y' || confirm == 'Y')
                        {
                            for(int j = i; j < addressBook->contactCount - 1; j++)
                            {
                                addressBook->contacts[j] =
                                    addressBook->contacts[j + 1];
                            }

                            addressBook->contactCount--;

                            printf("Contact deleted successfully.\n");
                        }

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            case 3:
            {
                char email[50];
                int found = 0;

                printf("Enter the email to delete: ");
                scanf("%s", email);

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        char confirm;

                        printf("Name  : %s\n", addressBook->contacts[i].name);
                        printf("Phone : %s\n", addressBook->contacts[i].phone);
                        printf("Email : %s\n", addressBook->contacts[i].email);

                        printf("Do you want to delete this contact? (y/n): ");
                        scanf(" %c", &confirm);

                        if(confirm == 'y' || confirm == 'Y')
                        {
                            for(int j = i; j < addressBook->contactCount - 1; j++)
                            {
                                addressBook->contacts[j] =
                                    addressBook->contacts[j + 1];
                            }

                            addressBook->contactCount--;

                            printf("Contact deleted successfully.\n");
                        }

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                {
                    printf("Contact not found.\n");
                }

                break;
            }

            default:
                printf("Invalid choice.\n");
        }
    }
}