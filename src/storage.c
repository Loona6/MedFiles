#include "storage.h"

#include <string.h>

int storage_read_line(FILE *file, char *line, size_t size)
{
    size_t length;

    if (fgets(line, (int)size, file) == NULL) {
        return 0;
    }

    length = strcspn(line, "\r\n");
    if (line[length] == '\0') { /* line too long: drop the remainder */
        int c;

        while ((c = fgetc(file)) != EOF && c != '\n') {
        }
    }
    line[length] = '\0';
    return 1;
}

int storage_split(char *line, char *fields[], int count)
{
    static char empty[] = "";
    int found = 0;
    char *start = line;

    while (found < count) {
        char *comma = found < count - 1 ? strchr(start, ',') : NULL;

        fields[found++] = start;
        if (comma == NULL) {
            break;
        }
        *comma = '\0';
        start = comma + 1;
    }
    for (int i = found; i < count; i++) {
        fields[i] = empty;
    }
    return found;
}

FILE *storage_open_append(const char *path, const char *header)
{
    FILE *file = fopen(path, "a+");

    if (file == NULL) {
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    if (header != NULL && ftell(file) == 0) {
        fprintf(file, "%s\n", header);
    }
    return file;
}

int storage_replace(const char *temp_path, const char *path)
{
    /* rename() on Windows cannot overwrite, so remove the old file first. */
    if (remove(path) != 0) {
        return 0;
    }
    return rename(temp_path, path) == 0;
}
