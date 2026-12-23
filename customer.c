#include "banking.h"
#include <errno.h>
#include <limits.h>

/* Functions from input.c */
int read_line(char *str, int size);
int read_int(int min, int max);

/* Generate random number using Linux OS */
int secure_random(unsigned int *number)
{
    FILE *fp;

    fp = fopen("/dev/urandom", "rb");

    if(fp == NULL)
    {
        return 0;
    }

    if(fread(number, sizeof(*number), 1, fp) != 1)
    {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

/* Search customer using account number */
Customer *find_customer(Customer *head,
                        unsigned long account_number)
{
    Customer *temp = head;

    while(temp != NULL)
    {
        if(temp->account_number == account_number)
        {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

/* Generate unique account number */
int generate_account_number(Customer *head,
                            unsigned long *account_number)
{
    unsigned int random_number;
    unsigned long number;
    int attempts;

    for(attempts = 0; attempts < 1000; attempts++)
    {
        if(!secure_random(&random_number))
        {
            return 0;
        }

        number = 1000000000UL +
                 (random_number % 900000000U);

        if(find_customer(head, number) == NULL)
        {
            *account_number = number;
            return 1;
        }
    }

    return 0;
}

/* Generate four-digit PIN */
int generate_pin(int *pin)
{
    unsigned int random_number;

    if(!secure_random(&random_number))
    {
        return 0;
    }

    *pin = 1000 + (random_number % 9000);

    return 1;
}

/* Verify customer account number and PIN */
Customer *customer_login(Customer *head)
{
    char input[100];
    char *end;
    unsigned long account_number;
    int pin;

    printf("Enter Account Number: ");

    if(!read_line(input, sizeof(input)))
    {
        return NULL;
    }

    errno = 0;

    if(input[0] == '-')
    {
        printf("Invalid account number or PIN!\n");
        return NULL;
    }

    account_number = strtoul(input, &end, 10);

    if(errno != 0 || end == input || *end != '\0')
    {
        printf("Invalid account number or PIN!\n");
        return NULL;
    }

    printf("Enter PIN: ");
    pin = read_int(1000, 9999);

    Customer *customer = find_customer(head, account_number);

    if(customer == NULL || customer->pin != pin)
    {
        printf("Invalid account number or PIN!\n");
        return NULL;
    }

    printf("Login Successful!\n");

    return customer;
}
