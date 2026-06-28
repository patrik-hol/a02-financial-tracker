/*
 * ui.c
 * ----
 * The interactive, command-driven front-end. It greets the user, optionally
 * resumes the previous session, then loops reading commands until the user
 * quits. All changes happen in the linked list; the log file is only touched
 * when the user runs `quit`.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "ui.h"
#include "transaction.h"
#include "linked_list.h"
#include "file_io.h"
#include "input_utils.h"

/*
 * Convert a dollar amount to whole cents, rounding to the nearest cent. This
 * removes tiny floating-point errors before we compare against zero or print,
 * so a balance of exactly 0 never displays as "Over Budget" by accident.
 */
static long to_cents(double amount) {
    return (long)(amount * 100.0 + (amount >= 0.0 ? 0.5 : -0.5));
}

/* Print the current balance and budget status in the standard two-line block. */
static void print_balance_status(const TransactionList *list) {
    long cents = to_cents(list_balance(list));
    double balance = cents / 100.0;

    if (cents < 0) {
        printf("Current Balance: -$%.2f\n", -balance);
        printf("Budget Status: Over Budget!\n");
    } else {
        printf("Current Balance: $%.2f\n", balance);
        printf("Budget Status: Within Budget\n");
    }
}

/* Show the list of supported commands. */
static void print_help(void) {
    printf("Available commands:\n");
    printf("  add income    - record a new income transaction\n");
    printf("  add expense   - record a new expense transaction\n");
    printf("  delete <pos>  - mark the transaction at <pos> for deletion\n");
    printf("  print         - display all transactions\n");
    printf("  quit          - save to the log file and exit\n");
    printf("\n");
}

/*
 * Handle "add income" / "add expense": prompt for description, amount and an
 * optional insert position, then add the new transaction to the list.
 */
static void handle_add(TransactionList *list, TransactionType type) {
    char buffer[MAX_LINE];
    const char *noun = (type == INCOME) ? "income" : "expense";
    const char *Noun = (type == INCOME) ? "Income" : "Expense";

    /* --- Description --- */
    printf("Enter %s description: ", noun);
    fflush(stdout);
    if (!read_line(buffer, sizeof(buffer))) {
        return;
    }
    trim(buffer);
    if (is_blank(buffer)) {
        printf("Description cannot be empty. Transaction cancelled.\n\n");
        return;
    }

    char description[MAX_DESC];
    strncpy(description, buffer, MAX_DESC - 1);
    description[MAX_DESC - 1] = '\0';

    /* --- Amount (validated) --- */
    printf("Enter amount: ");
    fflush(stdout);
    if (!read_line(buffer, sizeof(buffer))) {
        return;
    }
    trim(buffer);

    double amount;
    if (!parse_amount(buffer, &amount)) {
        printf("Invalid amount. Please enter a positive number. "
               "Transaction cancelled.\n\n");
        return;
    }
    /* Store expenses as negative so the running balance is a plain sum. */
    double signed_amount = (type == EXPENSE) ? -amount : amount;

    /* --- Optional insert position --- */
    printf("Insert at position (or press Enter to add at the end): ");
    fflush(stdout);
    if (!read_line(buffer, sizeof(buffer))) {
        return;
    }
    trim(buffer);

    Transaction *node =
        transaction_create(type, description, signed_amount, STATUS_NEW);
    if (node == NULL) {
        printf("Memory allocation failed. Transaction not added.\n\n");
        return;
    }

    if (is_blank(buffer)) {
        /* No position given: append to the end. */
        list_append(list, node);
        printf("%s added.\n\n", Noun);
    } else {
        int position;
        if (!parse_int(buffer, &position)) {
            /* Non-numeric position: fall back to appending. */
            list_append(list, node);
            printf("Invalid position. %s added at the end.\n\n", Noun);
        } else {
            int actual = list_insert_at(list, node, position);
            printf("%s added at position %d.\n\n", Noun, actual);
        }
    }

    print_balance_status(list);
    printf("\n");
}

/* Handle "delete <pos>": mark the transaction at the given position for removal. */
static void handle_delete(TransactionList *list, int position) {
    Transaction *node = list_get(list, position);

    if (node == NULL) {
        int size = list_size(list);
        if (size == 0) {
            printf("Invalid position %d. There are no transactions to delete.\n\n",
                   position);
        } else {
            printf("Invalid position %d. Please choose a position between 1 and %d.\n\n",
                   position, size);
        }
        return;
    }

    if (node->status == STATUS_DELETED) {
        printf("Transaction at position %d is already marked for deletion.\n\n",
               position);
        return;
    }

    node->status = STATUS_DELETED;
    printf("Transaction at position %d marked for deletion.\n\n", position);
    print_balance_status(list);
    printf("\n");
}

/* Handle "print": show the table followed by the balance/status block. */
static void handle_print(const TransactionList *list) {
    list_print(list);
    printf("\n");
    print_balance_status(list);
    printf("\n");
}

/*
 * Make a lowercase copy of `src` into `dest` (up to size-1 chars) so commands
 * can be matched case-insensitively without altering the user's original text.
 */
static void to_lower_copy(char *dest, const char *src, int size) {
    int i = 0;
    for (; src[i] != '\0' && i < size - 1; i++) {
        dest[i] = (char)tolower((unsigned char)src[i]);
    }
    dest[i] = '\0';
}

void run_tracker(void) {
    TransactionList list;
    list_init(&list);

    char buffer[MAX_LINE];

    printf("Welcome to your Personal Finance Tracker!\n\n");

    /* --- Optional resume of a previous session --- */
    printf("Would you like to resume your previous session? (y/n): ");
    fflush(stdout);
    if (read_line(buffer, sizeof(buffer))) {
        trim(buffer);
        if (buffer[0] == 'y' || buffer[0] == 'Y') {
            printf("\nResuming from last session...\n");
            if (load_transactions(LOG_PATH, &list)) {
                printf("Previous transactions loaded.\n\n");
            } else {
                printf("No previous log found. Starting with an empty list.\n\n");
            }
        } else {
            printf("\nStarting a new session with an empty list.\n\n");
        }
    }

    print_balance_status(&list);
    printf("\n");
    print_help();

    /* --- Main command loop --- */
    int running = 1;
    while (running) {
        printf("Enter command: ");
        fflush(stdout);

        if (!read_line(buffer, sizeof(buffer))) {
            /* End-of-file: stop without saving (file stays unchanged). */
            printf("\nInput ended. Exiting without saving.\n");
            break;
        }
        trim(buffer);
        if (is_blank(buffer)) {
            continue;
        }

        char command[MAX_LINE];
        to_lower_copy(command, buffer, sizeof(command));

        if (strcmp(command, "add income") == 0) {
            handle_add(&list, INCOME);
        } else if (strcmp(command, "add expense") == 0) {
            handle_add(&list, EXPENSE);
        } else if (strncmp(command, "delete", 6) == 0 &&
                   (command[6] == '\0' || command[6] == ' ')) {
            int position;
            if (parse_int(buffer + 6, &position)) {
                handle_delete(&list, position);
            } else {
                printf("Usage: delete <position>\n\n");
            }
        } else if (strcmp(command, "print") == 0) {
            handle_print(&list);
        } else if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            printf("Saving transactions to file...\n");
            if (save_transactions(LOG_PATH, &list)) {
                printf("Done. Exiting program.\n");
            } else {
                printf("Error: could not write to %s. Exiting anyway.\n", LOG_PATH);
            }
            running = 0;
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else {
            printf("Unknown command: '%s'\n", buffer);
            print_help();
        }
    }

    list_free(&list);
}
