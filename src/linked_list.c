/*
 * linked_list.c
 * -------------
 * Implementation of the singly linked list that stores all transactions for
 * the current session. See linked_list.h for the contract of each function.
 */

#include <stdio.h>
#include <stdlib.h>

#include "linked_list.h"

void list_init(TransactionList *list) {
    list->head = NULL;
    list->count = 0;
}

void list_append(TransactionList *list, Transaction *node) {
    node->next = NULL;

    if (list->head == NULL) {
        /* Empty list: the new node becomes the head. */
        list->head = node;
    } else {
        /* Walk to the last node and link the new one after it. */
        Transaction *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = node;
    }

    list->count++;
}

int list_insert_at(TransactionList *list, Transaction *node, int position) {
    /* Clamp the requested position into the valid range [1, count + 1]. */
    if (position < 1) {
        position = 1;
    }
    if (position > list->count + 1) {
        position = list->count + 1;
    }

    if (position == 1) {
        /* Insert at the head. */
        node->next = list->head;
        list->head = node;
    } else {
        /* Advance to the node just before the target position. */
        Transaction *prev = list->head;
        for (int i = 1; i < position - 1; i++) {
            prev = prev->next;
        }
        node->next = prev->next;
        prev->next = node;
    }

    list->count++;
    return position;
}

Transaction *list_get(const TransactionList *list, int position) {
    if (position < 1 || position > list->count) {
        return NULL;
    }

    Transaction *current = list->head;
    for (int i = 1; i < position; i++) {
        current = current->next;
    }
    return current;
}

double list_balance(const TransactionList *list) {
    double balance = 0.0;
    for (Transaction *current = list->head; current != NULL; current = current->next) {
        /* Transactions marked for deletion do not count toward the balance. */
        if (current->status != STATUS_DELETED) {
            balance += current->amount;
        }
    }
    return balance;
}

int list_size(const TransactionList *list) {
    return list->count;
}

void list_print(const TransactionList *list) {
    printf("[ Transactions ]\n");

    if (list->head == NULL) {
        printf("  (no transactions yet)\n");
        return;
    }

    int position = 1;
    for (Transaction *current = list->head; current != NULL;
         current = current->next, position++) {
        /*
         * Columns: position, left-aligned description, signed amount, then the
         * status marker. The "%+12.2f" prints a leading '+' for income and a
         * leading '-' for expenses, e.g. "+250.00" or "-45.00".
         */
        printf("%2d. %-22s %+12.2f   %s\n",
               position,
               current->description,
               current->amount,
               transaction_status_label(current->status));
    }
}

void list_free(TransactionList *list) {
    Transaction *current = list->head;
    while (current != NULL) {
        Transaction *next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
    list->count = 0;
}
