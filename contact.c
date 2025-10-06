#include "contact.h"

// Global temp vars
char str[50], ph[20], mail[50];

// ===================== Styling Helpers =====================
void printLoading(const char *msg)
{
    printf("\n⏳ %s", msg);
    for (int i = 0; i < 3; i++)
    {
        fflush(stdout);
        usleep(300000); // 0.3 sec
        printf(".");
    }
    printf("\n");
}

void printSuccess(const char *msg)
{
    printf("\n✅ %s\n", msg);
}

void printError(const char *msg)
{
    printf("\n❌ %s\n", msg);
}

void printInfo(const char *msg)
{
    printf("\nℹ️  %s\n", msg);
}

// ===================== List Contacts =====================
void listContacts(AddressBook *addressBook)
{
    printInfo("📋 Contacts List");
    printf("Total Contacts: %d\n", addressBook->contactCount);
    if (addressBook->contactCount == 0)
    {
        printInfo("No contacts present.\n");
        return;
    }
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d) 🧑 Name: %s\n   📞 Phone: %s\n   ✉️  Email: %s\n",
               i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        printf("--------------------------------------------------\n");
    }
}

// ===================== Create Contact =====================
void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printError("Address book is full!");
        return;
    }

    printInfo("Enter Person Details");
    while (1)
    {
        printf("🧑 Name: ");
        scanf(" %[^\n]", str);
        if (validate_name(addressBook, str))
            break;
    }

    while (1)
    {
        printf("📞 Phone: ");
        scanf(" %[^\n]", ph);
        if (validate_phone(addressBook, ph, -1))
            break;
    }

    while (1)
    {
        printf("✉️  Email: ");
        scanf(" %[^\n]", mail);
        if (validate_email(addressBook, mail, -1))
            break;
    }

    strcpy(addressBook->contacts[addressBook->contactCount].name, str);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, ph);
    strcpy(addressBook->contacts[addressBook->contactCount].email, mail);
    addressBook->contactCount++;

    printSuccess("Contact created successfully!");
    saveContacts(addressBook);
}

// ===================== Search Contact =====================
void searchContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printInfo("No contacts to search.");
        return;
    }

    int opt;
    printInfo("Search Options");
    printf("1️⃣ Name\n2️⃣ Phone\n3️⃣ Email\nSelect: ");
    scanf("%d", &opt);

    int found = 0;
    switch (opt)
    {
    case 1:
    {
        printf("🧑 Enter Name: ");
        scanf(" %[^\n]", str);
        int matches[100], match_count = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
            if (strcmp(addressBook->contacts[i].name, str) == 0)
                matches[match_count++] = i;

        if (match_count == 0)
            printError("User not found.");
        else
        {
            printf("\nFound %d contact(s) with name '%s':\n", match_count, str);
            for (int i = 0; i < match_count; i++)
            {
                int x = matches[i];
                printf("%d) 🧑 %s | 📞 %s | ✉️ %s\n", i + 1, addressBook->contacts[x].name, addressBook->contacts[x].phone, addressBook->contacts[x].email);
            }
        }
    }
    break;

    case 2:
    {
        printf("📞 Enter Phone: ");
        scanf(" %[^\n]", ph);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, ph) == 0)
            {
                printf("Found: 🧑 %s | 📞 %s | ✉️ %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                found = 1;
                break;
            }
        }
        if (!found)
            printError("User not found.");
    }
    break;

    case 3:
    {
        printf("✉️  Enter Email: ");
        scanf(" %[^\n]", mail);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, mail) == 0)
            {
                printf("Found: 🧑 %s | 📞 %s | ✉️ %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                found = 1;
                break;
            }
        }
        if (!found)
            printError("User not found.");
    }
    break;

    default:
        printError("Invalid option.");
    }
}

// ===================== Edit Contact =====================
void editContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printInfo("No contacts to edit.");
        return;
    }

    int opt;
    printInfo("Edit Options");
    printf("1️⃣ Name\n2️⃣ Phone\n3️⃣ Email\nSelect: ");
    scanf("%d", &opt);

    int found = 0, x = -1;

    switch (opt)
    {
    case 1:
    {
        printf("🧑 Enter Name: ");
        scanf(" %[^\n]", str);
        int matches[100], match_count = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
            if (strcmp(addressBook->contacts[i].name, str) == 0)
                matches[match_count++] = i;

        if (match_count == 0)
            printError("User not found.");
        else if (match_count == 1)
        {
            x = matches[0];
            editContactDetails(addressBook, x);
            saveContacts(addressBook);
        }
        else
        {
            printf("Multiple contacts found:\n");
            for (int i = 0; i < match_count; i++)
            {
                int idx = matches[i];
                printf("%d) 🧑 %s | 📞 %s | ✉️ %s\n", i + 1, addressBook->contacts[idx].name, addressBook->contacts[idx].phone, addressBook->contacts[idx].email);
            }
            int choice;
            do
            {
                printf("Select contact to edit: ");
                scanf("%d", &choice);
            } while (choice < 1 || choice > match_count);
            x = matches[choice - 1];
            editContactDetails(addressBook, x);
            saveContacts(addressBook);
        }
    }
    break;

    case 2:
    {
        printf("📞 Enter Phone: ");
        scanf(" %[^\n]", ph);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, ph) == 0)
            {
                x = i;
                found = 1;
                break;
            }
        }
        if (found)
        {
            editContactDetails(addressBook, x);
            saveContacts(addressBook);
        }
        else
            printError("User not found.");
    }
    break;

    case 3:
    {
        printf("✉️  Enter Email: ");
        scanf(" %[^\n]", mail);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, mail) == 0)
            {
                x = i;
                found = 1;
                break;
            }
        }
        if (found)
        {
            editContactDetails(addressBook, x);
            saveContacts(addressBook);
        }
        else
            printError("User not found.");
    }
    break;

    default:
        printError("Invalid option.");
    }
}

// ===================== Delete Contact =====================
void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount == 0)
    {
        printInfo("No contacts to delete.");
        return;
    }

    int opt, x = -1;
    printInfo("Delete Options");
    printf("1️⃣ Name\n2️⃣ Phone\n3️⃣ Email\nSelect: ");
    scanf("%d", &opt);

    int found = 0;

    switch (opt)
    {
    case 1:
    {
        printf("🧑 Enter Name: ");
        scanf(" %[^\n]", str);
        int matches[100], match_count = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
            if (strcmp(addressBook->contacts[i].name, str) == 0)
                matches[match_count++] = i;

        if (match_count == 0)
            printError("User not found.");
        else if (match_count == 1)
        {
            deleteContactDetails(addressBook, matches[0]);
            saveContacts(addressBook);
        }
        else
        {
            printf("Multiple contacts found:\n");
            for (int i = 0; i < match_count; i++)
            {
                int idx = matches[i];
                printf("%d) 🧑 %s | 📞 %s | ✉️ %s\n", i + 1, addressBook->contacts[idx].name, addressBook->contacts[idx].phone, addressBook->contacts[idx].email);
            }
            int choice;
            do
            {
                printf("Select contact to delete: ");
                scanf("%d", &choice);
            } while (choice < 1 || choice > match_count);
            deleteContactDetails(addressBook, matches[choice - 1]);
            saveContacts(addressBook);
        }
    }
    break;

    case 2:
    {
        printf("📞 Enter Phone: ");
        scanf(" %[^\n]", ph);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, ph) == 0)
            {
                x = i;
                found = 1;
                break;
            }
        }
        if (found)
        {
            deleteContactDetails(addressBook, x);
            saveContacts(addressBook);
        }
        else
            printError("User not found.");
    }
    break;

    case 3:
    {
        printf("✉️  Enter Email: ");
        scanf(" %[^\n]", mail);
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, mail) == 0)
            {
                x = i;
                found = 1;
                break;
            }
        }
        if (found)
        {
            deleteContactDetails(addressBook, x);
            saveContacts(addressBook);
        }
        else
            printError("User not found.");
    }
    break;

    default:
        printError("Invalid option.");
    }
}

// ===================== Edit/Delete Helpers =====================
void editContactDetails(AddressBook *addressBook, int x)
{
    int edit;
    char new_name[50], new_ph[20], new_email[50];

    printf("\n🖊️ Editing %s's details\n", addressBook->contacts[x].name);
    printf("1️⃣ Name 2️⃣ Phone 3️⃣ Email : ");
    scanf("%d", &edit);

    switch (edit)
    {
    case 1:
        while (1)
        {
            printf("🧑 New Name: ");
            scanf(" %[^\n]", new_name);
            if (validate_name(addressBook, new_name))
                break;
        }
        strcpy(addressBook->contacts[x].name, new_name);
        printSuccess("Name updated!");
        break;
    case 2:
        while (1)
        {
            printf("📞 New Phone: ");
            scanf(" %[^\n]", new_ph);
            if (validate_phone(addressBook, new_ph, x))
                break;
        }
        strcpy(addressBook->contacts[x].phone, new_ph);
        printSuccess("Phone updated!");
        break;
    case 3:
        while (1)
        {
            printf("✉️ New Email: ");
            scanf(" %[^\n]", new_email);
            if (validate_email(addressBook, new_email, x))
                break;
        }
        strcpy(addressBook->contacts[x].email, new_email);
        printSuccess("Email updated!");
        break;
    default:
        printError("Invalid option.");
    }
}

void deleteContactDetails(AddressBook *addressBook, int x)
{
    printLoading("Deleting contact");
    for (int i = x; i < addressBook->contactCount - 1; i++)
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    addressBook->contactCount--;
    printSuccess("Contact deleted successfully!");
}

// ===================== Validation =====================
int validate_name(AddressBook *addressBook, char *n)
{
    for (int i = 0; n[i]; i++)
    {
        if (!isalpha(n[i]) && n[i] != ' ')
        {
            printError("Invalid Name");
            return 0;
        }
    }
    return 1;
}
int validate_phone(AddressBook *addressBook, char *p, int x)
{
    int len = strlen(p);
    if (len != 10)
    {
        printError("Phone must be 10 digits");
        return 0;
    }

    for (int i = 0; i < len; i++)
    {
        if (!isdigit(p[i]))
        {
            printError("Phone digits only");
            return 0;
        }
    }

    for (int i = 0; i < len - 2; i++)
    {
        if (p[i] == p[i + 1] && p[i] == p[i + 2])
        {
            printError("No 3 repeated digits");
            return 0;
        }
    }

    int cons = 1;
    for (int i = 0; i < len - 1; i++)
    {
        if (p[i + 1] - p[i] == 1)
            cons++;
        else
            cons = 1;

        if (cons >= 5)
        {
            printError("No sequential numbers");
            return 0;
        }
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i != x && strcmp(addressBook->contacts[i].phone, p) == 0)
        {
            printError("Phone exists");
            return 0;
        }
    }

    return 1;
}

int validate_email(AddressBook *addressBook, char *e, int x)
{
    int len = strlen(e);

    if (!isalpha(e[0]))
    {
        printError("Email must start with an alphabet");
        return 0;
    }

    int at = -1, count = 0;
    for (int i = 0; i < len; i++)
    {
        if (e[i] == '@')
        {
            at = i;
            count++;
        }
    }
    if (count != 1)
    {
        printError("Only one '@' allowed");
        return 0;
    }

    if (len < 5 || strcmp(&e[len - 4], ".com") != 0)
    {
        printError("Email must end with .com");
        return 0;
    }
    if (at >= len - 4)
    {
        printError("Invalid email");
        return 0;
    }

    for (int i = 0; i < at; i++)
    {
        if (!(isalnum(e[i]) || e[i] == '.' || e[i] == '_' || e[i] == '-'))
        {
            printError("Invalid character before '@'");
            return 0;
        }
    }

    char last = e[at - 1];
    if (last == '.' || last == '_' || last == '-')
    {
        printError("Invalid character before '@'");
        return 0;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i != x && strcmp(addressBook->contacts[i].email, e) == 0)
        {
            printError("Email already exists");
            return 0;
        }
    }

    return 1;
}
