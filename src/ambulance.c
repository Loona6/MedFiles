#include "ambulance.h"

#include <stdio.h>
#include <string.h>

#include "storage.h"
#include "ui.h"

#define AMBULANCE_FILE "ambulance_services.csv"
#define TEMP_FILE AMBULANCE_FILE ".tmp"
#define MAX_AMBULANCES 100
#define BOOKED "Booked"
#define UNBOOKED "Unbooked"

typedef struct {
    char number[50];
    char contact[20];
    char status[10];
} Ambulance;

/* Returns the number of ambulances read, or -1 if the file cannot be opened. */
static int load_ambulances(Ambulance list[], int capacity)
{
    char line[MAX_LINE];
    int count = 0;
    FILE *file = fopen(AMBULANCE_FILE, "r");

    if (file == NULL) {
        return -1;
    }
    while (count < capacity && storage_read_line(file, line, sizeof line)) {
        char *fields[3];

        if (storage_split(line, fields, 3) < 3) {
            continue;
        }
        snprintf(list[count].number, sizeof list[count].number, "%.49s", fields[0]);
        snprintf(list[count].contact, sizeof list[count].contact, "%.19s", fields[1]);
        snprintf(list[count].status, sizeof list[count].status, "%.9s", fields[2]);
        count++;
    }
    fclose(file);
    return count;
}

static int save_ambulances(const Ambulance list[], int count)
{
    FILE *file = fopen(TEMP_FILE, "w");

    if (file == NULL) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s\n", list[i].number, list[i].contact, list[i].status);
    }
    if (fclose(file) != 0) {
        remove(TEMP_FILE);
        return 0;
    }
    return storage_replace(TEMP_FILE, AMBULANCE_FILE);
}

void ambulance_add(void)
{
    Ambulance a;
    FILE *file;

    printf("Enter ambulance details:\n");
    ui_read_field("Enter ambulance number for Ambulance: ", a.number, sizeof a.number);
    ui_read_field("Enter contact number for Ambulance: ", a.contact, sizeof a.contact);
    if (a.number[0] == '\0' || a.contact[0] == '\0') {
        printf("Both the number and the contact are required.\n");
        return;
    }

    file = storage_open_append(AMBULANCE_FILE, NULL);
    if (file == NULL) {
        printf("Error creating file.\n");
        return;
    }
    fprintf(file, "%s,%s,%s\n", a.number, a.contact, UNBOOKED);
    fclose(file);
    printf("Ambulance services added successfully.\n");
}

void ambulance_delete(void)
{
    char id[50];
    Ambulance list[MAX_AMBULANCES + 1];
    int count, kept = 0;

    ui_read_field("Enter the ambulance ID to delete: ", id, sizeof id);
    count = load_ambulances(list, MAX_AMBULANCES + 1);
    if (count < 0) {
        printf("Error opening file for reading.\n");
        return;
    }
    if (count > MAX_AMBULANCES) {
        printf("Too many ambulances to edit safely.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].number, id) != 0) {
            list[kept++] = list[i];
        }
    }
    if (kept == count) {
        printf("Ambulance with ID %s not found.\n", id);
    } else if (save_ambulances(list, kept)) {
        printf("Ambulance with ID %s deleted successfully.\n", id);
    } else {
        printf("Error updating the ambulance file.\n");
    }
}

void ambulance_list(void)
{
    Ambulance list[MAX_AMBULANCES];
    int count = load_ambulances(list, MAX_AMBULANCES);

    if (count < 0) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n\n\t\t\t\tAmbulance Services:\n\n\n\n");
    printf("\t%-30s%-30s%-30s\n", "ID", "Contact", "Status");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("\t%-30s%-30s%-30s\n", list[i].number, list[i].contact, list[i].status);
    }
    if (count == 0) {
        printf("No ambulance services found.\n");
    }
}

/* Moves one ambulance from status `from` to status `to`. */
static void change_status(const char *from, const char *to, const char *verb,
                          const char *done)
{
    Ambulance list[MAX_AMBULANCES + 1];
    int count = load_ambulances(list, MAX_AMBULANCES + 1);
    int matches = 0, choice;
    char prompt[80];

    if (count < 0) {
        printf("Error opening file.\n");
        return;
    }
    if (count > MAX_AMBULANCES) {
        printf("Too many ambulances to edit safely.\n");
        return;
    }

    printf("%s Ambulances:\n", from);
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].status, from) == 0) {
            printf("%d. %s\n", i + 1, list[i].number);
            matches++;
        }
    }
    if (matches == 0) {
        printf("No %s ambulances available.\n", strcmp(from, BOOKED) == 0 ? "booked" : "unbooked");
        return;
    }

    snprintf(prompt, sizeof prompt, "Enter the number of the ambulance you want to %s: ", verb);
    choice = ui_read_int(prompt, 1, count);
    if (strcmp(list[choice - 1].status, from) != 0) {
        printf("Invalid choice.\n");
        return;
    }

    snprintf(list[choice - 1].status, sizeof list[choice - 1].status, "%s", to);
    if (save_ambulances(list, count)) {
        printf("Ambulance %s successfully.\n", done);
    } else {
        printf("Error updating the ambulance file.\n");
    }
}

void ambulance_booking_menu(void)
{
    char choice;

    printf("\n\n\t\t\tAmbulance services:\n\n");
    printf("\t\t\t1.Book Ambulance\n");
    printf("\t\t\t2.Unbook Ambulance\n\n");

    while ((choice = ui_read_choice("\t\t\tEnter option: ")) != '1' && choice != '2') {
        printf("\t\t\tInvalid mode choice.\n");
    }
    ui_clear();

    if (choice == '1') {
        change_status(UNBOOKED, BOOKED, "book", "booked");
    } else {
        change_status(BOOKED, UNBOOKED, "unbook", "unbooked");
    }
}
