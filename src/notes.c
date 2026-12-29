#include "notes.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

#include "pdfgen.h"
#include "ui.h"

#define PATIENTS_DIR "Patients" /* relative to the working directory */
#define NOTE_SIZE 1024
#define LINE_WIDTH 80 /* characters per line in the PDF */
#define MARGIN 50
#define TOP 800
#define LINE_STEP 20

static const char *const SECTIONS[] = {
    "Patient Problem", "Past Medical History", "Drug History", "Allergy Issues",
    "On Examination",  "Prognosis",            "Advice",
};
#define SECTION_COUNT ((int)(sizeof SECTIONS / sizeof SECTIONS[0]))

/* Returns 0 if the directory exists or was created. */
static int ensure_directory(const char *path)
{
#ifdef _WIN32
    int result = _mkdir(path);
#else
    int result = mkdir(path, 0777);
#endif
    return result == 0 || errno == EEXIST ? 0 : -1;
}

/* Writes one line, starting a new page when the current one is full. */
static void add_line(struct pdf_doc *pdf, const char *text, int *y)
{
    if (*y < MARGIN) {
        pdf_append_page(pdf);
        *y = TOP;
    }
    pdf_add_text(pdf, NULL, text, 12, MARGIN, (float)*y, PDF_BLACK);
    *y -= LINE_STEP;
}

static void add_wrapped_text(struct pdf_doc *pdf, const char *text, int *y)
{
    char line[LINE_WIDTH + 1];

    while (strlen(text) > LINE_WIDTH) {
        char *space;
        size_t used = LINE_WIDTH;

        snprintf(line, sizeof line, "%.*s", LINE_WIDTH, text);
        space = strrchr(line, ' ');
        if (space != NULL && space != line) {
            *space = '\0';
            used = (size_t)(space - line) + 1;
        }
        add_line(pdf, line, y);
        text += used;
    }
    add_line(pdf, text, y);
}

static int save_prescription(const char *path, char notes[SECTION_COUNT][NOTE_SIZE])
{
    struct pdf_info info = {
        .creator = "Clinical Info System",
        .producer = "Clinical Info System",
        .title = "Clinical Information",
        .author = "Doctor",
        .subject = "Clinical Data",
        .date = "Today",
    };
    struct pdf_doc *pdf = pdf_create(PDF_A4_WIDTH, PDF_A4_HEIGHT, &info);
    int y = TOP;
    int result;

    if (pdf == NULL) {
        return -1;
    }
    pdf_append_page(pdf);
    pdf_set_font(pdf, "Times-Roman");

    pdf_add_text(pdf, NULL, "Prescription", 16, PDF_A4_WIDTH / 2 - 50, (float)y, PDF_BLACK);
    y -= 50;
    add_line(pdf, "Clinical Information:", &y);

    for (int i = 0; i < SECTION_COUNT; i++) {
        char heading[64];

        snprintf(heading, sizeof heading, "%s:", SECTIONS[i]);
        add_line(pdf, heading, &y);
        add_wrapped_text(pdf, notes[i], &y);
        y -= LINE_STEP; /* gap between sections */
    }

    result = pdf_save(pdf, path);
    pdf_destroy(pdf);
    return result < 0 ? -1 : 0;
}

void notes_create_prescription(void)
{
    char id[64], date[9];
    char directory[128], path[256];
    char notes[SECTION_COUNT][NOTE_SIZE];
    time_t now = time(NULL);

    ui_read_line("Enter patient ID: ", id, sizeof id);
    if (id[0] == '\0' || id[0] == '.' || strpbrk(id, "/\\:*?\"<>|") != NULL) {
        printf("Invalid patient ID.\n");
        return;
    }

    snprintf(directory, sizeof directory, "%s/%s", PATIENTS_DIR, id);
    if (ensure_directory(PATIENTS_DIR) != 0 || ensure_directory(directory) != 0) {
        fprintf(stderr, "Error: Failed to create directory %s.\n", directory);
        return;
    }

    strftime(date, sizeof date, "%Y%m%d", localtime(&now));
    snprintf(path, sizeof path, "%s/%s_%s.pdf", directory, id, date);

    for (int i = 0; i < SECTION_COUNT; i++) {
        char prompt[64];

        snprintf(prompt, sizeof prompt, "%s: ", SECTIONS[i]);
        ui_read_line(prompt, notes[i], NOTE_SIZE);
    }

    if (save_prescription(path, notes) == 0) {
        printf("PDF file generated successfully: %s\n", path);
    } else {
        fprintf(stderr, "Error: Failed to create PDF file %s.\n", path);
    }
}
