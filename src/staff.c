#include "staff.h"

#include <stdio.h>
#include <string.h>

#include "storage.h"
#include "ui.h"

#define NAME_SIZE 100
#define HEADER "First Name,Last Name,User ID"

typedef struct {
    const char *file;
    const char *person; /* used in prompts */
    const char *added;  /* used in the confirmation */
    const char *title;
    const char *none;
} StaffKind;

static StaffKind kind_of(Role role)
{
    if (role == ROLE_MEDICAL) {
        return (StaffKind){"doctors.csv", "doctor", "Doctor", "Doctors", "No doctors found."};
    }
    return (StaffKind){"staff.csv", "staff", "Staff member", "Staff Members",
                       "No staff members found."};
}

/* User IDs become part of file names, so restrict what they may contain. */
static int is_valid_user_id(const char *id)
{
    return id[0] != '\0' && strpbrk(id, " ,/\\:*?\"<>|") == NULL;
}

void staff_add(Role role)
{
    StaffKind kind = kind_of(role);
    char first[NAME_SIZE], last[NAME_SIZE], id[USERNAME_SIZE], password[PASSWORD_SIZE];
    char prompt[64];
    FILE *file;

    snprintf(prompt, sizeof prompt, "Enter %s's first name: ", kind.person);
    ui_read_field(prompt, first, sizeof first);
    snprintf(prompt, sizeof prompt, "Enter %s's last name: ", kind.person);
    ui_read_field(prompt, last, sizeof last);
    snprintf(prompt, sizeof prompt, "Enter %s's user ID: ", kind.person);
    ui_read_line(prompt, id, sizeof id);
    snprintf(prompt, sizeof prompt, "Enter %s's password: ", kind.person);
    ui_read_password(prompt, password, sizeof password);

    if (first[0] == '\0' || last[0] == '\0' || !is_valid_user_id(id) || password[0] == '\0') {
        printf("All fields are required, and the user ID cannot contain spaces or "
               ", / \\ : * ? \" < > |\n");
        return;
    }

    if (!auth_add_account(role, id, password)) {
        printf("Error creating file.\n");
        return;
    }
    file = storage_open_append(kind.file, HEADER);
    if (file == NULL) {
        printf("Error creating file.\n");
        return;
    }
    fprintf(file, "%s,%s,%s\n", first, last, id);
    fclose(file);

    printf("%s %s %s added successfully with user ID %s.\n", kind.added, first, last, id);
}

void staff_list(Role role)
{
    StaffKind kind = kind_of(role);
    char line[MAX_LINE];
    int count = 0;
    FILE *file = fopen(kind.file, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n\n\t\t\t\t%s:\n\n\n", kind.title);
    printf("\t\t%-30s%-30s%s\n", "First Name", "Last Name", "User ID");
    printf("------------------------------------------------------------------------------------\n");

    while (storage_read_line(file, line, sizeof line)) {
        char *fields[3];

        /* Files written by earlier versions have no header, so match it by text. */
        if (line[0] == '\0' || strcmp(line, HEADER) == 0) {
            continue;
        }
        storage_split(line, fields, 3);
        printf("\t\t%-30s%-30s%s\n", fields[0], fields[1], fields[2]);
        count++;
    }
    fclose(file);

    if (count == 0) {
        printf("%s\n", kind.none);
    }
}
