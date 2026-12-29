/* Accounts: login, password changes and account creation. */
#ifndef AUTH_H
#define AUTH_H

#define USERNAME_SIZE 20 /* including the terminator */
#define PASSWORD_SIZE 65

typedef enum { ROLE_ADMIN, ROLE_MEDICAL, ROLE_SUPPORT } Role;

typedef struct {
    Role role;
    char username[USERNAME_SIZE];
} Session;

/* Prompts for credentials. Returns 1 and fills session on success. */
int auth_login(Role role, Session *session);

/* Lets the logged-in user set a new password. */
void auth_change_password(const Session *session);

/* Stores a new account. Returns 0 on failure. */
int auth_add_account(Role role, const char *username, const char *password);

#endif
