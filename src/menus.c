#include "menus.h"

#include <stdio.h>
#include <string.h>

#include "ambulance.h"
#include "appointments.h"
#include "billing.h"
#include "notes.h"
#include "patients.h"
#include "staff.h"
#include "ui.h"

/* Prints a menu and returns a choice that is one of `valid`. */
static char ask_menu(const char *title, const char *const items[], int count,
                     const char *valid)
{
    printf("\n\n\n\t\t\t\t\t\t%s\n\n\n", title);
    for (int i = 0; i < count; i++) {
        printf("\t\t\t%s\n", items[i]);
    }
    printf("\n");

    for (;;) {
        char choice = ui_read_choice("\t\t\tEnter option: ");

        if (choice != '\0' && strchr(valid, choice) != NULL) {
            ui_clear();
            return choice;
        }
        printf("Invalid choice. Please enter one of the numbers shown.\n");
    }
}

#define ASK(title, items, valid) \
    ask_menu(title, items, (int)(sizeof items / sizeof items[0]), valid)

/* Lets the user read the result of an action before the menu returns. */
static void finish_action(void)
{
    ui_pause();
    ui_clear();
}

static void admin_menu(const Session *session)
{
    static const char *const items[] = {
        "1. Change Password",         "2. Add Doctor",
        "3. Add Staff",               "4. Add Ambulance Services",
        "5. Edit Ambulance Services", "6. View Doctor list",
        "7. View Staff list",         "8. View Ambulance list",
        "9. Return to Main Menu",
    };

    for (;;) {
        switch (ASK("Welcome to Admin", items, "123456789")) {
        case '1': auth_change_password(session); break;
        case '2': staff_add(ROLE_MEDICAL); break;
        case '3': staff_add(ROLE_SUPPORT); break;
        case '4': ambulance_add(); break;
        case '5': ambulance_delete(); break;
        case '6': staff_list(ROLE_MEDICAL); break;
        case '7': staff_list(ROLE_SUPPORT); break;
        case '8': ambulance_list(); break;
        default: return;
        }
        finish_action();
    }
}

static void medical_menu(const Session *session)
{
    static const char *const items[] = {
        "1. Change password",    "2. Add Patient",
        "3. View Patient list",  "4. View Scheduled Appointments",
        "5. Search Patient",     "6. Add Patient notes",
        "7. Return to Main Menu",
    };

    for (;;) {
        switch (ASK("Welcome to Medical Staff Menu", items, "1234567")) {
        case '1': auth_change_password(session); break;
        case '2': patients_add(session->username); break;
        case '3':
            printf("View patients sorted by:\n1. Name\n2. Date\n");
            patients_list(session->username,
                          (PatientSort)ui_read_int("Enter your choice: ", SORT_BY_NAME,
                                                   SORT_BY_DATE));
            break;
        case '4': appointments_list(session->username); break;
        case '5': patients_search(session->username); break;
        case '6': notes_create_prescription(); break;
        default: return;
        }
        finish_action();
    }
}

/* Asks which doctor, then runs an appointment action for them. */
static void for_doctor(void (*action)(const char *doctor))
{
    char doctor[USERNAME_SIZE];

    ui_read_line("Enter doctor's username: ", doctor, sizeof doctor);
    if (doctor[0] == '\0' || strpbrk(doctor, "/\\:") != NULL) {
        printf("Invalid username.\n");
        return;
    }
    action(doctor);
}

static void support_menu(const Session *session)
{
    static const char *const items[] = {
        "1. Change password",         "2. View Ambulance list",
        "3. Book and Unbook Ambulance services",
        "4. View and book lab tests", "5. Calculate cabin bill",
        "6. Book appointment",        "7. View appointment",
        "8. Clear appointment",       "9. View billing history",
        "0. Return to Main Menu",
    };

    for (;;) {
        switch (ASK("Welcome to Support Staff Menu", items, "1234567890")) {
        case '1': auth_change_password(session); break;
        case '2': ambulance_list(); break;
        case '3': ambulance_booking_menu(); break;
        case '4': billing_lab_menu(); continue; /* has its own exit */
        case '5': billing_cabin_menu(); continue;
        case '6': for_doctor(appointments_add); break;
        case '7': for_doctor(appointments_list); break;
        case '8': for_doctor(appointments_clear_today); break;
        case '9': billing_history_menu(); continue;
        default: return;
        }
        finish_action();
    }
}

void menu_run(const Session *session)
{
    switch (session->role) {
    case ROLE_ADMIN: admin_menu(session); break;
    case ROLE_MEDICAL: medical_menu(session); break;
    case ROLE_SUPPORT: support_menu(session); break;
    }
}
