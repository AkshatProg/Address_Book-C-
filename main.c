#include "contact.h"

int main() {
    AddressBook addressbook;
    LoadContacts(&addressbook);

    int opt;
    do {
        printf("\n======================================\n");
        printf("📖  ADDRESS BOOK MENU  📖\n");
        printf("======================================\n");
        printf("1️⃣  Create Contact\n2️⃣  Search Contact\n3️⃣  Edit Contact\n4️⃣  Delete Contact\n5️⃣  List Contacts\n6️⃣  Save Contacts\n7️⃣  Exit\n");
        printf("Select your choice: ");
        scanf("%d", &opt);

        switch(opt){
            case 1: createContact(&addressbook); break;
            case 2: searchContact(&addressbook); break;
            case 3: 
                if(addressbook.contactCount==0) printInfo("No contacts to edit.");
                else editContact(&addressbook);
                break;
            case 4:
                if(addressbook.contactCount==0) printInfo("No contacts to delete.");
                else deleteContact(&addressbook);
                break;
            case 5: listContacts(&addressbook); break;
            case 6: saveContacts(&addressbook); break;
            case 7:
                printInfo("Exiting Address Book... 👋");
                break;
            default: printError("Invalid choice. Try again!");
        }
    } while(opt != 7);

    // ===================== Signature =====================
    printf("\n======================================\n");
    printf("✨ Project by: Akshat Sinha\n");
    printf("🎓 Learned in: Emertxe Embedded System Course\n");
    printf("💻 GitHub: https://github.com/AkshatProg\n");
    printf("======================================\n");

    return 0;
}
