#include "banking.h"

/* Function from customer.c */
Customer *customer_login(Customer *head);

/* Display one customer */
void view_account(Customer *head)
{
    Customer *customer = customer_login(head);

    if(customer == NULL)
        return;

    printf("\n========== ACCOUNT DETAILS ==========\n");

    printf("Account Number : %lu\n",
           customer->account_number);

    printf("Name           : %s\n",
           customer->name);

    printf("Address        : %s\n",
           customer->address);

    printf("Phone          : %s\n",
           customer->phone);

    printf("Email          : %s\n",
           customer->email);

    printf("Date of Birth  : %s\n",
           customer->dob);

    printf("Account Type   : %s\n",
           customer->account_type == SAVINGS ?
           "Savings" : "Current");

    printf("Balance        : Rs. %.2f\n",
           customer->balance);

    struct tm *date = localtime(&customer->opening_date);

    if(date != NULL)
    {
        char buffer[30];

        strftime(buffer, sizeof(buffer),
                 "%d/%m/%Y", date);

        printf("Opening Date   : %s\n", buffer);
    }

    printf("PIN            : ****\n");

    printf("=====================================\n");
}

/* Display all customer accounts */
void view_all_accounts(Customer *head)
{
    int count = 0;

    if(head == NULL)
    {
        printf("\nNo accounts available!\n");
        return;
    }

    printf("\n========== ALL BANK ACCOUNTS ==========\n");

    Customer *temp = head;

    while(temp != NULL)
    {
        count++;

        printf("\nCustomer %d\n", count);
        printf("-------------------------------------\n");

        printf("Account Number : %lu\n",
               temp->account_number);

        printf("Name           : %s\n",
               temp->name);

        printf("Phone          : %s\n",
               temp->phone);

        printf("Email          : %s\n",
               temp->email);

        printf("Account Type   : %s\n",
               temp->account_type == SAVINGS ?
               "Savings" : "Current");

        printf("Balance        : Rs. %.2f\n",
               temp->balance);

        printf("PIN            : ****\n");

        temp = temp->next;
    }

    printf("\n=====================================\n");
    printf("Total Accounts: %d\n", count);
}

/* Free all dynamically allocated memory */
void free_customers(Customer *head)
{
    Customer *temp;

    while(head != NULL)
    {
        Transaction *t = head->transactions;

        while(t != NULL)
        {
            Transaction *next_t = t->next;
            free(t);
            t = next_t;
        }

        temp = head;
        head = head->next;

        free(temp);
    }
}
