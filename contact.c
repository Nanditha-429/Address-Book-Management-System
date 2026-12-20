#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include<ctype.h>
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
	if(addressBook->contactCount == 0)
	{
		printf("No contact present\n");
		return;
	}
	if(sortCriteria < 1 || sortCriteria > 3)
	{
		printf("Invalid option selected\n");
		return;
	}
	for(int i= 0; i<addressBook->contactCount-1;i++)
	{
		for(int j = 0;j<addressBook->contactCount-i-1;j++)
		{
			int cmp = 0;

			if(sortCriteria == 1)
			{
				cmp = strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name);
			}
			else if(sortCriteria == 2)
			{
                                cmp = strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone);
			}
			else if(sortCriteria == 3)
			{
                                cmp = strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email);
			}
			if (cmp > 0)
			{
				Contact temp = addressBook->contacts[j];
				addressBook->contacts[j]=addressBook->contacts[j+1];
				addressBook->contacts[j+1]=temp;
			}
		}
	}
	printf("Name Phone Email\n");
	for(int i = 0; i<addressBook->contactCount;i++)
	{
		printf("%-20s %-15s %-20s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
	}


    /* Sort contacts based on the chosen criteria
     step 1 : Display menu 
     		1.sort by name 2.sort by mobile 3.sort by mail

     step 2: if choice is 1
             sort by name(function) and go to step5-

     step 3: if choice is 2
             sort by mobile and go to step 5

     step 4:if choice is 3
     	     sort by email and go to step 5

     step 5:print the sorted structure

     istep 6:exit */

}
int validate_name(char *name)
{
	for(int i = 0;name[i];i++)
	{
		if(!isalpha(name[i]) && name[i] != ' ')
		{
			printf("Invalid name: Special character or digit found.\n");
			return 0;
		}
	}
	return 1;
}
int validate_mobile(char *mobile,AddressBook *addressBook)
{
	if(strlen(mobile) != 10)
	{
		printf("Invalid mobile number: Mobile number must contain exactly 10 digits.\n");
		return 0;
	}
	if(mobile[0] < '6' || mobile[0] > '9')
    	{
		printf("Invalid mobile number: First digit must be between 6 and 9.\n");
        	return 0;
    	}
	for(int i = 0;mobile[i];i++)
	{
		if(!isdigit(mobile[i]))
		{
			printf("Invalid mobile number: Non-digit character found at position %d.\n", i);
			return 0;
		}
	}
	for(int i = 0; i<addressBook->contactCount;i++)
	{
		if(strcmp(addressBook->contacts[i].phone,mobile)==0)
		{
			printf("Mobile number exists in the address book.\n");
			return 2;
		}
	}
	return 1;
}

int validate_mail(char *mail,AddressBook *addressBook)
{
	if(!strchr(mail,'@') || !strstr(mail,".com"))
	{
		printf("Invalid email: '@' or '.com' is missing.\n");
		return 0;
	}
	int len_of_mail = strlen(mail);
	if(strcmp(mail+len_of_mail-4,".com") != 0)
	{
		printf("Invalid mail after .com nothing should be present\n");
		return 0;
	}
	if(mail[0] == '@' || strlen(mail) < 7)
	{
		printf("Give a proper mail id\n");
		return 0;
	}
	for(int i =0;mail[i];i++)
	{
		if(mail[i] == '@' && mail[i+1] == '.')
		{
			printf("@ and . should not be adjacent to each other\n");
			return 0;
		}
	}	
	int len = 0;
	for(int i = 0; mail[i]; i++)
	{
		if(mail[i] == '@')
		{
        		len++;
		}
		if(mail[i] == '.' && mail[i+1] == '.')
    		{
        		printf("Invalid email: Two dots can't be adjacent.\n");
        		return 0;
		}
	}
	if(len != 1)
	{
		printf("Invalid email: Must contain only one @.\n");
    		return 0;
	}
	for(int i = 0;mail[i];i++)
	{
		if(isupper(mail[i]) || mail[i] == ' ')
		{
			printf("Invalid email: Uppercase letter or space found at position %d.\n", i);
			return 0;
		}
	}
	for(int i = 0; i<addressBook->contactCount;i++)
	{
		if(strcmp(addressBook->contacts[i].email,mail)==0)
		{
			printf("Email exists in the address book.\n");
			return 2;
		}
	}
	return 1;
}


void createContact(AddressBook *addressBook)
{
      char name[50];
      while(1)
      {
	      printf("Enter the name:");
	      scanf(" %49[^\n]",name);
	      int ret = validate_name(name);
	      if(ret == 1)
	      {
		      strcpy(addressBook->contacts[addressBook->contactCount].name,name);
		      break;
	      }
	      else
	      {
		      printf("Invalid name.Use alphabets and spaces only\n");
	      }
       }
      char mobile[20];
      while(1)
      {
	      printf("Enter mobile number:");
	      scanf(" %19[^\n]",mobile);
	      int ret = validate_mobile(mobile,addressBook);
	      if(ret == 1)
	      {
		      strcpy(addressBook->contacts[addressBook->contactCount].phone,mobile);
		      break;
	      }
      }
      char mail[50];
      while(1)
      {
	      printf("Enter the mail:");
	      scanf(" %49[^\n]",mail);
	      int ret = validate_mail(mail,addressBook);
	      if(ret == 1)
	      {
		      strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
		      break;
	      }
      }
      addressBook->contactCount++;
      printf("Contact created successfully\n");


	/* Define the logic to create a Contacts */
    /* step 1: Read name from user

       step 2: Validate name(alphabets and space)

           if(valid) -> store in structure, goto step3

           if(not valid) -> goto step1

       step 3: Read mobile number from user

       step 4: Validate mobile number (numbers,10 digit,non-duplicate)

           if(valid) -> store in structure, goto step5

           if(not valid) -> goto step3

       step 5: Read email from user

       step 6: Validate email (@,.com ,non-duplicte, lowercase )

           if(valid) -> store in structure, goto step 7u

           if(not valid) -> goto step5

       step 7: Increment count
:
           print contact created successfully

    */
    
}

int searchContact(AddressBook *addressBook) 
{
    int opt;
    char n;
    char name[50];
    char mobile[20];
    char mail[50];
    printf("======MENU======\n1.Search by name\n2.Search by mobile number\n3.Search by mail\n");
    printf("select any one:");
    scanf("%d",&opt);
    switch(opt)
    {
	    case 1:
	    	    while(1)
		    {
			    printf("Enter the name:");
			    scanf(" %49[^\n]",name);
			    if(validate_name(name)==1)
			    {
      				    int found = 0,index = -1;
				    for(int i=0;i<addressBook->contactCount;i++)
			            {
					    if(strstr(addressBook->contacts[i].name,name) != NULL)
					    {
						    printf("%-20s %-15s %-20s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
						    found++;
						    index = i;
					    }
			             }
			             if (found == 0)
				     {
				   	printf("Contact not found\n");
					return -1;
			             }
				     else if(found > 1)
				     {
					     printf("Multiple contacts found.Enter mobile number of the person you want: ");
					     scanf(" %19[^\n]",mobile);
					     index = -1;
					     for(int i = 0;i<addressBook->contactCount;i++)
					     {
						     if(strcmp(addressBook->contacts[i].phone,mobile)==0)
						     {
							     printf("%-20s %-15s %-20s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
							     index = i;
							     break;
						     }
					     }
					     if(index == -1)
					     {
						     printf("Mobile number did not match\n");
					     }
				     }

		                     return index;
		            }
                            else
	                    {
				printf("Do you want to repeat(Y/y) or exit(N/n):");
    				scanf(" %c",&n);
				if(n != 'Y' && n != 'y')
				{
					return -1;
				}
			    }
		    }
		    break;
             		    
	    case 2:
		    while(1)
		    {
			    printf("Enter the mobile:");
			    scanf(" %19[^\n]",mobile);
			    if(validate_mobile(mobile,addressBook) != 0)
			    {
				    int found = 0,index=-1;
				    for(int i=0;i<addressBook->contactCount;i++)
			            {
					    if(strcmp(addressBook->contacts[i].phone,mobile) == 0)
					    {
						    printf("%-20s %-15s %-20s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
						    found = 1;
						    index = i;
					    }
			             }
			             if (!found)
				     {
				   	printf("Contact not found\n");
			             }
		                     return index;
		            }
                            else
	                    {
				printf("Do you want to repeat(Y/y) or exit(N/n):");
    				scanf(" %c",&n);
				if(n != 'Y' && n != 'y')
				{
					return -1;
				}
			    }
		    }
		    break;
	     
	    case 3:
		    while(1)
		    {
			    printf("Enter the mail:");
			    scanf(" %49[^\n]",mail);
			    if(validate_mail(mail,addressBook) != 0)
			    {
				    int found = 0,index=-1;
				    for(int i=0;i<addressBook->contactCount;i++)
			            {
					    if(strcmp(addressBook->contacts[i].email,mail) == 0)
					    {
						    printf("%-20s %-15s %-20s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
						    found = 1;
						    index = i;
					    }
			             }
			             if (!found)
				     {
				   	printf("Contact not found\n");
			             }
		                     return index;
		            }
                            else
	                    {
				printf("Do you want to repeat(Y/y) or exit(N/n):");
    				scanf(" %c",&n);
				if(n != 'Y' && n != 'y')
				{
					return -1;
				}
			    }
		    }
		    break;
	    default:
		     printf("Invalid option selected\n");
		     break;
	}
        return -1;
		    /* Define the logic for search
        step 1 : Display the menu and select the choice
                 1.Search by name, 2. Search by Mobile number, 3.Search by email

        step 2 : Choice is 1 -> Read name and validate

            if valid -> search for name in database

                if present -> print the details and return index and goto step5
                if not -> print error goto step5

            if not valid -> Ask for repeat or exit

                if repeat -> goto step2
                else -> goto step5

        step 3 : Choice is 2 -> Read mobile number and validate

            if valid -> search for mobile num in database

                if present -> print the details and return index goto step5
                if not -> print error goto step5

            if not valid -> Ask for repeat or exit

                if repeat -> goto step 3
                else -> goto step 5

        step 4: Choice is 3 -> Read email and validate

            if valid -> search for emeail in database

                if present -> print the details and return index goto step5
                if not -> print error goto step5

            if not valid -> Ask for repeat or exit

                if repeat -> goto step 4
                else -> goto step 5

        step 5 : retuen -1 Exit
i
    */

}

void editContact(AddressBook *addressBook)
{
	int opt;
	char n;
	char name[50];
	char mobile[20];
	char mail[50];
        int index = searchContact(addressBook);
	if(index ==-1)
	{
		printf("Error: Contact not found\n");
		return;
	}
	printf("======MENU======\n1.Edit name\n2.Edit mobile\n3.Edit mail\n");
	printf("select the option:");
	scanf("%d",&opt);
	switch(opt)
	{
		case 1:
			while(1)
			{ 
				printf("Enter name:");
				scanf(" %49[^\n]",name);
				if (validate_name(name) == 1)
				{
					strcpy(addressBook->contacts[index].name,name);
					printf("Name updated successfully\n");
					return;
				}
				else
				{
					printf("Do you want to repeat(Y/y) or exit(N/n)");
					scanf(" %c",&n);
					if(n != 'Y' && n != 'y')
					{
						return;
					}
				}
			}
			break;
                
		case 2:
			while(1)
			{ 
				printf("Enter mobile number:");
				scanf(" %19[^\n]",mobile);
				if (validate_mobile(mobile,addressBook) == 1)
				{
					strcpy(addressBook->contacts[index].phone,mobile);
					printf("Mobile updated successfully\n");
					return;
				}
				else
				{
					printf("Do you want to repeat(Y/y) or exit(N/n)");
					scanf(" %c",&n);
					if(n != 'Y' && n != 'y')
					{
						return;
					}
				}
			}
			break;
                
		case 3:
			while(1)
			{ 
				printf("Enter mail:");
				scanf(" %49[^\n]",mail);
				if (validate_mail(mail,addressBook) == 1)
				{
					strcpy(addressBook->contacts[index].email,mail);
					printf("mail updated successfully\n");
					return;
				}
				else
				{
					printf("Do you want to repeat(Y/y) or exit(N/n)");
					scanf(" %c",&n);
					if(n != 'Y' && n != 'y')
					{
						return;
					}
				}
			}
			break;
		default:
			printf("Invalid option selected");
			break;
	}
	/* Define the logic for Editcontact
	 step 1: call the searchfunction and store the index
	 	if index is -1 print error and go to step 6
		if not go to step2
	 step 2:if contact found--> display the menu and select the choice
	 	1.edit_name 2.edit_mobile 3.edit_mail

	step 3:if choice is 1 -->Read the name and validate it
		if valid-->update the name and print success msg
		  if not-->ask for repeat or exit
		    if repeat->go to step3
		    else->goto step 6

      	step 4:if choice is 2 -->read mobile num and validate it
		if valid-->update mobile and print success msg
		   if not-->ask for repeat or exit
		     if repeat-->go to step 4
		   else-->goto step 6

	step 5:if choice is 3-->read mail and validate it
		if valid-->update mail and print success msg
		   if not-->ask for repeat or exit
		      if repeat-->go to step 5
		   else-->goto step 6

	step 6:Exit */

}

void deleteContact(AddressBook *addressBook)
{
	int index = searchContact(addressBook);
	if(index == -1)
	{
		printf("Error: Contact not found\n");
		return;
	}
	for(int i = index;i<addressBook->contactCount-1;i++)
	{
		addressBook->contacts[i] = addressBook->contacts[i+1];
	}
	addressBook->contactCount--;
	printf("Contact deleted successfully\n");
	/* Define the logic for deletecontact 
	step 1:call the search function and store in index
		if index -1 print error and goto step 6
		if goto step 2

	step 2:delete the contact by shifting the position to the left side
		print success msg

     	step 3:	exit */

}
void load_contacts_from_file(AddressBook *addressBook)
{
	FILE *fptr = fopen("data.csv","r");
	while(fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email) != EOF)
	{
		addressBook->contactCount++;
	}
	fclose(fptr);
}

void save_contacts_to_file(AddressBook *addressBook)
{
	FILE *fptr = fopen("data.csv","w");
	for(int i= 0; i < addressBook->contactCount;i++)
	{
		fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
	}
	fclose(fptr);
}
