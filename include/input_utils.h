#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

/*
 * input_utils.h
 * -------------
 * Small, reusable helpers for robust line-based input. Reading whole lines and
 * then validating them (rather than using scanf directly) keeps the program
 * from crashing or looping on malformed input.
 */

/*
 * Read one line from stdin into `buffer` (at most size-1 chars). The trailing
 * newline is stripped. Returns 1 on success, or 0 on end-of-file.
 */
int read_line(char *buffer, int size);

/* Remove leading and trailing whitespace from `s` in place. */
void trim(char *s);

/* Return 1 if `s` is empty or contains only whitespace, otherwise 0. */
int is_blank(const char *s);

/*
 * Parse `text` as a strictly positive decimal amount.
 * Returns 1 and stores the value in *out on success. Returns 0 for non-numeric
 * input, trailing junk, or values that are zero or negative.
 */
int parse_amount(const char *text, double *out);

/*
 * Parse `text` as an integer. Returns 1 and stores the value in *out on
 * success, or 0 for non-numeric input or trailing junk.
 */
int parse_int(const char *text, int *out);

#endif
