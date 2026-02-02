#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>


struct Contact                                      // Structure to hold individual contact details
{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook                                  // Structure to hold address book details   
{
    struct Contact contacts[100];
    int contactCount;
    int index_record[100];
    int ir_size;
};

void pull_file_data(struct AddressBook *,char *);       // Load contact data from file into address book structure

void add_contact(struct AddressBook *addressBook);      // Adds a new contact
int val_phone(char *);                                  // Validates phone number                
int val_email(char *);                                  // Validates email ID
void search_contact(struct AddressBook *addressBook);   // Searches contact by name, phone, or email
void search_by_name(struct AddressBook *addressBook, char *name_s);             //  Searches contact by name
void search_by_phone(struct AddressBook *addressBook,char *phone_s);           //   Searches contact by phone number
void search_by_email(struct AddressBook *addressBook,char *email_s);           //  Searches contact by email ID
void edit_contact(struct AddressBook *addressBook);     //   Modifies name, phone, or email of selected contact
void delete_contact(struct AddressBook *addressBook);   //   Deletes selected contact
void list_contacts(struct AddressBook *addressBook);    //   Displays all contacts in address book
int phone_unique(struct AddressBook *, char *);       // checks if phone number is unique in address book
int email_unique(struct AddressBook *, char *);       // checks if email ID is unique in address book

void push_data_to_file(struct AddressBook *, char *);   // Save contact data from address book structure to file


#endif
