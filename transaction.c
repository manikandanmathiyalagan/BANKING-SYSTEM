#include "banking.h"
#include <math.h>

/* Functions from other files */

Customer *customer_login(Customer *head);

double read_amount(void);

int secure_random(unsigned int *number);

int transaction_id_exists(Customer *head,
                          unsigned long id);

/* Generate unique transaction ID */

int generate_transaction_id(Customer *head,
                            unsigned long *id)
{
    unsigned int random_number;
    unsigned long number;
    int i;

    for(i = 0; i < 1000; i++)
    {
        if(!secure_random(&random_number))
        {
            return 0;
        }

        number = 100000UL +
                 (random_number % 900000U);

        if(!transaction_id_exists(head, number))
        {
            *id = number;
            return 1;
        }
    }

    return 0;
}

/* Add transaction */

int add_transaction(Customer *head,
                    Customer *customer,
                    TransactionType type,
                    double amount,
                    double new_balance)
{
    Transaction *new_transaction;
    Transaction *temp;

    new_transaction = calloc(1, sizeof(Transaction));

    if(new_transaction == NULL)
    {
        printf("Memory allocation failed!\n");
        return 0;
    }

    if(!generate_transaction_id(
        head, &new_transaction->transaction_id))
    {
        printf("Transaction ID generation failed!\n");
        free(new_transaction);
        return 0;
    }

    new_transaction->type = type;
    new_transaction->amount = amount;
    new_transaction->balance_after = new_balance;
    new_transaction->transaction_time = time(NULL);

    if(new_transaction->transaction_time == (time_t)-1)
    {
        free(new_transaction);
        return 0;
    }

    new_transaction->next = NULL;

    if(customer->transactions == NULL)
    {
        customer->transactions = new_transaction;
    }
    else
    {
        temp = customer->transactions;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = new_transaction;
    }

    return 1;
}

/* Deposit money */

void deposit_money(Customer *head)
{
    Customer *customer;
    double amount;
    double new_balance;

    printf("\n===== DEPOSIT MONEY =====\n");

    customer = customer_login(head);

    if(customer == NULL)
    {
        return;
    }

    printf("Enter Deposit Amount: ");

    amount = read_amount();

    if(amount <= 0)
    {
        return;
    }

    new_balance = customer->balance + amount;

    if(!isfinite(new_balance) ||
       new_balance > 1000000000.00)
    {
        printf("Balance limit exceeded!\n");
        return;
    }

    new_balance = round(new_balance * 100.0) / 100.0;

    if(!add_transaction(head, customer,
                        DEPOSIT, amount, new_balance))
    {
        printf("Deposit failed!\n");
        return;
    }

    customer->balance = new_balance;

    printf("\nDeposit Successful!\n");

    printf("Deposited Amount : Rs. %.2f\n", amount);

    printf("Current Balance  : Rs. %.2f\n",
           customer->balance);
}

/* Withdraw money */

void withdraw_money(Customer *head)
{
    Customer *customer;
    double amount;
    double new_balance;

    printf("\n===== WITHDRAW MONEY =====\n");

    customer = customer_login(head);

    if(customer == NULL)
    {
        return;
    }

    printf("Enter Withdrawal Amount: ");

    amount = read_amount();

    if(amount <= 0)
    {
        return;
    }

    if(amount > customer->balance)
    {
        printf("Insufficient Balance!\n");
        return;
    }

    new_balance = customer->balance - amount;

    new_balance = round(new_balance * 100.0) / 100.0;

    if(!add_transaction(head, customer,
                        WITHDRAW, amount, new_balance))
    {
        printf("Withdrawal failed!\n");
        return;
    }

    customer->balance = new_balance;

    printf("\nWithdrawal Successful!\n");

    printf("Withdrawn Amount : Rs. %.2f\n", amount);

    printf("Current Balance  : Rs. %.2f\n",
           customer->balance);
}

/* Display transaction history */

void transaction_history(Customer *head)
{
    Customer *customer;
    Transaction *temp;
    struct tm *time_info;
    char date[30];

    printf("\n===== TRANSACTION HISTORY =====\n");

    customer = customer_login(head);

    if(customer == NULL)
    {
        return;
    }

    temp = customer->transactions;

    if(temp == NULL)
    {
        printf("No transactions available!\n");
        return;
    }

    printf("\nAccount Number: %lu\n",
           customer->account_number);

    printf("\n%-10s %-10s %-12s %-12s %-20s\n",
           "Trans.ID", "Type", "Amount",
           "Balance", "Date & Time");

    printf("--------------------------------------------------------------\n");

    while(temp != NULL)
    {
        strcpy(date, "Unavailable");

        time_info = localtime(&temp->transaction_time);

        if(time_info != NULL)
        {
            strftime(date, sizeof(date),
                     "%d/%m/%Y %H:%M:%S", time_info);
        }

        printf("%-10lu %-10s %-12.2f %-12.2f %-20s\n",
               temp->transaction_id,
               temp->type == DEPOSIT ?
               "Deposit" : "Withdraw",
               temp->amount,
               temp->balance_after,
               date);

        temp = temp->next;
    }

    printf("--------------------------------------------------------------\n");

    printf("Current Balance: Rs. %.2f\n",
           customer->balance);
}
