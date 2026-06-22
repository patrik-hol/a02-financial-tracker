#ifndef LINKED_LIST_H
#define LINKED_LIST_H

/*
 * linked_list.h
 * -------------
 * A singly linked list of transactions. All transactions are held here while
 * the program runs; nothing is written to disk until the user quits.
 *
 * The list keeps a running `count` of every node it contains, including nodes
 * that are merely marked for deletion (STATUS_DELETED). Positions used by the
 * insert and delete operations are 1-based and refer to this full ordering.
 */

#include "transaction.h"

typedef struct {
    Transaction *head;   /* first node, or NULL when the list is empty */
    int          count;  /* total nodes in the list (incl. ones marked deleted) */
} TransactionList;

/* Initialise an empty list. */
void list_init(TransactionList *list);

/* Append a node to the end of the list. */
void list_append(TransactionList *list, Transaction *node);

/*
 * Insert a node so that it occupies `position` (1-based). The position is
 * clamped to the valid range [1, count + 1], so out-of-range values simply
 * place the node at the nearest end. Returns the actual position used.
 */
int list_insert_at(TransactionList *list, Transaction *node, int position);

/* Return the node at `position` (1-based), or NULL if the position is invalid. */
Transaction *list_get(const TransactionList *list, int position);

/* Sum the amounts of every node that is NOT marked for deletion. */
double list_balance(const TransactionList *list);

/* Return the number of nodes currently in the list. */
int list_size(const TransactionList *list);

/* Print every transaction in a neatly aligned, numbered table. */
void list_print(const TransactionList *list);

/* Free all nodes and reset the list to empty. */
void list_free(TransactionList *list);

#endif
