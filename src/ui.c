#include "ui.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

void ui_init(void)
{
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SMALL_RECT window = {0, 0, 1280, 840};

    SetConsoleWindowInfo(console, TRUE, &window);
    system("color F0");
#endif
    printf("\033[30;47m"); /* black text on a white background */
}

void ui_clear(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

/* Reads one line without its newline. Exits cleanly if input has ended. */
static void read_raw_line(char *buffer, size_t size)
{
    size_t length = 0;
    int c;

    fflush(stdout);
    while ((c = getchar()) != EOF && c != '\n') {
        if (length + 1 < size) {
            buffer[length++] = (char)c;
        }
    }
    buffer[length] = '\0';

    if (c == EOF && length == 0) {
        printf("\n");
        exit(EXIT_SUCCESS);
    }
}

void ui_pause(void)
{
    char ignored[2];

    printf("\n\t\t\tPress Enter to continue...");
    read_raw_line(ignored, sizeof ignored);
}

void ui_read_line(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);
    read_raw_line(buffer, size);
}

void ui_read_field(const char *prompt, char *buffer, size_t size)
{
    ui_read_line(prompt, buffer, size);
    for (char *p = buffer; *p != '\0'; p++) {
        if (*p == ',' || *p == '\r') {
            *p = ' ';
        }
    }
}

int ui_read_int(const char *prompt, int min, int max)
{
    char line[32];

    for (;;) {
        char *end;
        long value;

        ui_read_line(prompt, line, sizeof line);
        errno = 0;
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (errno == 0 && end != line && *end == '\0' && value >= min && value <= max) {
            return (int)value;
        }
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

char ui_read_choice(const char *prompt)
{
    char line[32];
    const char *p = line;

    ui_read_line(prompt, line, sizeof line);
    while (isspace((unsigned char)*p)) {
        p++;
    }
    return *p;
}

#ifdef _WIN32
static void read_masked(char *buffer, size_t size)
{
    size_t length = 0;

    for (;;) {
        int c = _getch();

        if (c == '\r' || c == '\n') {
            break;
        }
        if (c == 0 || c == 0xE0) { /* arrow and function keys send two codes */
            _getch();
        } else if (c == '\b') {
            if (length > 0) {
                length--;
                printf("\b \b");
            }
        } else if (length + 1 < size) {
            buffer[length++] = (char)c;
            printf("*");
        }
    }
    buffer[length] = '\0';
    printf("\n");
}
#else
static void read_masked(char *buffer, size_t size)
{
    struct termios original;
    int is_terminal = tcgetattr(STDIN_FILENO, &original) == 0;

    if (is_terminal) {
        struct termios silent = original;

        silent.c_lflag &= ~(tcflag_t)ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &silent);
    }
    read_raw_line(buffer, size);
    if (is_terminal) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
    printf("\n");
}
#endif

void ui_read_password(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);
    fflush(stdout);
    read_masked(buffer, size);
}
