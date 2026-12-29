#include "appointments.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "storage.h"
#include "ui.h"

#define HEADER "Patient Name,Contact,Date,Time,Description"

static void appointment_path(const char *doctor, char *path, size_t size)
{
    snprintf(path, size, "%s_appointments.csv", doctor);
}

void appointments_add(const char *doctor)
{
    char name[50], contact[20], date[20], time_of_day[10], description[100];
    char path[64];
    FILE *file;

    ui_read_field("Enter patient name: ", name, sizeof name);
    ui_read_field("Enter contact information: ", contact, sizeof contact);
    ui_read_field("Enter appointment date (YYYY/MM/DD): ", date, sizeof date);
    ui_read_field("Enter appointment time (HH:MM): ", time_of_day, sizeof time_of_day);
    ui_read_field("Enter appointment description: ", description, sizeof description);

    appointment_path(doctor, path, sizeof path);
    file = storage_open_append(path, HEADER);
    if (file == NULL) {
        printf("Error creating file.\n");
        return;
    }
    fprintf(file, "%s,%s,%s,%s,%s\n", name, contact, date, time_of_day, description);
    fclose(file);
    printf("Appointment added successfully.\n");
}

void appointments_list(const char *doctor)
{
    char path[64];
    char line[MAX_LINE];
    FILE *file;

    appointment_path(doctor, path, sizeof path);
    file = fopen(path, "r");
    if (file == NULL) {
        printf("No appointments found for %s.\n", doctor);
        return;
    }

    printf("Current Appointments:\n\n");
    printf("\t%-30s%-22s%-15s%-15s%s\n", "Patient Name", "Contact", "Date", "Time",
           "Description");
    printf("-------------------------------------------------------------------------------"
           "------------------------------------\n");
    while (storage_read_line(file, line, sizeof line)) {
        char *f[5];

        if (line[0] == '\0' || strcmp(line, HEADER) == 0) {
            continue;
        }
        storage_split(line, f, 5);
        printf("\t%-30s%-22s%-15s%-15s%s\n", f[0], f[1], f[2], f[3], f[4]);
    }
    fclose(file);
}

static int is_dated(const char *line, const char *date)
{
    char copy[MAX_LINE];
    char *fields[5];
    char *value;

    snprintf(copy, sizeof copy, "%s", line);
    storage_split(copy, fields, 5);

    value = fields[2];
    while (isspace((unsigned char)*value)) {
        value++;
    }
    value[strcspn(value, " \t")] = '\0';
    return strcmp(value, date) == 0;
}

void appointments_clear_today(const char *doctor)
{
    char path[64], temp_path[72];
    char line[MAX_LINE];
    char today[11];
    time_t now = time(NULL);
    int removed = 0;
    FILE *source, *target;

    strftime(today, sizeof today, "%Y/%m/%d", localtime(&now));
    appointment_path(doctor, path, sizeof path);
    snprintf(temp_path, sizeof temp_path, "%s.tmp", path);

    source = fopen(path, "r");
    if (source == NULL) {
        printf("No appointments found for %s.\n", doctor);
        return;
    }
    target = fopen(temp_path, "w");
    if (target == NULL) {
        printf("Error creating temporary file.\n");
        fclose(source);
        return;
    }

    while (storage_read_line(source, line, sizeof line)) {
        if (is_dated(line, today)) {
            removed++;
        } else {
            fprintf(target, "%s\n", line);
        }
    }
    fclose(source);

    if (fclose(target) != 0) {
        printf("Error writing temporary file.\n");
        remove(temp_path);
    } else if (removed == 0) {
        remove(temp_path);
        printf("No appointments for today found in %s.\n", path);
    } else if (storage_replace(temp_path, path)) {
        printf("Appointments removed from %s\n", path);
    } else {
        printf("Error updating %s.\n", path);
    }
}
