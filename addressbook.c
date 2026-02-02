#include "addressbook.h"
#include<string.h>

void pull_file_data(struct AddressBook * addressBook, char * file_name)    // Reads contact details from CSV file and stores them in address book
{
    FILE *fp = fopen(file_name,"r");            // open file in read mode

    int i=0;
    addressBook->contactCount = 0;              // Initialize contact count

    while(!feof(fp))                            // Read until end of file
    {
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);   // Read name, phone, email
        i++;
    }

    addressBook->contactCount=i;                // Update total number of contacts
    fclose(fp);                                 // Close the file   
}

void push_data_to_file(struct AddressBook * addressBook, char * file_name)      //  Writes address book data to given CSV file
{
    FILE *fp = fopen(file_name,"w");                            // opening file in write mode

    for(int i=0;i<addressBook->contactCount; i++)             // Write each contact's details to file   
    {
        fprintf(fp,"%s,",addressBook->contacts[i].name);
        fprintf(fp,"%s,",addressBook->contacts[i].phone);
        fprintf(fp,"%s\n",addressBook->contacts[i].email);
    }
    fclose(fp);
}

void add_contact(struct AddressBook *addressBook)                 //Adds a new contact after validating phone and email
{
    char name_t[60];
    char phone_t[15];
    char email_t[50];
    printf("Enter the name: ");
    scanf("%s",name_t);
    int res,flag = 0;
    do
    {
        if(flag)
            printf("----------- Enter different number --------------\n");
        printf("Enter the mobile number: ");
        scanf("%s",phone_t);
        res = val_phone(phone_t);
        if(res == 1 && phone_unique(addressBook,phone_t)==0)                                //For unique number checking
        {
            res = 0;
            flag =1; 
        }
    }while(res == 0);
    /*Scan Email ID from user and validating using function*/
    int re;
    flag=0;    
    do                                                                                                                
    {
        if(flag)
            printf("------------Email ID exists. Enter a different email ID------------\n");
        printf("Enter the Email id: ");
        scanf("%s",email_t);
        re = val_email(email_t);
        if(re==1 && email_unique(addressBook,email_t)==0)                                   //For unique Email id checking
        {
            re = 0;
            flag =1;
        }
    }while(re == 0);
    
    strcpy(addressBook -> contacts[addressBook -> contactCount].name,name_t);                // Store contact details in address book
    strcpy(addressBook -> contacts[addressBook -> contactCount].phone,phone_t);              // Store contact details in address book
    strcpy(addressBook -> contacts[addressBook -> contactCount].email,email_t);              // Store contact details in address book
    addressBook->contactCount++;

    printf("Contact added successfully.\n");
}

void search_contact(struct AddressBook *addressBook)           //  Allows user to search contact by name, phone, or email
{
    addressBook -> ir_size = 0;                         // Initialize index record size

    int option;
    printf("Searching Menu:\n");
    printf("1.Search by name\n");
    printf("2.Search by phone number\n");
    printf("3.Search by Email\n");
    printf("4.Exit\n");
    printf("Enter the option: ");
    scanf("%d",&option);                        // Get search option from user
    
    switch(option)                              // Perform search based on selected option
    {
        case 1:
            char name_s[50];                                                                        //Buffer to store name 
            printf("Enter Name: ");
            scanf("%s",name_s);
            search_by_name(addressBook,name_s);                                                        //Search contact by name
            break;
        case 2:
            char phone_s[15];
            int res;
            do
            {
                printf("Enter the mobile number: ");
                scanf("%s",phone_s);
                res = val_phone(phone_s);
            }while(res == 0);
            search_by_phone(addressBook,phone_s);                                                      //Search contact by phone number
            break;
        case 3:
            char email_s[50];
            int re;                                                                                    //Searching Email id and validating  mail id using Email validating function                                                                             // email id
            do
            {
                printf("Enter the Email id: ");
                scanf("%s",email_s);
                re = val_email(email_s);
            }while(re == 0);
            search_by_email(addressBook,email_s);                                                      //Search contact by email
            break;
        case 4:
            printf("Exit\n");                   // Exit search
            return;
        default:
            printf("Enter a valid input");      // Invalid option
    }

    if( addressBook->ir_size==0)
    {
        printf("Contact you are searching not found.\n");           //Check whether any matching records were found
    }                                                                
    else
    {
        for(int i=0;i<addressBook->ir_size;i++)                                                 //Display all matched contacts using stored indexes
        {
            int idx = addressBook->index_record[i];
            printf("%-4d  %-15s %-12s %-20s\n",i+1,addressBook->contacts[idx].name,addressBook->contacts[idx].phone,addressBook->contacts[idx].email);
        }
    }
}
            
void edit_contact(struct AddressBook *addressBook)      //   Modifies name, phone, or email of selected contact
{
    search_contact(addressBook);                        // Search for contact to edit

    while(addressBook -> ir_size==0)                // If no records found, prompt for valid details
    {
        printf("Enter valid details\n");
        search_contact(addressBook);
    }

    int s_no;                                       // Serial number of contact to edit
    printf("Enter a S.No: ");
    scanf("%d",&s_no);                             // Get serial number from user

    int idx = addressBook->index_record[s_no-1];        // Get index of selected contact
    printf("%s ",addressBook->contacts[idx].name);
    printf("%s ",addressBook->contacts[idx].phone);
    printf("%s ",addressBook->contacts[idx].email);

    int op;
    do                                              // Loop to edit contact details
    {
        printf("\n1.Edit by Name\n2.Edit by Phone\n3.Edit by Email\n4.Edit by Exit\n");
        printf("Please select one option: ");
        scanf("%d",&op);

        switch(op)                        // Perform edit based on selected option          
        {
            case 1:
            {
            char new_name[50];
            printf("Enter a new name: ");
            scanf("%s",new_name);

            strcpy(addressBook->contacts[idx].name,new_name);       // Update name
            }
            break;

            case 2:
            {
            char new_phone[15];
            int phone_res;                              // Validate new phone number
            do
            {
                printf("Enter the phone number: ");
                scanf(" %s",new_phone);
                phone_res = val_phone(new_phone);       // Validate phone number(function call)
            } while(phone_res == 0);

            strcpy(addressBook->contacts[idx].phone,new_phone);     // Update phone number
            }
            break;

            case 3:
            {
            char new_email[15];
            int email_res;
            do
            {
                printf("Enter Email ID: ");             // Validate new email ID
                scanf("%s",new_email);
                email_res = val_email(new_email);       // Validate email ID(function call)
            } while(email_res == 0);

            strcpy(addressBook->contacts[idx].email,new_email);     // Update email ID
            }
            break;

            case 4:
            printf("Exit");                                 // Exit edit
            return;

            default:
            printf("Invalid input");                    // Invalid option
        }
    }while(op!=4);                          // Loop continues until user chooses to exit
}
       
void delete_contact(struct AddressBook *addressBook)        //   Delete selected contact and shifts remaining records
{
    search_contact(addressBook);                    // Search for contact to delete

    while(addressBook -> ir_size==0)                // If no records found, prompt for valid details
    {
        printf("Enter valid details\n");
        search_contact(addressBook);                // Search for contact to delete
    }
    int s_no;
    printf("Enter a S.No: ");
    scanf("%d",&s_no);

    int idx = addressBook->index_record[s_no-1];    // Get index of selected contact
    printf("%s ",addressBook->contacts[idx].name);
    printf("%s ",addressBook->contacts[idx].phone);
    printf("%s ",addressBook->contacts[idx].email);

    int y_n;
    printf("Are you sure you want to delete the contact\n1 for yes\n0 for no:\n");      // Confirm deletion
    scanf("%d",&y_n);                           // Get user confirmation

    if(y_n)                                     // If user confirms deletion
    {
        for(int i=idx;i<addressBook->contactCount;i++)      // Shift remaining contacts to fill the gap
        {
            addressBook->contacts[i] = addressBook->contacts[i+1];      // Shift contact
            addressBook -> contactCount--;                  // Decrement contact count  
        }
    }
    else
    {
        return;
    }

}
void list_contacts(struct AddressBook *addressBook)         //   Displays all contacts in address book
{
    if((addressBook -> contactCount) == 0)                  // If no contacts available
    {
        printf("Contact Not Available");
    }
    else
    {
        for(int i=0;i<addressBook -> contactCount;i++)          // Display each contact's details
        {
            printf("%-4d %-15s",i+1,addressBook->contacts[i].name);
            printf("%-12s",addressBook->contacts[i].phone);
            printf("%-20s\n",addressBook->contacts[i].email);
        }
    }
}

int val_phone(char phone_t[])                           //  Validates phone number (10 digits, valid starting digit)
{
    if(strlen(phone_t)==10)                            // Check if phone number length is 10
    {   
        if(phone_t[0]>'5' && phone_t[0]<='9')           // Check if first digit is between 6 and 9
        {
            for(int i=1;i<=10;i++)
            {
                if(phone_t[i]<'0' || phone_t[i]>'9')        // Check if all characters are digits
                {
                    return 0;
                }
            }
        }
        else
        return 0;
    }
    else
    {
        return 0;
    }
    return 1;
}

int val_email(char email_t[])                       //   Validates email (must end with @gmail.com)
{
    if((email_t[0] != ' ')  && (email_t[0] != '\t') && (email_t[0] != '@'))         // Check for valid starting character
    {
        char * ret = strstr(email_t,"@gmail.com");          // Check if email contains "@gmail.com"
        if(ret == NULL)
        {
            return 0;
        }

        int re = strcmp(ret,"@gmail.com");              // Compare the end of email with "@gmail.com"

        if(re)                                      // If not matching, return invalid
        {
            return 0;
        }
    }
    else
    return 0;

    return 1;
}

void search_by_name(struct AddressBook *addressBook, char *name_s)                //  Searches contact by name
{
    for(int i=0;i<addressBook->contactCount;i++)            // Loop through all contacts
    {
        if(strcmp(addressBook -> contacts[i].name,name_s) == 0)      // If name matches, store index in index_record
        {
            addressBook->index_record[addressBook->ir_size] = i;        // Store index of matching contact
        }
    }
}

void search_by_phone(struct AddressBook *addressBook, char * phone_s)          //   Searches contact by phone number
{

    for(int i=0;i<addressBook->contactCount;i++)                // Loop through all contacts
    {
        if(strcmp(addressBook -> contacts[i].phone,phone_s) == 0)        // If phone number matches, store index in index_record
        {
            addressBook->index_record[addressBook->ir_size] = i;            // Store index of matching contact
            break;
        }
    }
}

void search_by_email(struct AddressBook *addressBook, char *email_s)               //  Searches contact by email ID
{   
    for(int i=0;i<addressBook->contactCount;i++)                    // Loop through all contacts
    {
        if(strcmp(addressBook -> contacts[i].email,email_s) == 0)        // If email ID matches, store index in index_record
        {
            addressBook->index_record[addressBook->ir_size] = i;            // Store index of matching contact
            break;
        }
    }
}

int phone_unique(struct AddressBook *addressBook, char *phone)       // checks if phone number is unique in address book
{
    for (int i = 0; i < addressBook->contactCount; i++)
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            return 0;                                               // Not unique
    return 1;                                                       // Unique
}

int email_unique(struct AddressBook *addressBook, char *email)      // checks if email ID is unique in address book
{
    for (int i = 0; i < addressBook->contactCount; i++)
        if (strcmp(addressBook->contacts[i].email, email) == 0)
            return 0;                                               // Not unique
    return 1;                                                       // Unique
}