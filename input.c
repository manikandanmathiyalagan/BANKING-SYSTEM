#include "banking.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

int read_line(char *str, int size)
{
    int ch;
    int len;

    while(1)
    {
        if(fgets(str, size, stdin) == NULL)
        {
            return 0;
        }

        len = strlen(str);

        if(len > 0 && str[len - 1] == '\n')
        {
            str[len - 1] = '\0';
        }
        else if(!feof(stdin))
        {
            while((ch = getchar()) != '\n' && ch != EOF);

            printf("Input too long! Try again.\n");
            continue;
        }

        len = strlen(str);

        while(len > 0 && isspace((unsigned char)str[len - 1]))
        {
            str[--len] = '\0';
        }

        int start = 0;

        while(isspace((unsigned char)str[start]))
        {
            start++;
        }

        if(start > 0)
        {
            memmove(str, str + start, strlen(str + start) + 1);
        }

        if(str[0] == '\0')
        {
            printf("Input cannot be empty!\n");
            continue;
        }

        return 1;
    }
}

int read_int(int min, int max)
{
    char str[100];
    char *end;
    long value;

    while(1)
    {
        if(!read_line(str, sizeof(str)))
        {
            return -1;
        }

        errno = 0;
        value = strtol(str, &end, 10);

        if(errno == 0 && end != str &&
           *end == '\0' &&
           value >= min && value <= max)
        {
            return (int)value;
        }

        printf("Invalid number! Enter %d to %d: ", min, max);
    }
}

double read_amount(void)
{
    char str[100];
    char *end;
    double amount;

    while(1)
    {
        if(!read_line(str, sizeof(str)))
        {
            return -1;
        }

        errno = 0;
        amount = strtod(str, &end);

        if(errno == 0 && end != str &&
           *end == '\0' &&
           isfinite(amount) &&
           amount > 0 && amount <= 1000000.0)
        {
            double rounded = round(amount * 100.0) / 100.0;

            if(rounded > 0 &&
               fabs(amount - rounded) < 0.0000001)
            {
                return rounded;
            }
        }

        printf("Invalid amount! Enter a positive amount");
        printf(" (maximum 1000000, two decimal places): ");
    }
}
