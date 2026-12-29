#include "auth.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "sha256.h"
#include "storage.h"
#include "ui.h"

#define HASH_SIZE (2 * SHA256_BLOCK_SIZE + 1)

static const char *const CREDENTIAL_FILES[] = {
    [ROLE_ADMIN] = "Admin_credentials.txt",
    [ROLE_MEDICAL] = "Medical_credentials.txt",
    [ROLE_SUPPORT] = "Support_credentials.txt",
};

static void hash_password(const char *password, char hex[HASH_SIZE])
{
    SHA256_CTX ctx;
    uint8_t digest[SHA256_BLOCK_SIZE];

    sha256_init(&ctx);
    sha256_update(&ctx, (const uint8_t *)password, strlen(password));
    sha256_final(&ctx, digest);

    for (int i = 0; i < SHA256_BLOCK_SIZE; i++) {
        snprintf(hex + 2 * i, 3, "%02x", digest[i]);
    }
}

static int credentials_match(Role role, const char *username, const char *password)
{
    char expected[HASH_SIZE];
    char line[MAX_LINE];
    int matched = 0;
    FILE *file = fopen(CREDENTIAL_FILES[role], "r");

    if (file == NULL) {
        printf("Error opening credentials file.\n");
        return 0;
    }

    hash_password(password, expected);
    while (!matched && storage_read_line(file, line, sizeof line)) {
        char *fields[2];

        matched = storage_split(line, fields, 2) == 2
                  && strcmp(fields[0], username) == 0
                  && strcmp(fields[1], expected) == 0;
    }
    fclose(file);
    return matched;
}

int auth_login(Role role, Session *session)
{
    char username[USERNAME_SIZE];
    char password[PASSWORD_SIZE];

    printf("\t\t\t\t\t\tLOGIN to enter MEDFILES\n");
    ui_read_line("Enter username: ", username, sizeof username);
    ui_read_password("Enter password: ", password, sizeof password);

    if (!credentials_match(role, username, password)) {
        printf("Incorrect username or password.\n");
        return 0;
    }

    session->role = role;
    snprintf(session->username, sizeof session->username, "%s", username);
    printf("Login successful! Welcome, %s.\n", username);
    return 1;
}

/* Rewrites the credentials file with a new hash for username. */
static int store_password_hash(Role role, const char *username, const char *hash)
{
    const char *path = CREDENTIAL_FILES[role];
    char temp_path[64];
    char line[MAX_LINE];
    int found = 0;
    FILE *source, *target;

    snprintf(temp_path, sizeof temp_path, "%s.tmp", path);
    source = fopen(path, "r");
    if (source == NULL) {
        return 0;
    }
    target = fopen(temp_path, "w");
    if (target == NULL) {
        fclose(source);
        return 0;
    }

    while (storage_read_line(source, line, sizeof line)) {
        size_t name_length = strlen(username);

        if (strncmp(line, username, name_length) == 0 && line[name_length] == ',') {
            fprintf(target, "%s,%s\n", username, hash);
            found = 1;
        } else {
            fprintf(target, "%s\n", line);
        }
    }
    fclose(source);

    if (fclose(target) != 0 || !found) {
        remove(temp_path);
        return 0;
    }
    return storage_replace(temp_path, path);
}

void auth_change_password(const Session *session)
{
    char username[USERNAME_SIZE];
    char password[PASSWORD_SIZE];
    char prompt[64];
    char hash[HASH_SIZE];

    ui_read_line("Enter username: ", username, sizeof username);
    if (strcmp(username, session->username) != 0) {
        printf("You are not authorized to change the password for %s.\n", username);
        return;
    }

    snprintf(prompt, sizeof prompt, "Enter new password for %s: ", username);
    ui_read_password(prompt, password, sizeof password);
    if (password[0] == '\0') {
        printf("Password cannot be empty.\n");
        return;
    }

    hash_password(password, hash);
    if (store_password_hash(session->role, username, hash)) {
        printf("Password changed successfully for user %s.\n", username);
    } else {
        printf("Could not update the password.\n");
    }
}

int auth_add_account(Role role, const char *username, const char *password)
{
    char hash[HASH_SIZE];
    FILE *file = storage_open_append(CREDENTIAL_FILES[role], NULL);

    if (file == NULL) {
        return 0;
    }
    hash_password(password, hash);
    fprintf(file, "%s,%s\n", username, hash);
    return fclose(file) == 0;
}
