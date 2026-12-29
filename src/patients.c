#include "patients.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "storage.h"
#include "ui.h"

#define HEADER "Name,Age,Gender,Contact,Date"

typedef struct {
    char name[50];
    char age[4];
    char gender[16];
    char contact[20];
    char date[11]; /* DD/MM/YYYY */
    int position;  /* order in the file, used to keep sorting stable */
} Patient;

static void patient_path(const char *doctor, char *path, size_t size)
{
    snprintf(path, size, "%s_patient.csv", doctor);
}

/* Loads every patient of doctor. The caller frees *patients. */
static int load_patients(const char *doctor, Patient **patients)
{
    char path[64];
    char line[MAX_LINE];
    int count = 0, capacity = 0;
    FILE *file;

    *patients = NULL;
    patient_path(doctor, path, sizeof path);
    file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    while (storage_read_line(file, line, sizeof line)) {
        char *fields[5];
        Patient *p;

        if (line[0] == '\0' || strcmp(line, HEADER) == 0) {
            continue;
        }
        if (count == capacity) {
            Patient *grown;

            capacity = capacity == 0 ? 32 : capacity * 2;
            grown = realloc(*patients, (size_t)capacity * sizeof *grown);
            if (grown == NULL) {
                fprintf(stderr, "Out of memory; the list is incomplete.\n");
                break;
            }
            *patients = grown;
        }

        storage_split(line, fields, 5);
        p = &(*patients)[count];
        snprintf(p->name, sizeof p->name, "%.*s", (int)sizeof p->name - 1, fields[0]);
        snprintf(p->age, sizeof p->age, "%.*s", (int)sizeof p->age - 1, fields[1]);
        snprintf(p->gender, sizeof p->gender, "%.*s", (int)sizeof p->gender - 1, fields[2]);
        snprintf(p->contact, sizeof p->contact, "%.*s", (int)sizeof p->contact - 1, fields[3]);
        snprintf(p->date, sizeof p->date, "%.*s", (int)sizeof p->date - 1, fields[4]);
        p->position = count++;
    }
    fclose(file);
    return count;
}

static int compare_by_name(const void *a, const void *b)
{
    const Patient *left = a, *right = b;
    const unsigned char *x = (const unsigned char *)left->name;
    const unsigned char *y = (const unsigned char *)right->name;

    while (*x != '\0' && tolower(*x) == tolower(*y)) {
        x++;
        y++;
    }
    if (tolower(*x) != tolower(*y)) {
        return tolower(*x) - tolower(*y);
    }
    return left->position - right->position;
}

/* Turns DD/MM/YYYY into YYYYMMDD so that dates compare as numbers. */
static long date_key(const char *date)
{
    int day, month, year;

    if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
        return 0;
    }
    return year * 10000L + month * 100L + day;
}

static int compare_by_date(const void *a, const void *b)
{
    const Patient *left = a, *right = b;
    long x = date_key(left->date), y = date_key(right->date);

    if (x != y) {
        return x < y ? -1 : 1;
    }
    return left->position - right->position;
}

static void print_header(void)
{
    printf("%-50s%-12s%-20s%-30s%-12s\n", "Name", "Age", "Gender", "Contact", "Date");
    printf("-----------------------------------------------------------------------------"
           "------------------------------------------------\n");
}

static void print_patient(const Patient *p)
{
    printf("%-50s%-12s%-20s%-30s%-12s\n", p->name, p->age, p->gender, p->contact, p->date);
}

void patients_add(const char *doctor)
{
    Patient p = {0};
    char path[64];
    time_t now = time(NULL);
    FILE *file;

    strftime(p.date, sizeof p.date, "%d/%m/%Y", localtime(&now));

    printf("Enter patient details:\n");
    ui_read_field("Enter patient name: ", p.name, sizeof p.name);
    ui_read_field("Enter patient age: ", p.age, sizeof p.age);
    ui_read_field("Enter patient gender: ", p.gender, sizeof p.gender);
    ui_read_field("Enter patient contact: ", p.contact, sizeof p.contact);

    if (p.name[0] == '\0') {
        printf("Patient name is required.\n");
        return;
    }

    patient_path(doctor, path, sizeof path);
    file = storage_open_append(path, HEADER);
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(file, "%s,%s,%s,%s,%s\n", p.name, p.age, p.gender, p.contact, p.date);
    fclose(file);
    printf("Patient added successfully.\n");
}

void patients_list(const char *doctor, PatientSort order)
{
    Patient *patients;
    int count = load_patients(doctor, &patients);

    if (count == 0) {
        printf("No patient data found.\n");
    } else {
        qsort(patients, (size_t)count, sizeof *patients,
              order == SORT_BY_NAME ? compare_by_name : compare_by_date);
        printf("Patient Records:\n");
        print_header();
        for (int i = 0; i < count; i++) {
            print_patient(&patients[i]);
        }
    }
    free(patients);
}

void patients_search(const char *doctor)
{
    char contact[20];
    Patient *patients;
    int count, found = 0;

    ui_read_field("Enter patient contact to search: ", contact, sizeof contact);
    count = load_patients(doctor, &patients);

    for (int i = 0; i < count && !found; i++) {
        if (strcmp(patients[i].contact, contact) == 0) {
            printf("Patient Record Found:\n");
            print_header();
            print_patient(&patients[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("Patient not found.\n");
    }
    free(patients);
}
