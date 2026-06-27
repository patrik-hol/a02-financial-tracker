#ifndef FILE_IO_H
#define FILE_IO_H

/*
 * file_io.h
 * ---------
 * Reading the transaction log into the linked list at start-up and writing
 * the linked list back to the log when the user quits.
 *
 * File format (one transaction per line, '#' lines are comments):
 *     TYPE|DESCRIPTION|AMOUNT
 *     TYPE   : INC (income) or EXP (expense)
 *     AMOUNT : decimal number; expenses are written as negative values
 */

#include "linked_list.h"

/* Default location of the transaction log relative to the working directory. */
#define LOG_PATH "logs/transaction_log.txt"

/*
 * Load transactions from `path` into `list`, each marked STATUS_SAVED.
 * Returns 1 on success, or 0 if the file could not be opened (no log yet).
 */
int load_transactions(const char *path, TransactionList *list);

/*
 * Write every non-deleted transaction in `list` to `path`, overwriting it.
 * Returns 1 on success, or 0 if the file could not be opened for writing.
 */
int save_transactions(const char *path, const TransactionList *list);

#endif /* FILE_IO_H */
