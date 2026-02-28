/*
 * SecureLogin.c
 * Exercise 3: Secure Login Attempt System
 * Simulates a PIN-based login with a maximum of 3 attempts,
 * input validation, and lockout on failure.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Hard-coded correct PIN */
#define CORRECT_PIN  6767 
#define MAX_ATTEMPTS  3
/* Maximum characters read per line to prevent buffer overrun */
#define INPUT_BUF_LEN 64

/*
 * Reads a line from stdin into buf (up to bufLen-1 chars).
 * Returns 1 on success, 0 on EOF or error.
 */
static int readLine(char *buf, int bufLen)
{
    if (fgets(buf, bufLen, stdin) == NULL) {
        return 0;
    }
    /* Discard any remaining characters if the line was too long */
    if (strchr(buf, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    } else {
        /* Remove trailing newline */
        buf[strcspn(buf, "\n")] = '\0';
    }
    return 1;
}

/*
 * Checks whether the string contains only digits (and an optional
 * leading minus sign, which we reject for PINs).
 * Returns 1 if all digits, 0 otherwise.
 */
static int isAllDigits(const char *str)
{
    if (str == NULL || *str == '\0') {
        return 0;
    }
    for (const char *p = str; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p)) {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    char inputBuf[INPUT_BUF_LEN];
    /* Use a small, bounded counter — no overflow possible within [0, MAX_ATTEMPTS] */
    int attemptsUsed = 0;
    int accessGranted = 0;

    while (attemptsUsed < MAX_ATTEMPTS) {
        int attemptsLeft;

        printf("Enter PIN: ");
        fflush(stdout);

        if (!readLine(inputBuf, sizeof(inputBuf))) {
            fprintf(stderr, "Error: Failed to read input.\n");
            break;
        }

        /* Validate: must be non-empty and all digits */
        if (!isAllDigits(inputBuf)) {
            printf("Error: Invalid input, numbers only.\n");
            /* Do NOT count this as an attempt */
            continue;
        }

        /* Convert to long to safely compare without assuming int size */
        long pinEntered = strtol(inputBuf, NULL, 10);

        if (pinEntered == CORRECT_PIN) {
            printf("Access Granted!\n");
            accessGranted = 1;
            break;
        }

        /* Wrong PIN — consume one attempt */
        attemptsUsed++;
        attemptsLeft = MAX_ATTEMPTS - attemptsUsed;

        if (attemptsLeft > 0) {
            printf("Wrong PIN. %d attempt(s) left.\n", attemptsLeft);
        }
    }

    if (!accessGranted) {
        printf("Access Denied. Account Locked.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}