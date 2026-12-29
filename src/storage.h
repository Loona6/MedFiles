/* Helpers for the plain-text and CSV files that hold all application data. */
#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include <stdio.h>

#define MAX_LINE 512

/* Reads one line without its line ending. Returns 0 at end of file. */
int storage_read_line(FILE *file, char *line, size_t size);

/*
 * Splits line in place at commas. Empty fields are kept, and the last field
 * takes the rest of the line. Missing fields are set to "". Returns the number
 * of fields found.
 */
int storage_split(char *line, char *fields[], int count);

/* Opens path for appending, writing header first if the file is new or empty. */
FILE *storage_open_append(const char *path, const char *header);

/* Replaces path with temp_path. Returns 0 on failure. */
int storage_replace(const char *temp_path, const char *path);

#endif
