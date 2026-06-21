#ifndef TRANSACTION_H
#define TRANSACTION_H

/*
 * transaction.h
 * -------------
 * Defines the fundamental data of the finance tracker: a single transaction
 * node used by the linked list, together with small helper functions that
 * describe a transaction (its type label and its display status label).
 */

/* Maximum number of characters stored for a transaction description. */
#define MAX_DESC 128

/* Maximum length of a single line read from the user or the log file. */
#define MAX_LINE 256

/* A transaction is either money coming in (INCOME) or going out (EXPENSE). */
typedef enum { INCOME, EXPENSE } TransactionType;

/*
 * The lifecycle status of a transaction while the program is running.
 *  - STATUS_SAVED   : loaded from the log file and unchanged this session.
 *  - STATUS_NEW     : inserted during this session, not yet written to file.
 *  - STATUS_DELETED : marked for deletion; still shown but excluded on save.
 */
typedef enum { STATUS_SAVED, STATUS_NEW, STATUS_DELETED } TransactionStatus;

/*
 * A single node of the transaction linked list.
 * `amount` is stored as a signed value: income is positive, expense is negative.
 *  This makes computing the running balance a simple sum.
 */
typedef struct Transaction {
    TransactionType    type;
    char               description[MAX_DESC];
    double             amount;      /* signed: income > 0, expense < 0 */
    TransactionStatus  status;
    struct Transaction *next;
} Transaction;

/* Allocate and initialise a new transaction node. Returns NULL on failure. */
Transaction *transaction_create(TransactionType type, const char *description,
                                double amount, TransactionStatus status);

/* Return the file label for a type: "INC" for income, "EXP" for expense. */
const char *transaction_type_label(TransactionType type);

/* Return the display marker for a status: "(saved)", "+++ i" or "--- d". */
const char *transaction_status_label(TransactionStatus status);

#endif
