#include "banking.h"
#include <errno.h>

/* Account functions */
void create_account(Customer **head);

/* Display functions */
void view_account(Customer *head);
void view_all_accounts(Customer *head);
void free_customers(Customer *head);

/* Transaction functions */
void deposit_money(Customer *head);
void withdraw_money(Customer *head);
void transaction_history(Customer *head);

/* File handling functions */
int save_data(Customer *head);
int load_data(Customer **head);

int main()
{
    Customer *head = NULL;
    int choice;
    char input[100];
    char *end;
    long number;

    printf("\nWelcome to Banking Management System!\n");

    /* Load saved accounts */
    if(!load_data(&head))
    {
        printf("Warning: Saved data could not be loaded.\n");
        free_customers(head);
        return 1;
    }

    do
    {
        printf("\n====================================\n");
        printf("      BANKING MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Create New Account\n");
        printf("2. Update Account\n");
        printf("3. Delete Account\n");
        printf("4. View Account\n");
        printf("5. Deposit Money\n");
        printf("6. Withdraw Money\n");
        printf("7. View All Accounts\n");
        printf("8. Transaction History\n");
        printf("9. Save Data\n");
        printf("0. Exit\n");

        printf("====================================\n");
        printf("Enter your choice: ");

        if(fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nInput ended. Saving data...\n");
            break;
        }

        if(strchr(input, '\n') == NULL)
        {
            int ch;

            while((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            printf("Invalid choice! Try again.\n");
            continue;
        }

        errno = 0;
        number = strtol(input, &end, 10);

        while(*end == ' ' || *end == '\t')
        {
            end++;
        }

        if(errno != 0 || end == input ||
           (*end != '\n' && *end != '\0') ||
           number < 0 || number > 9)
        {
            printf("Invalid choice! Try again.\n");
            continue;
        }

        choice = (int)number;

        switch(choice)
        {
            case 1:
                create_account(&head);
                break;

            case 2:
                printf("Update Account: Coming soon!\n");
                break;

            case 3:
                printf("Delete Account: Coming soon!\n");
                break;

            case 4:
                view_account(head);
                break;

            case 5:
                deposit_money(head);
                break;

            case 6:
                withdraw_money(head);
                break;

            case 7:
                view_all_accounts(head);
                break;

            case 8:
                transaction_history(head);
                break;

            case 9:
                save_data(head);
                break;

            case 0:
                printf("\nExiting Banking System...\n");
                break;
        }

    } while(choice != 0);

    /* Save data before exit */
    if(!save_data(head))
    {
        printf("Warning: Data could not be saved!\n");
        free_customers(head);
        return 1;
    }

    /* Release allocated memory */
    free_customers(head);

    printf("Thank you for using our Banking System!\n");

    return 0;
}
