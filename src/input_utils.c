/*
 * input_utils.c
 * -------------
 * Implementation of the line-based input helpers declared in input_utils.h.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "input_utils.h"

int read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;  /* end-of-file or read error */
    }

    /* Strip the trailing newline, if present. */
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
    return 1;
}

void trim(char *s) {
    /* Skip leading whitespace, then shift the remainder to the front. */
    char *start = s;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    if (start != s) {
        memmove(s, start, strlen(start) + 1);
    }

    /* Chop trailing whitespace. */
    size_t length = strlen(s);
    while (length > 0 && isspace((unsigned char)s[length - 1])) {
        s[--length] = '\0';
    }
}

int is_blank(const char *s) {
    while (*s != '\0') {
        if (!isspace((unsigned char)*s)) {
            return 0;
        }
        s++;
    }
    return 1;
}

int parse_amount(const char *text, double *out) {
    char *end;
    double value = strtod(text, &end);

    if (end == text) {
        return 0;  /* no number could be read */
    }
    /* Allow trailing whitespace but reject any other trailing characters. */
    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;  /* non-numeric junk after the number */
    }
    if (value <= 0.0) {
        return 0;  /* reject zero and negative amounts */
    }

    *out = value;
    return 1;
}

int parse_int(const char *text, int *out) {
    char *end;
    long value = strtol(text, &end, 10);

    if (end == text) {
        return 0;  /* no digits */
    }
    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;  /* trailing junk */
    }

    *out = (int)value;
    return 1;
}
