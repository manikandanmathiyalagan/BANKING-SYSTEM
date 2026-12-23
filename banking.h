#ifndef BANKING_H
#define BANKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_SIZE 100
#define ADDRESS_SIZE 200
#define PHONE_SIZE 20
#define EMAIL_SIZE 100
#define DOB_SIZE 13

typedef enum
{
    SAVINGS = 1,
    CURRENT
} AccountType;

typedef enum
{
    DEPOSIT = 1,
    WITHDRAW
} TransactionType;

typedef struct Transaction
{
    unsigned long transaction_id;
    TransactionType type;
    double amount;
    double balance_after;
    time_t transaction_time;

    struct Transaction *next;

} Transaction;

typedef struct Customer
{
    unsigned long account_number;
    int pin;

    char name[NAME_SIZE];
    char address[ADDRESS_SIZE];
    char phone[PHONE_SIZE];
    char email[EMAIL_SIZE];
    char dob[DOB_SIZE];

    AccountType account_type;

    double balance;
    time_t opening_date;

    Transaction *transactions;

    struct Customer *next;

} Customer;

#endif
