#include "banking.h"
#include <stdint.h>

#define DATA_FILE "bank_data.dat"
#define TEMP_FILE "bank_data.tmp"
#define MAGIC "BANK001"
#define MAX_CUSTOMERS 10000
#define MAX_TRANSACTIONS 100000

/* Function from list.c */
void free_customers(Customer *head);

/* Count customers */
uint32_t count_customers(Customer *head)
{
    uint32_t count = 0;

    while(head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}

/* Count transactions */
uint32_t count_transactions(Transaction *head)
{
    uint32_t count = 0;

    while(head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}

/* Save all banking details */
int save_data(Customer *head)
{
    FILE *fp;
    Customer *customer;
    Transaction *transaction;
    uint32_t customers, transactions;
    int success = 1;

    fp = fopen(TEMP_FILE, "wb");

    if(fp == NULL)
    {
        printf("Cannot open file for saving!\n");
        return 0;
    }

    customers = count_customers(head);

    if(customers > MAX_CUSTOMERS)
        success = 0;

    if(success &&
       fwrite(MAGIC, 1, 8, fp) != 8)
        success = 0;

    if(success &&
       fwrite(&customers, sizeof(customers), 1, fp) != 1)
        success = 0;

    customer = head;

    while(customer != NULL && success)
    {
        Customer copy = *customer;

        copy.next = NULL;
        copy.transactions = NULL;

        transactions = count_transactions(
                           customer->transactions);

        if(transactions > MAX_TRANSACTIONS)
        {
            success = 0;
            break;
        }

        if(fwrite(&copy, sizeof(Customer), 1, fp) != 1)
        {
            success = 0;
            break;
        }

        if(fwrite(&transactions,
                  sizeof(transactions), 1, fp) != 1)
        {
            success = 0;
            break;
        }

        transaction = customer->transactions;

        while(transaction != NULL)
        {
            Transaction tcopy = *transaction;

            tcopy.next = NULL;

            if(fwrite(&tcopy,
                      sizeof(Transaction), 1, fp) != 1)
            {
                success = 0;
                break;
            }

            transaction = transaction->next;
        }

        customer = customer->next;
    }

    if(fclose(fp) != 0)
        success = 0;

    if(!success)
    {
        remove(TEMP_FILE);
        printf("Error saving data!\n");
        return 0;
    }

    if(rename(TEMP_FILE, DATA_FILE) != 0)
    {
        printf("Error replacing data file!\n");
        remove(TEMP_FILE);
        return 0;
    }

    printf("Bank data saved successfully!\n");

    return 1;
}

/* Validate loaded customer */
int valid_customer(Customer *c)
{
    if(memchr(c->name, '\0', NAME_SIZE) == NULL ||
       memchr(c->address, '\0', ADDRESS_SIZE) == NULL ||
       memchr(c->phone, '\0', PHONE_SIZE) == NULL ||
       memchr(c->email, '\0', EMAIL_SIZE) == NULL ||
       memchr(c->dob, '\0', DOB_SIZE) == NULL)
        return 0;

    if(c->account_number < 1000000000UL ||
       c->account_number > 9999999999UL)
        return 0;

    if(c->pin < 1000 || c->pin > 9999)
        return 0;

    if(c->account_type != SAVINGS &&
       c->account_type != CURRENT)
        return 0;

    if(c->balance < 0 ||
       c->balance > 1000000000.0)
        return 0;

    if(c->opening_date == (time_t)-1)
        return 0;

    return 1;
}

/* Load saved banking details */
int load_data(Customer **head)
{
    FILE *fp;
    char marker[8];
    uint32_t customers, transactions;
    uint32_t i, j;
    Customer *new_head = NULL;
    Customer *last_customer = NULL;
    uint32_t total_transactions = 0;
    int valid = 1;
    int ch;

    fp = fopen(DATA_FILE, "rb");

    if(fp == NULL)
    {
        printf("No saved data found.\n");
        return 1;
    }

    if(fread(marker, 1, 8, fp) != 8 ||
       memcmp(marker, MAGIC, 8) != 0)
        valid = 0;

    if(valid &&
       fread(&customers, sizeof(customers), 1, fp) != 1)
        valid = 0;

    if(valid && customers > MAX_CUSTOMERS)
        valid = 0;

    if(valid)
    {
        for(i = 0; i < customers; i++)
        {
            Customer *c = calloc(1, sizeof(Customer));

            if(c == NULL)
            {
                valid = 0;
                break;
            }

            if(fread(c, sizeof(Customer), 1, fp) != 1 ||
               !valid_customer(c))
            {
                free(c);
                valid = 0;
                break;
            }

            c->next = NULL;
            c->transactions = NULL;

            if(fread(&transactions,
                     sizeof(transactions), 1, fp) != 1 ||
               transactions > MAX_TRANSACTIONS ||
               total_transactions >
                   MAX_TRANSACTIONS - transactions)
            {
                free(c);
                valid = 0;
                break;
            }

            total_transactions += transactions;

            if(new_head == NULL)
                new_head = c;
            else
                last_customer->next = c;

            last_customer = c;

            Transaction *last_transaction = NULL;

            for(j = 0; j < transactions; j++)
            {
                Transaction *t =
                    calloc(1, sizeof(Transaction));

                if(t == NULL)
                {
                    valid = 0;
                    break;
                }

                if(fread(t, sizeof(Transaction), 1, fp) != 1)
                {
                    free(t);
                    valid = 0;
                    break;
                }

                if(t->transaction_id < 100000UL ||
                   t->transaction_id > 999999UL ||
                   (t->type != DEPOSIT &&
                    t->type != WITHDRAW) ||
                   !(t->amount > 0 &&
                     t->amount <= 1000000.0) ||
                   !(t->balance_after >= 0 &&
                     t->balance_after <= 1000000000.0) ||
                   t->transaction_time == (time_t)-1)
                {
                    free(t);
                    valid = 0;
                    break;
                }

                t->next = NULL;

                if(c->transactions == NULL)
                    c->transactions = t;
                else
                    last_transaction->next = t;

                last_transaction = t;
            }

            if(!valid)
                break;
        }
    }

    if(valid)
    {
        ch = fgetc(fp);

        if(ch != EOF || ferror(fp))
            valid = 0;
    }

    if(fclose(fp) != 0)
        valid = 0;

    if(!valid)
    {
        free_customers(new_head);

        printf("Saved data is damaged or invalid!\n");
        printf("Existing data file was not overwritten.\n");

        return 0;
    }

    free_customers(*head);
    *head = new_head;

    printf("Bank data loaded successfully!\n");

    return 1;
}
