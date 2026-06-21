#include <stdlib.h>
#include <string.h>

#include "transaction.h"

/* Allocate a node, copy the description safely, and fill in the fields. */
Transaction *transaction_create(TransactionType type, const char *description, double amount, TransactionStatus status) {
    Transaction *node = malloc(sizeof(Transaction));
    if (node == NULL) {
        return NULL;
    }

    node->type = type;
    /* Copy at most MAX_DESC-1 chars and guarantee NUL termination. */
    strncpy(node->description, description, MAX_DESC - 1);
    node->description[MAX_DESC - 1] = '\0';
    node->amount = amount;
    node->status = status;
    node->next = NULL;

    return node;
}

const char *transaction_type_label(TransactionType type) {
    return (type == INCOME) ? "INC" : "EXP";
}

const char *transaction_status_label(TransactionStatus status) {
    switch (status) {
        case STATUS_SAVED:   return "(saved)";
        case STATUS_NEW:     return "+++ i";
        case STATUS_DELETED: return "--- d";
        default:             return "";
    }
}
