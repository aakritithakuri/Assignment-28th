#include <stdio.h>
#include <stdlib.h>

/* Returns 1 if the given year is a leap year, 0 otherwise */
static int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/* Returns the number of days in the given month (1-12) and year */
static int daysInMonth(int month, int year)
{
    /* Days per month for a non-leap year (index 1-12) */
    static const int DAYS[] = {
        0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return DAYS[month];
}

/* Returns the name of a month given its number (1-12) */
static const char *monthName(int month)
{
    static const char *NAMES[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    return NAMES[month];
}

int main(void)
{
    int month = 0;
    int year  = 0;

    /* --- Input: month --- */
    printf("Enter the month (1-12): ");
    if (scanf("%d", &month) != 1 || month < 1 || month > 12) {
        fprintf(stderr, "Error: Please enter a valid month between 1 and 12.\n");
        return EXIT_FAILURE;
    }

    /* --- Input: year --- */
    printf("Enter the year (e.g. 2024): ");
    if (scanf("%d", &year) != 1 || year < 1) {
        fprintf(stderr, "Error: Please enter a valid positive year.\n");
        return EXIT_FAILURE;
    }

    /* --- Output --- */
    printf("%s %d had %d days.\n",
           monthName(month), year, daysInMonth(month, year));

    return EXIT_SUCCESS;
}