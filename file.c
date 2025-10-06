#include "contact.h"

// ===================== Load Contacts =====================
void LoadContacts(AddressBook *addressBook) {
    FILE *fptr = fopen("contact.txt", "r");
    if(fptr == NULL) {
        printInfo("No contacts present in Address Book.");
        addressBook->contactCount = 0;
        return;
    }

    fscanf(fptr, "Total Contacts = %d\n", &(addressBook->contactCount));
    for(int i=0;i<addressBook->contactCount;i++)
        fscanf(fptr, "%[^,], %[^,], %[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    fclose(fptr);
    printSuccess("Contacts loaded successfully!");
}

// ===================== Save Contacts =====================
void saveContacts(AddressBook *addressBook) {
    FILE *fptr = fopen("contact.txt","w");
    if(fptr == NULL) { printError("Unable to save contacts."); return; }

    fprintf(fptr,"Total Contacts = %d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
        fprintf(fptr,"%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    fclose(fptr);
    printSuccess("Contacts saved to file successfully!");
}
