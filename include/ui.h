#ifndef UI_H
#define UI_H

/*
 * ui.h
 * ----
 * The interactive front-end of the finance tracker. `run_tracker` drives the
 * whole session: it greets the user, optionally resumes a previous session,
 * runs the command loop, and saves to the log file on quit.
 */

/* Run the interactive Personal Finance Tracker session from start to finish. */
void run_tracker(void);

#endif /* UI_H */
