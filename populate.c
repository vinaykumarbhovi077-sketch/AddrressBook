#include "contact.h"
// Dummy contact data
static Contact dummyContacts[] = {
    {"Aarav Sharma", "9876543210", "aarav@gmail.com"},
    {"Priya Patel", "8765432109", "priya@gmail.com"},
    {"Rohan Gupta", "7654321098", "rohan@yahoo.com"},
    {"Ananya Reddy", "9123456780", "ananya@gmail.com"},
    {"Vikram Singh", "8899776655", "vikram@outlook.com"},
    {"Kavya Nair", "9988776655", "kavya@gmail.com"},
    {"Arjun Mehta", "7012345678", "arjun@yahoo.com"},
    {"Sneha Iyer", "6300123456", "sneha@gmail.com"},
    {"Rahul Verma", "9345678901", "rahul@outlook.com"},
    {"Divya Krishnan", "8123409876", "divya@gmail.com"}
};

// Copies the built-in dummy contacts into the address book (up to MAX_CONTACTS).
void populateAddressBook(AddressBook* addressBook)
{
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);
    for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i) {
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i];
    }
}
