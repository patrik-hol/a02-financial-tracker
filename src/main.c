/*
 * main.c
 * ------
 * Entry point for the Personal Finance Tracker (fintrack).
 *
 * The whole interactive session is driven by run_tracker(); main simply hands
 * control over to it. Keeping main tiny is intentional: the program logic lives
 * in small, focused modules (ui, linked_list, file_io, input_utils, transaction).
 */

#include "ui.h"

int main(void) {
    run_tracker();
    return 0;
}
