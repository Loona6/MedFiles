#include "billing.h"

#include <stdio.h>

#include "storage.h"
#include "ui.h"

#define LAB_BILL_FILE "bill.txt"
#define CABIN_BILL_FILE "cabin_bill.txt"
#define MAX_DAYS 10000

typedef struct {
    const char *name;
    const char *bill_name;
    int price; /* taka */
} LabTest;

static const LabTest LAB_TESTS[] = {
    {"Blood Test", "Blood Test(s)", 500},
    {"X-Ray", "X-Ray(s)", 1000},
    {"MRI", "MRI(s)", 3000},
    {"Ultrasound", "Ultrasound(s)", 2000},
    {"CT Scan", "CT Scan(s)", 3000},
};
#define LAB_TEST_COUNT ((int)(sizeof LAB_TESTS / sizeof LAB_TESTS[0]))

typedef struct {
    const char *name;
    int daily_rate; /* taka */
} Cabin;

static const Cabin CABINS[] = {
    {"VIP Cabin", 5000},
    {"General Ward", 500},
    {"Normal Cabin", 1500},
};
#define CABIN_COUNT ((int)(sizeof CABINS / sizeof CABINS[0]))

static void print_tests(const int booked[], int show_booked)
{
    for (int i = 0; i < LAB_TEST_COUNT; i++) {
        if (booked[i] == show_booked) {
            printf("\n\t%d. %-12s%6d tk\n", i + 1, LAB_TESTS[i].name, LAB_TESTS[i].price);
        }
    }
}

/* Books (target = 1) or cancels (target = 0) tests until the user picks 6. */
static void set_bookings(int booked[], int target)
{
    for (;;) {
        char choice = ui_read_choice("\nEnter your choice: ");
        int i = choice - '1';

        if (choice == '6') {
            return;
        }
        if (i < 0 || i >= LAB_TEST_COUNT) {
            printf("Invalid choice, please select a valid option.\n");
        } else if (booked[i] == target) {
            printf("%s is %s.\n", LAB_TESTS[i].name, target ? "already booked" : "not booked");
        } else {
            booked[i] = target;
            printf("%s %s.\n", LAB_TESTS[i].name, target ? "booked" : "cancelled");
        }
    }
}

static void create_lab_bill(const int booked[])
{
    char name[100], contact[20];
    int total = 0;
    FILE *file;

    ui_read_line("\n\tEnter the patient's first name: ", name, sizeof name);
    ui_read_line("\n\tEnter the patient's contact number: ", contact, sizeof contact);

    file = fopen(LAB_BILL_FILE, "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(file, "\n\nPatient's name: %s\n", name);
    fprintf(file, "Patient's contact number: %s\n", contact);
    for (int i = 0; i < LAB_TEST_COUNT; i++) {
        if (booked[i]) {
            fprintf(file, "%s: 1 x %d = %d taka\n", LAB_TESTS[i].bill_name,
                    LAB_TESTS[i].price, LAB_TESTS[i].price);
            total += LAB_TESTS[i].price;
        }
    }
    fprintf(file, "Total Bill: %d taka\n", total);
    fclose(file);

    printf("\n\n\t\t\tTotal bill: %d taka\n", total);
    printf("\n\t\t\tBill has been saved to %s\n", LAB_BILL_FILE);
}

void billing_lab_menu(void)
{
    int booked[LAB_TEST_COUNT] = {0};

    for (;;) {
        char choice;

        printf("\n\n\n\t\t\t\t1. View Available Lab Tests\n");
        printf("\t\t\t\t2. Book Tests\n");
        printf("\t\t\t\t3. Cancel Booking\n");
        printf("\t\t\t\t4. Calculate Total Bill\n");
        printf("\t\t\t\t5. Exit\n\n");
        choice = ui_read_choice("\t\t\t\tEnter your choice: ");
        ui_clear();

        switch (choice) {
        case '1':
            printf("\n\tAvailable Lab Tests:\n");
            print_tests(booked, 0);
            ui_pause();
            break;
        case '2':
            printf("\nPlease select the tests you want to book:\n");
            print_tests(booked, 0);
            printf("\n\t6. Finish Booking\n");
            set_bookings(booked, 1);
            break;
        case '3':
            printf("\nPlease select the tests you want to cancel:\n");
            print_tests(booked, 1);
            printf("\n\t6. Finish Cancellation\n");
            set_bookings(booked, 0);
            break;
        case '4':
            create_lab_bill(booked);
            ui_pause();
            break;
        case '5':
            return;
        default:
            printf("Invalid choice. Please enter a number between 1 and 5.\n");
            continue;
        }
        ui_clear();
    }
}

static void create_cabin_bill(const Cabin *cabin, int days)
{
    char name[100], contact[20];
    int total = days * cabin->daily_rate;
    FILE *file;

    ui_read_line("\n\t\t\tEnter the patient's name: ", name, sizeof name);
    ui_read_line("\t\t\tEnter the patient's contact number: ", contact, sizeof contact);

    file = fopen(CABIN_BILL_FILE, "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(file, "\n\n\t\tPatient's name: %s\n", name);
    fprintf(file, "\t\tPatient's contact number: %s\n", contact);
    if (days > 0) {
        fprintf(file, "\t\t%s: %d days x %d = %d taka\n", cabin->name, days,
                cabin->daily_rate, total);
    }
    fprintf(file, "\t\tTotal Bill: %d taka\n\n", total);
    fclose(file);

    printf("\n\t\t\tTotal bill: %d taka\n", total);
    printf("\t\t\tBill has been saved to %s\n", CABIN_BILL_FILE);
}

void billing_cabin_menu(void)
{
    for (;;) {
        char prompt[80];
        int choice;

        printf("\n");
        for (int i = 0; i < CABIN_COUNT; i++) {
            printf("\n\t\t%d. Calculate Total Bill for %s (%d tk/day)", i + 1,
                   CABINS[i].name, CABINS[i].daily_rate);
        }
        printf("\n\t\t%d. Exit\n", CABIN_COUNT + 1);
        choice = ui_read_int("\n\t\tEnter your choice: ", 1, CABIN_COUNT + 1);
        ui_clear();

        if (choice == CABIN_COUNT + 1) {
            return;
        }
        snprintf(prompt, sizeof prompt, "\n\t\t\tEnter the number of days for %s: ",
                 CABINS[choice - 1].name);
        create_cabin_bill(&CABINS[choice - 1], ui_read_int(prompt, 0, MAX_DAYS));
        ui_pause();
        ui_clear();
    }
}

static void show_history(const char *path, const char *title)
{
    char line[MAX_LINE];
    FILE *file = fopen(path, "r");

    printf("\n\t\t\t%s:\n\n", title);
    if (file == NULL) {
        printf("\t\tNo bills yet.\n");
        return;
    }
    while (storage_read_line(file, line, sizeof line)) {
        printf("\t\t%s\n", line);
    }
    fclose(file);
}

void billing_history_menu(void)
{
    for (;;) {
        int choice;

        printf("\n\t\t\t1. View Lab Test Billing History\n");
        printf("\t\t\t2. View Cabin Billing History\n");
        printf("\t\t\t3. Back to Main Menu\n");
        choice = ui_read_int("\n\t\t\tEnter your choice: ", 1, 3);
        ui_clear();

        if (choice == 3) {
            return;
        }
        if (choice == 1) {
            show_history(LAB_BILL_FILE, "Lab Test Billing History");
        } else {
            show_history(CABIN_BILL_FILE, "Cabin Billing History");
        }
        ui_pause();
        ui_clear();
    }
}
