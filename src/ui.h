/* Console input and output. All keyboard input goes through this module. */
#ifndef UI_H
#define UI_H

#include <stddef.h>

void ui_init(void);
void ui_clear(void);
void ui_pause(void);

/* Reads one line. Anything that does not fit in buffer is discarded. */
void ui_read_line(const char *prompt, char *buffer, size_t size);

/* Like ui_read_line, but replaces commas so the value is safe to store in CSV. */
void ui_read_field(const char *prompt, char *buffer, size_t size);

/* Asks until a whole number in [min, max] is entered. */
int ui_read_int(const char *prompt, int min, int max);

/* Returns the first non-blank character entered, or '\0' for an empty line. */
char ui_read_choice(const char *prompt);

/* Reads a password, showing '*' for each character. */
void ui_read_password(const char *prompt, char *buffer, size_t size);

#endif
