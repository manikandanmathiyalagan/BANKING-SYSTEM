#include "banking.h"
#include <ctype.h>

/* Functions from other files */
int read_line(char *str, int size);
int read_int(int min, int max);

int secure_random(unsigned int *number);

int generate_account_number(Customer *head,
                            unsigned long *account_number);

int generate_pin(int *pin);

/* Validate phone number */
int valid_phone(char *phone)
{
    int i;

    if(strlen(phone) != 10)
        return 0;

    for(i = 0; phone[i] != '\0'; i++)
    {
        if(!isdigit((unsigned char)phone[i]))
            return 0;
    }

    return 1;
}

/* Basic email validation */
int valid_email(char *email)
{
    char *at = strchr(email, '@');

    if(at == NULL || at == email)
        return 0;

    if(strchr(at + 1, '@') != NULL)
        return 0;

    char *dot = strchr(at + 1, '.');

    if(dot == NULL || dot == at + 1 ||
       dot[1] == '\0')
        return 0;

    return 1;
}

/* Validate date of birth: DD/MM/YYYY */
int valid_dob(char *dob)
{
    int day, month, year;
    char extra;

    if(strlen(dob) != 10)
        return 0;

    if(sscanf(dob, "%2d/%2d/%4d%c",
              &day, &month, &year, &extra) != 3)
        return 0;

    if(dob[2] != '/' || dob[5] != '/')
        return 0;

    for(int i = 0; i < 10; i++)
    {
        if(i == 2 || i == 5)
            continue;

        if(!isdigit((unsigned char)dob[i]))
            return 0;
    }

    time_t now = time(NULL);

    if(now == (time_t)-1)
        return 0;

    struct tm *current = localtime(&now);

    if(current == NULL)
        return 0;

    int current_year = current->tm_year + 1900;

    if(year < current_year - 120 ||
       year > current_year)
        return 0;

    struct tm date = {0};

    date.tm_mday = day;
    date.tm_mon = month - 1;
    date.tm_year = year - 1900;
    date.tm_isdst = -1;

    time_t birth = mktime(&date);

    if(birth == (time_t)-1)
        return 0;

    if(date.tm_mday != day ||
       date.tm_mon != month - 1 ||
       date.tm_year != year - 1900)
        return 0;

    if(birth > now)
        return 0;

    return 1;
}

/* Check transaction ID uniqueness */
int transaction_id_exists(Customer *head,
                          unsigned long id)
{
    while(head != NULL)
    {
        Transaction *t = head->transactions;

        while(t != NULL)
        {
            if(t->transaction_id == id)
                return 1;

            t = t->next;
        }

        head = head->next;
    }

    return 0;
}

/* Create new customer account */
void create_account(Customer **head)
{
    Customer *new_customer;
    Transaction *opening;
    unsigned int random_number;
    unsigned long transaction_id = 0;
    int choice;
    int found = 0;

    new_customer = calloc(1, sizeof(Customer));

    if(new_customer == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\n===== CREATE NEW ACCOUNT =====\n");

    printf("Enter Customer Name: ");

    if(!read_line(new_customer->name, NAME_SIZE))
        goto cancelled;

    printf("Enter Address: ");

    if(!read_line(new_customer->address, ADDRESS_SIZE))
        goto cancelled;

    do
    {
        printf("Enter 10-digit Phone Number: ");

        if(!read_line(new_customer->phone, PHONE_SIZE))
            goto cancelled;

        if(!valid_phone(new_customer->phone))
            printf("Invalid phone number!\n");

    } while(!valid_phone(new_customer->phone));

    do
    {
        printf("Enter Email: ");

        if(!read_line(new_customer->email, EMAIL_SIZE))
            goto cancelled;

        if(!valid_email(new_customer->email))
            printf("Invalid email!\n");

    } while(!valid_email(new_customer->email));

    do
    {
        printf("Enter DOB (DD/MM/YYYY): ");

        if(!read_line(new_customer->dob, DOB_SIZE))
            goto cancelled;

        if(!valid_dob(new_customer->dob))
            printf("Invalid date of birth!\n");

    } while(!valid_dob(new_customer->dob));

    printf("\nSelect Account Type:\n");
    printf("1. Savings\n");
    printf("2. Current\n");
    printf("Enter choice: ");

    choice = read_int(1, 2);

    if(choice == -1)
        goto cancelled;

    new_customer->account_type = (AccountType)choice;

    if(!generate_account_number(*head,
                                &new_customer->account_number))
    {
        printf("Account number generation failed!\n");
        goto cancelled;
    }

    if(!generate_pin(&new_customer->pin))
    {
        printf("PIN generation failed!\n");
        goto cancelled;
    }

    /* Fixed opening balance: Rs.1000 */
    new_customer->balance = 1000.00;

    new_customer->opening_date = time(NULL);

    if(new_customer->opening_date == (time_t)-1)
    {
        printf("Date generation failed!\n");
        goto cancelled;
    }

    opening = calloc(1, sizeof(Transaction));

    if(opening == NULL)
    {
        printf("Memory allocation failed!\n");
        goto cancelled;
    }

    for(int i = 0; i < 1000; i++)
    {
        if(!secure_random(&random_number))
            break;

        transaction_id = 100000UL +
                         (random_number % 900000U);

        if(!transaction_id_exists(*head, transaction_id))
        {
            found = 1;
            break;
        }
    }

    if(!found)
    {
        printf("Transaction ID generation failed!\n");
        free(opening);
        goto cancelled;
    }

    opening->transaction_id = transaction_id;
    opening->type = DEPOSIT;
    opening->amount = 1000.00;
    opening->balance_after = 1000.00;
    opening->transaction_time = new_customer->opening_date;
    opening->next = NULL;

    new_customer->transactions = opening;
    new_customer->next = NULL;

    /* Add customer to linked list */
    if(*head == NULL)
    {
        *head = new_customer;
    }
    else
    {
        Customer *temp = *head;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = new_customer;
    }

    printf("\n===== ACCOUNT CREATED =====\n");

    printf("Name           : %s\n", new_customer->name);

    printf("Account Number : %lu\n",
           new_customer->account_number);

    printf("PIN            : %04d\n",
           new_customer->pin);

    printf("Account Type   : %s\n",
           choice == 1 ? "Savings" : "Current");

    printf("Opening Balance: Rs. %.2f\n",
           new_customer->balance);

    printf("\nIMPORTANT: Remember your PIN!\n");
    printf("It will not be displayed again.\n");

    return;

cancelled:
    printf("Account creation cancelled.\n");
    free(new_customer);
}
