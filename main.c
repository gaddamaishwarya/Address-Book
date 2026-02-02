// Name : G.Aishwarya
// Date : 05-01-2026
// Description: This project implements an address book application in C that allows users to add, search, edit, delete, and list contacts. 
// The contact data is stored in a CSV file for persistence.

#include "addressbook.h"

int main() 
{
    int choice;
 
    struct AddressBook addressBook;                     // Declare AddressBook structure variable

	pull_file_data(&addressBook, "database.csv");       // Load existing contact data from file into structure

    do 
    {
	printf("\nAddress Book Menu:\n");
	printf("1. Add/Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Exit\n");
	printf("Enter your choice: ");

	scanf("%d", &choice);							// Get user choice

	switch (choice) 
	{
	    case 1:
		add_contact(&addressBook);					// Add a new contact
		break;

	    case 2:
		search_contact(&addressBook);				// Search for a contact
		break;

	    case 3:
		edit_contact(&addressBook);					// Edit an existing contact
		break;

	    case 4:
		delete_contact(&addressBook);				// Delete a contact
		break;

	    case 5:
		list_contacts(&addressBook);				// List all contacts		
		break;

	    case 6:
		printf("Saving and Exiting...\n");                  // Save data to file and exit the program
		push_data_to_file(&addressBook,"database.csv");		// Save contact data to file
		break;

	    default:
		printf("Invalid choice. Please try again.\n");
	}
    } while (choice != 6);                                // Loop continues until user chooses Exit
    return 0;
}
