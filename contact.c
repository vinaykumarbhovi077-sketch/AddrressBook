#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// ANSI color codes for colored terminal output
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define CYAN    "\033[1;36m"

// Displays all contacts in the address book as a fixed-width table (the sortCriteria value is not used).
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    if (addressBook->contactCount == 0) {
        printf(YELLOW "No contacts to display.\n" RESET);
        return;
    }

    // Every column has a fixed width so all rows line up; longer text is cut to fit
    printf("\n" CYAN "+-----+------------------------+------------+--------------------------------+" RESET "\n");
    printf(CYAN "|" BOLD " No. " RESET CYAN "|" BOLD "          Name          " RESET CYAN "|" BOLD "   Phone    " RESET CYAN "|" BOLD "             Email              " RESET CYAN "|" RESET "\n");
    printf(CYAN "+-----+------------------------+------------+--------------------------------+" RESET "\n");

    for (int i = 0; i < addressBook->contactCount; i++) {
        printf(CYAN "|" RESET " %3d " CYAN "|" RESET " %-22.22s " CYAN "|" RESET " %-10.10s " CYAN "|" RESET " %-30.30s " CYAN "|" RESET "\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf(CYAN "+-----+------------------------+------------+--------------------------------+" RESET "\n");
    printf(BOLD "Total contacts: %d\n" RESET, addressBook->contactCount);
}

// Resets the address book, loads any saved contacts, and only adds the dummy contacts if none were loaded.
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);

    // Only add the dummy contacts if there's nothing saved yet
    if (addressBook->contactCount == 0) {
        populateAddressBook(addressBook);
    }
}

// Saves all contacts to file and exits the program.
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// Creates a new contact's name, phone and email (each with up to 3 validation attempts) and adds it.
void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf(YELLOW "Address book is full. Cannot add more contacts.\n" RESET);
        return;
    }

    char name[50];
    char phone[20];
    char email[50];
    int attempts;
    int valid;
    int len;
    //---------------------------------Name Validation---------------------------------



    // ---- Name: at least 3 characters, letters and spaces only, no double spaces ----
    attempts = 0;
    valid = 0;
    while (attempts < 3 && !valid) {
        printf(CYAN "Enter the name: " RESET);
        if (scanf(" %49[^\n]", name) != 1) {
            printf(RED "\nNo more input available. Exiting.\n" RESET);
            exit(EXIT_SUCCESS);
        }

        valid = 1;
        len = strlen(name);
    // Check if the name has at least 3 characters
        if (len < 3) {
            printf(RED "Error Message: Name must contain at least 3 characters\n" RESET);
            valid = 0;
        }
    // Check if the name contains only letters and spaces
        if (valid) {
            for (int i = 0; i < len; i++) {
                char c = name[i];
                if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
                    printf(RED "Error Message: Name should contain only alphabets\n" RESET);
                    valid = 0;
                    break;
                }
            }
        }
    // Check if the name contains double spaces
        if (valid) {
            for (int i = 0; i < len - 1; i++) {
                if (name[i] == ' ' && name[i + 1] == ' ') {
                    printf(RED "Error Message: Name should not contain double spaces\n" RESET);
                    valid = 0;
                    break;
                }
            }
        }
    
        if (!valid) {
            attempts++;
        }
    }
    if (!valid) {
        printf(RED "Maximum attempts reached for name. Contact not added.\n" RESET);
        return;
    }
    //---------------------------------Phone Validation---------------------------------



    // ---- Phone: exactly 10 digits, first digit 6-9, digits only, unique ----
    attempts = 0;
    valid = 0;
    while (attempts < 3 && !valid) {
        printf(CYAN "Enter the phone number: " RESET);
        if (scanf(" %19[^\n]", phone) != 1) {
            printf(RED "\nNo more input available. Exiting.\n" RESET);
            exit(EXIT_SUCCESS);
        }

        valid = 1;
        len = strlen(phone);
    // Check if the phone number contains only digits
        for (int i = 0; i < len; i++) {
            if (phone[i] < '0' || phone[i] > '9') {
                printf(RED "Error Message: Other than Digits any other Character not allowed in phone number\n" RESET);
                valid = 0;
                break;
            }
        }
        // Check if the phone number has exactly 10 digits

        if (valid && len != 10) {
            printf(RED "Error Message: Phone number must contain exactly 10 digits\n" RESET);
            valid = 0;
        }
    // Check if the first digit is between 6 and 9
        if (valid && (phone[0] < '6' || phone[0] > '9')) {
            printf(RED "Error Message: First digit must be between 6 and 9\n" RESET);
            valid = 0;
        }
    // Check if the phone number is unique in the address book
        if (valid) {
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0) {
                    printf(RED "Error Message: This phone number already exists in contacts\n" RESET);
                    valid = 0;
                    break;
                }
            }
        }

        if (!valid) {
            attempts++;
        }
    }
    // If the phone number is invalid after 3 attempts, exit the function
    if (!valid) {
        printf(RED "Maximum attempts reached for phone number. Contact not added.\n" RESET);
        return;
    }
//---------------------------------Email Validation---------------------------------



    // ---- Email: lowercase+digits only, exactly one @, exactly one ., dot after
    //      @, at least one char between @ and ., ends exactly with .com, unique ----
    attempts = 0;
    valid = 0;
    while (attempts < 3 && !valid) {
        printf(CYAN "Enter the email: " RESET);
        if (scanf(" %49[^\n]", email) != 1) {
            printf(RED "\nNo more input available. Exiting.\n" RESET);
            exit(EXIT_SUCCESS);
        }

        valid = 1;
        len = strlen(email);
        int atCount = 0, dotCount = 0;
        int atPos = -1, dotPos = -1;
    // Check for valid characters and count @ and . occurrences
        for (int i = 0; i < len; i++) {
            char c = email[i];
            if (c == '@') {
                atCount++;
                atPos = i;
            } else if (c == '.') {
                dotCount++;
                dotPos = i;
            } else if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
                printf(RED "Error Message: Invalid symbol (only lowercase letters and digits are allowed)\n" RESET);
                valid = 0;
                break;
            }
        }
    // Validate the email structure based on the specified rules
        if (valid && atCount == 0) {
            printf(RED "Error Message: Missing @\n" RESET);
            valid = 0;
        }
        if (valid && atCount > 1) {
            printf(RED "Error Message: Multiple @ symbols are not allowed\n" RESET);
            valid = 0;
        }
        if (valid && dotCount != 1) {
            printf(RED "Error Message: Email must contain exactly one . (dot)\n" RESET);
            valid = 0;
        }
        if (valid && dotPos < atPos) {
            printf(RED "Error Message: The . (dot) must appear after the @ symbol\n" RESET);
            valid = 0;
        }
        if (valid && (dotPos - atPos <= 1)) {
            printf(RED "Error Message: There must be at least one character between @ and .\n" RESET);
            valid = 0;
        }
        if (valid && strcmp(email + dotPos + 1, "com") != 0) {
            printf(RED "Error Message: Extra characters after the domain\n" RESET);
            valid = 0;
        }
       //checking for unique email id
        if (valid) {
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, email) == 0) {
                    printf(RED "Error Message: This email already exists in contacts\n" RESET);
                    valid = 0;
                    break;
                }
            }
        }

        if (!valid) {
            attempts++;
        }
    }
    if (!valid) {
        printf(RED "Maximum attempts reached for email. Contact not added.\n" RESET);
        return;
    }
 // Add the new contact to the address book   

    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, email);
    addressBook->contactCount++;

    printf(GREEN "Contact added successfully!\n" RESET);
}

// Searches by name; if several contacts share that name, asks for phone or email to pick the right one.
void searchContact(AddressBook *addressBook) 
{
    char name[50];
    int matches[MAX_CONTACTS];
    int matchCount = 0;
// Search for contacts matching the given name
    printf(CYAN "Enter the name to search: " RESET);
    if (scanf(" %49[^\n]", name) != 1) {
        printf(RED "\nNo more input available. Exiting.\n" RESET);
        exit(EXIT_SUCCESS);
    }
// Find all contacts with the given name
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, name) == 0) {
            matches[matchCount++] = i;
        }
    }
// Handle cases based on the number of matches found
    if (matchCount == 0) {
        printf(YELLOW "No contact found with that name.\n" RESET);
        return;
    }

    int index = matches[0];

    // Duplicate names: ask for phone number or email to find the right contact
    if (matchCount > 1) {
        int choice;
        char input[50];
        int found = 0;

        printf(BOLD CYAN "\nMultiple contacts found with that name.\n" RESET);
        printf("Search further by:\n");
        printf(YELLOW "1." RESET " Phone\n");
        printf(YELLOW "2." RESET " Email\n");
        printf(YELLOW "3." RESET " Exit\n");
        printf(CYAN "Enter your choice: " RESET);
        if (scanf("%d", &choice) != 1) {
            printf(RED "\nNo more input available. Exiting.\n" RESET);
            exit(EXIT_SUCCESS);
        }
    // Search for the contact based on the user's choice
        switch (choice) {
            case 1:
                printf(CYAN "Enter the phone number: " RESET);
                if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
                for (int i = 0; i < matchCount; i++) {
                    if (strcmp(addressBook->contacts[matches[i]].phone, input) == 0) {
                        index = matches[i];
                        found = 1;
                        break;
                    }
                }
                break;
            case 2:
                printf(CYAN "Enter the email: " RESET);
                if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
                for (int i = 0; i < matchCount; i++) {
                    if (strcmp(addressBook->contacts[matches[i]].email, input) == 0) {
                        index = matches[i];
                        found = 1;
                        break;
                    }
                }
                break;
            case 3:
                return;
            default:
                printf(RED "Error Message: Invalid choice\n" RESET);
                return;
        }

        if (!found) {
            printf(YELLOW "No contact found with that name and phone number/email.\n" RESET);
            return;
        }
    }
    // Display the found contact's details

    printf(BOLD CYAN "\nContact found:\n" RESET);
    printf(BOLD "Name:" RESET " %s\n", addressBook->contacts[index].name);
    printf(BOLD "Phone:" RESET " %s\n", addressBook->contacts[index].phone);
    printf(BOLD "Email:" RESET " %s\n", addressBook->contacts[index].email);
}


// Lets the user find a contact by name, phone, or email (or exit), then repeatedly edit
// name/phone/email fields (re-validated with the same rules as createContact) until they exit.
void editContact(AddressBook *addressBook)
{
    int choice;
    printf(BOLD CYAN "\nFind the contact to edit by:\n" RESET);
    printf(YELLOW "1." RESET " Name\n");
    printf(YELLOW "2." RESET " Phone\n");
    printf(YELLOW "3." RESET " Email\n");
    printf(YELLOW "4." RESET " Exit\n");
    printf(CYAN "Enter your choice: " RESET);
    if (scanf("%d", &choice) != 1) {
        printf(RED "\nNo more input available. Exiting.\n" RESET);
        exit(EXIT_SUCCESS);
    }

    char input[50];
    int matches[MAX_CONTACTS];
    int matchCount = 0;
// Search for the contact based on the user's choice
    switch (choice) {
        case 1:
            printf(CYAN "Enter the name: " RESET);
            if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].name, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 2:
            printf(CYAN "Enter the phone number: " RESET);
            if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 3:
            printf(CYAN "Enter the email: " RESET);
            if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 4:
            return;
        default:
            printf(RED "Error Message: Invalid choice\n" RESET);
            return;
    }

    if (matchCount == 0) {
        printf(YELLOW "No contact found matching that search.\n" RESET);
        return;
    }

    int index = matches[0];

// If multiple contacts match, ask the user to select one by number
    if (matchCount > 1) {
        printf(BOLD CYAN "\nMultiple contacts found:\n" RESET);
        for (int i = 0; i < matchCount; i++) {
            printf("%d. Name: %s, Phone: %s, Email: %s\n", i + 1,
                   addressBook->contacts[matches[i]].name,
                   addressBook->contacts[matches[i]].phone,
                   addressBook->contacts[matches[i]].email);
        }

        int pick;
        printf(CYAN "Select the record number to edit: " RESET);
        if (scanf("%d", &pick) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }

        if (pick < 1 || pick > matchCount) {
            printf(RED "Error Message: Invalid selection\n" RESET);
            return;
        }
        index = matches[pick - 1];
    }

    printf(BOLD CYAN "\nCurrent contact details:\n" RESET);
    printf(BOLD "Name:" RESET " %s\n", addressBook->contacts[index].name);
    printf(BOLD "Phone:" RESET " %s\n", addressBook->contacts[index].phone);
    printf(BOLD "Email:" RESET " %s\n", addressBook->contacts[index].email);

    int done = 0;
    while (!done) {
        int field;
        printf(BOLD CYAN "\nWhat would you like to edit?\n" RESET);
        printf(YELLOW "1." RESET " Name\n");
        printf(YELLOW "2." RESET " Phone\n");
        printf(YELLOW "3." RESET " Email\n");
        printf(YELLOW "4." RESET " Exit\n");
        printf(CYAN "Enter your choice: " RESET);
        if (scanf("%d", &field) != 1) {
            printf(RED "\nNo more input available. Exiting.\n" RESET);
            exit(EXIT_SUCCESS);
        }

        int attempts;
        int valid;
        int len;

        switch (field) {
            case 1: {
                char newName[50];
                attempts = 0;
                valid = 0;
                while (attempts < 3 && !valid) {
                    printf(CYAN "Enter the new name: " RESET);
                    if (scanf(" %49[^\n]", newName) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }

                    valid = 1;
                    len = strlen(newName);

                    if (len < 3) {
                        printf(RED "Error Message: Name must contain at least 3 characters\n" RESET);
                        valid = 0;
                    }
                    if (valid) {
                        for (int i = 0; i < len; i++) {
                            char c = newName[i];
                            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
                                printf(RED "Error Message: Name should contain only alphabets\n" RESET);
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (valid) {
                        for (int i = 0; i < len - 1; i++) {
                            if (newName[i] == ' ' && newName[i + 1] == ' ') {
                                printf(RED "Error Message: Name should not contain double spaces\n" RESET);
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (!valid) {
                        attempts++;
                    }
                }
                if (!valid) {
                    printf(RED "Maximum attempts reached. Name not changed.\n" RESET);
                    break;
                }
                strcpy(addressBook->contacts[index].name, newName);
                printf(GREEN "Name updated successfully!\n" RESET);
                break;
            }
            case 2: {
                char newPhone[20];
                attempts = 0;
                valid = 0;
                while (attempts < 3 && !valid) {
                    printf(CYAN "Enter the new phone number: " RESET);
                    if (scanf(" %19[^\n]", newPhone) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }

                    valid = 1;
                    len = strlen(newPhone);

                    for (int i = 0; i < len; i++) {
                        if (newPhone[i] < '0' || newPhone[i] > '9') {
                            printf(RED "Error Message: Other than Digits any other Character not allowed in phone number\n" RESET);
                            valid = 0;
                            break;
                        }
                    }
                    if (valid && len != 10) {
                        printf(RED "Error Message: Phone number must contain exactly 10 digits\n" RESET);
                        valid = 0;
                    }
                    if (valid && (newPhone[0] < '6' || newPhone[0] > '9')) {
                        printf(RED "Error Message: First digit must be between 6 and 9\n" RESET);
                        valid = 0;
                    }
                    if (valid) {
                        for (int i = 0; i < addressBook->contactCount; i++) {
                            if (i != index && strcmp(addressBook->contacts[i].phone, newPhone) == 0) {
                                printf(RED "Error Message: This phone number already exists in contacts\n" RESET);
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (!valid) {
                        attempts++;
                    }
                }
                if (!valid) {
                    printf(RED "Maximum attempts reached. Phone number not changed.\n" RESET);
                    break;
                }
                strcpy(addressBook->contacts[index].phone, newPhone);
                printf(GREEN "Phone number updated successfully!\n" RESET);
                break;
            }
            case 3: {
                char newEmail[50];
                attempts = 0;
                valid = 0;
                while (attempts < 3 && !valid) {
                    printf(CYAN "Enter the new email: " RESET);
                    if (scanf(" %49[^\n]", newEmail) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }

                    valid = 1;
                    len = strlen(newEmail);
                    int atCount = 0, dotCount = 0;
                    int atPos = -1, dotPos = -1;

                    for (int i = 0; i < len; i++) {
                        char c = newEmail[i];
                        if (c == '@') {
                            atCount++;
                            atPos = i;
                        } else if (c == '.') {
                            dotCount++;
                            dotPos = i;
                        } else if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
                            printf(RED "Error Message: Invalid symbol (only lowercase letters and digits are allowed)\n" RESET);
                            valid = 0;
                            break;
                        }
                    }

                    if (valid && atCount == 0) {
                        printf(RED "Error Message: Missing @\n" RESET);
                        valid = 0;
                    }
                    if (valid && atCount > 1) {
                        printf(RED "Error Message: Multiple @ symbols are not allowed\n" RESET);
                        valid = 0;
                    }
                    if (valid && dotCount != 1) {
                        printf(RED "Error Message: Email must contain exactly one . (dot)\n" RESET);
                        valid = 0;
                    }
                    if (valid && dotPos < atPos) {
                        printf(RED "Error Message: The . (dot) must appear after the @ symbol\n" RESET);
                        valid = 0;
                    }
                    if (valid && (dotPos - atPos <= 1)) {
                        printf(RED "Error Message: There must be at least one character between @ and .\n" RESET);
                        valid = 0;
                    }
                    if (valid && strcmp(newEmail + dotPos + 1, "com") != 0) {
                        printf(RED "Error Message: Extra characters after the domain\n" RESET);
                        valid = 0;
                    }
                    if (valid) {
                        for (int i = 0; i < addressBook->contactCount; i++) {
                            if (i != index && strcmp(addressBook->contacts[i].email, newEmail) == 0) {
                                printf(RED "Error Message: This email already exists in contacts\n" RESET);
                                valid = 0;
                                break;
                            }
                        }
                    }
                    if (!valid) {
                        attempts++;
                    }
                }
                if (!valid) {
                    printf(RED "Maximum attempts reached. Email not changed.\n" RESET);
                    break;
                }
                strcpy(addressBook->contacts[index].email, newEmail);
                printf(GREEN "Email updated successfully!\n" RESET);
                break;
            }
            case 4:
                done = 1;
                break;
            default:
                printf(RED "Error Message: Invalid choice\n" RESET);
                break;
        }
    }
}

// Let the user find a contact by name, phone, or email (or exit), confirms with them, then deletes it.
void deleteContact(AddressBook *addressBook)
{
    int choice;
    printf(BOLD CYAN "\nFind the contact to delete by:\n" RESET);
    printf(YELLOW "1." RESET " Name\n");
    printf(YELLOW "2." RESET " Phone\n");
    printf(YELLOW "3." RESET " Email\n");
    printf(YELLOW "4." RESET " Exit\n");
    printf(CYAN "Enter your choice: " RESET);
    if (scanf("%d", &choice) != 1) {
        printf(RED "\nNo more input available. Exiting.\n" RESET);
        exit(EXIT_SUCCESS);
    }

    char input[50];
    int matches[MAX_CONTACTS];
    int matchCount = 0;

    switch (choice) {
        case 1:
            printf(CYAN "Enter the name: " RESET);
            if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].name, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 2:
            printf(CYAN "Enter the phone number: " RESET);
            if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].phone, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 3:
            printf(CYAN "Enter the email: " RESET);
            if (scanf(" %49[^\n]", input) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }
            for (int i = 0; i < addressBook->contactCount; i++) {
                if (strcmp(addressBook->contacts[i].email, input) == 0) {
                    matches[matchCount++] = i;
                }
            }
            break;
        case 4:
            return;
        default:
            printf(RED "Error Message: Invalid choice\n" RESET);
            return;
    }
    // Handle cases based on the number of matches found
    if (matchCount == 0) {
        printf(YELLOW "No contact found matching that search.\n" RESET);
        return;
    }

    int index = matches[0];
    // If multiple contacts match, ask the user to select one by number
    if (matchCount > 1) {
        printf(BOLD CYAN "\nMultiple contacts found with that name:\n" RESET);
        for (int i = 0; i < matchCount; i++) {
            printf("%d. Name: %s, Phone: %s, Email: %s\n", i + 1,
                   addressBook->contacts[matches[i]].name,
                   addressBook->contacts[matches[i]].phone,
                   addressBook->contacts[matches[i]].email);
        }
    // Prompt the user to select which contact to delete
        int pick;
        printf(CYAN "Select the record number to delete: " RESET);
        if (scanf("%d", &pick) != 1) { printf(RED "\nNo more input available. Exiting.\n" RESET); exit(EXIT_SUCCESS); }

        if (pick < 1 || pick > matchCount) {
            printf(RED "Error Message: Invalid selection\n" RESET);
            return;
        }
        index = matches[pick - 1];
    }
    // Confirm deletion with the user

    printf(BOLD CYAN "\nYou are about to delete this contact:\n" RESET);
    printf(BOLD "Name:" RESET " %s\n", addressBook->contacts[index].name);
    printf(BOLD "Phone:" RESET " %s\n", addressBook->contacts[index].phone);
    printf(BOLD "Email:" RESET " %s\n", addressBook->contacts[index].email);

    char confirm;
    printf(YELLOW "Are you sure you want to delete this contact? (y/n): " RESET);
    if (scanf(" %c", &confirm) != 1) {
        printf(RED "\nNo more input available. Exiting.\n" RESET);
        exit(EXIT_SUCCESS);
    }
// If the user does not confirm, cancel the deletion
    if (confirm != 'y' && confirm != 'Y') {
        printf(YELLOW "Deletion cancelled.\n" RESET);
        return;
    }
// Shift all contacts after the deleted one to fill the gap and decrease the contact count
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;

    printf(GREEN "Contact deleted successfully!\n" RESET);
}
