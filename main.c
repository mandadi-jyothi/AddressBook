//Documentation

/*Name                     : Mandadi Jyothi
  Student id               : 26025_146
  Batch id                 : 26025B
  Start date               : 30-11-2026
  End date                 : 15-12-2026
  
  Description              : The followings functions are implemented in the Address Book
                             project to manage contacts
  Create contact()         : ->Adds a new contact to the address book by collecting name,mobile number, and email.id
                             ->validates all inputs before storing the contact in memory.
  search contact()         : ->searches for contacts based on name,mobile number,or email ID entered by user.
                             ->Displays matching records and allows selection when multiple contacts are found.
  edit contact()           : ->Allows the user to modify existing contact details such as name,mobile number,email ID.
                             ->Ensures updated values are validated before saving the changes.
  delete contact()         : ->Removes a selected contact from the address book based on user input such as name,mobile number,Email ID.
                             ->Reorganizes remaining records to maintain proper data order.
  List contacts()          : ->Displays all saved contacts in a formatted tabular view.
                             ->Helps the user easily review stored contact information.
  SaveContactsTOfile()     : ->Writes all current data from memory into a file for permanent storage.
                             ->Ensures that contacts are preserved for future program executions.
  loadContactsfromfile()   : ->Loads previously saved contact details from the file into memory when program starts.
  
  sample input   :
  ==========================Address Book Menu:=====================
  1. Create contact
  2. Search contact
  3. Edit contact
  4. Delete contact
  5. List all contacts
  6. Exit
  
  Enter your choice : 1

  sample output: 

  Enter the name    : Mandadi Jyothi
  Enter phone number: 8247023806
  Enter email ID    : mandadijyothi18@gmail.com

  Contact Created Successfully!
  Contact Saved Successfully  */
    #include <stdio.h>
    #include "contact.h"
    #include "file.h"

    int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                saveContactsToFile(&addressBook);
                printf("Saving and Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
