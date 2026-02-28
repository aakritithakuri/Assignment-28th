#include <stdio.h>
#include <stdlib.h>

/* Day names indexed 0 (Sunday) to 6 (Saturday) */
static const char *DAY_NAMES[] = {
    "Sunday", "Monday", "Tuesday", "Wednesday",
    "Thursday", "Friday", "Saturday"
};

int main(void)
{
    int today      = -1;
    int daysAhead  = -1;
    int futureDay  = 0;

    /* --- Input: today's day --- */
    printf("Enter today's day (0=Sunday, 1=Monday, ..., 6=Saturday): ");
    if (scanf("%d", &today) != 1 || today < 0 || today > 6) {
        fprintf(stderr, "Error: Please enter a valid integer between 0 and 6.\n");
        return EXIT_FAILURE;
    }

    /* --- Input: number of days ahead --- */
    printf("Enter the number of days after today: ");
    if (scanf("%d", &daysAhead) != 1 || daysAhead < 0) {
        fprintf(stderr, "Error: Please enter a non-negative integer.\n");
        return EXIT_FAILURE;
    }

    /* --- Calculation --- */
    futureDay = (today + daysAhead) % 7;

    /* --- Output --- */
    printf("Today is %s. The future day is %s.\n",
           DAY_NAMES[today], DAY_NAMES[futureDay]);

    return EXIT_SUCCESS;
}