/* MedFiles: a console application for small healthcare centres. */
#include <stdio.h>

#include "auth.h"
#include "menus.h"
#include "ui.h"

int main(void)
{
    ui_init();

    for (;;) {
        Session session;
        Role role;
        char choice;

        printf("\n\n\n\t\t\t\t\t\tWelcome to Medfiles\n\n\n");
        printf("\t\t\t Choose Login mode:\n\n");
        printf("\t\t\t1. Admin\n");
        printf("\t\t\t2. Medical staff\n");
        printf("\t\t\t3. Support staff\n");
        printf("\t\t\t4. Exit\n\n");
        choice = ui_read_choice("\t\t\tEnter your choice number: ");
        ui_clear();

        switch (choice) {
        case '1': role = ROLE_ADMIN; break;
        case '2': role = ROLE_MEDICAL; break;
        case '3': role = ROLE_SUPPORT; break;
        case '4':
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        if (auth_login(role, &session)) {
            ui_pause();
            ui_clear();
            menu_run(&session);
        } else {
            ui_pause();
        }
        ui_clear();
    }
}
