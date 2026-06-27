/*
 * file_io.c
 * ---------
 * Implementation of loading and saving the transaction log. See file_io.h for
 * the file format.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_io.h"
#include "transaction.h"
#include "linked_list.h"

int load_transactions(const char *path, TransactionList *list) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return 0;  /* no log file yet — caller starts with an empty list */
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp) != NULL) {
        /* Strip the trailing newline. */
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
        }

        /* Ignore comment lines and blank lines. */
        if (line[0] == '#' || line[0] == '\0') {
            continue;
        }

        /* Split the line into TYPE | DESCRIPTION | AMOUNT. */
        char *type_field = strtok(line, "|");
        char *desc_field = strtok(NULL, "|");
        char *amount_field = strtok(NULL, "|");
        if (type_field == NULL || desc_field == NULL || amount_field == NULL) {
            continue;  /* malformed line — skip it gracefully */
        }

        TransactionType type =
            (strcmp(type_field, "INC") == 0) ? INCOME : EXPENSE;

        double amount = strtod(amount_field, NULL);
        /* Normalise the sign so it always matches the type. */
        if (type == INCOME && amount < 0.0) {
            amount = -amount;
        } else if (type == EXPENSE && amount > 0.0) {
            amount = -amount;
        }

        Transaction *node =
            transaction_create(type, desc_field, amount, STATUS_SAVED);
        if (node != NULL) {
            list_append(list, node);
        }
    }

    fclose(fp);
    return 1;
}

int save_transactions(const char *path, const TransactionList *list) {
    FILE *fp = fopen(path, "w");  /* "w" overwrites the existing file */
    if (fp == NULL) {
        return 0;
    }

    /* Re-write the explanatory header. */
    fprintf(fp, "# Format: TYPE|DESCRIPTION|AMOUNT\n");
    fprintf(fp, "# TYPE: INC (Income) or EXP (Expense)\n");
    fprintf(fp, "# AMOUNT: Positive decimal number\n");
    fprintf(fp, "\n");

    for (Transaction *current = list->head; current != NULL;
         current = current->next) {
        /* Skip transactions the user marked for deletion. */
        if (current->status == STATUS_DELETED) {
            continue;
        }
        fprintf(fp, "%s|%s|%.2f\n",
                transaction_type_label(current->type),
                current->description,
                current->amount);
    }

    fclose(fp);
    return 1;
}
