/*
 * NAME : KRISHNA REDDY NANDITHA
 * START DATE : 28-11-2026
 * END DATE : 03-12-2026
 * PROJECT NAME : ADDRESS BOOK MANAGEMENT SYSTEM
 * DESCRIPTION :  Developed a menu-driven Address Book application to add, search, edit, delete, and display contact details. Implemented file                   handling and string operations to store and manage contact information efficiently.
 */
#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    addressBook.contactCount= 0;
    load_contacts_from_file(&addressBook);
    do {
        printf("\n======Address Book Menu======\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save the contacts\n");
	printf("7.Exit\n");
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
		save_contacts_to_file(&addressBook);
		printf("Contacts saved to file.\n");
		break;
	    case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}
