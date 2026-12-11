/*Name         :  Vinay kumar
  Batch ID     :  26018F_378
  Project name :  AddressBOOK
  Description  :  A simple address book application
                  This is a menu-driven Address Book in C that lets user to create, search, edit, delete and list contacts, each with a name, phone number and email.
                  Every input is validated with clear error messages, and phone numbers and emails must be unique, with 3 attempts per field.
                  Contacts are saved to a file and loaded again on startup, and the output uses colours and an aligned table. */





#include <stdio.h>
#include <stdlib.h>
#include "contact.h"

// ANSI color codes for colored terminal output
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define CYAN    "\033[1;36m"

// Entry point: initializes the address book and drives the main menu loop until the user exits.
int main() {
    system(""); // Turns on colors in the Windows terminal (does nothing harmful elsewhere)

    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    int choice;
    do {
        printf("\n" CYAN "==============================" RESET "\n");
        printf(BOLD CYAN "        ADDRESS BOOK MENU" RESET "\n");
        printf(CYAN "==============================" RESET "\n");
        printf(YELLOW "1." RESET " Create contact\n");
        printf(YELLOW "2." RESET " Search contact\n");
        printf(YELLOW "3." RESET " Edit contact\n");
        printf(YELLOW "4." RESET " Delete contact\n");
        printf(YELLOW "5." RESET " List all contacts\n");
        printf(YELLOW "6." RESET " Exit\n");
        printf(CYAN "==============================" RESET "\n");
        printf(CYAN "Enter your choice: " RESET);
        if (scanf("%d", &choice) != 1) {
            printf(RED "\nNo more input available. Exiting.\n" RESET);
            return 0;
        }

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
                listContacts(&addressBook, 0);
                break;
            case 6:
                printf(GREEN "Saving and Exiting...\n" RESET);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf(RED "Invalid choice. Please try again.\n" RESET);
        }
    } while (choice != 6);

    return 0;
}
