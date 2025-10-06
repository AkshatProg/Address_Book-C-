#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h> // for sleep() on Linux/Unix. For Windows use <windows.h>

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

// Core functionalities
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void saveContacts(AddressBook *addressBook);
void LoadContacts(AddressBook *addressBook);

// Validation
int validate_name(AddressBook *addressBook, char str[]);
int validate_phone(AddressBook *addressBook, char ph[], int x);
int validate_email(AddressBook *addressBook, char mail[], int x);

// Helpers
void editContactDetails(AddressBook *addressBook, int x);
void deleteContactDetails(AddressBook *addressBook, int x);

// Styling helpers
void printLoading(const char *msg);
void printSuccess(const char *msg);
void printError(const char *msg);
void printInfo(const char *msg);

#endif
