#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "auth.h"

#define USERS_FILE "data/users.txt"
#define REQUESTS_FILE "data/registration_req.txt"

static Account accounts[MAX_USERS];
static int accountCount = 0;

static void readLine(char *text, size_t size) {
    if (fgets(text, (int)size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }
    text[strcspn(text, "\r\n")] = '\0';
}

static int readChoice(void) {
    char buffer[30];
    char *end;
    long value;

    readLine(buffer, sizeof(buffer));
    value = strtol(buffer, &end, 10);

    if (buffer[0] == '\0' || *end != '\0')
        return -1;

    return (int)value;
}

static int containsPipe(const char *text) {
    return strchr(text, '|') != NULL;
}

static void saveUsers(void) {
    FILE *file = fopen(USERS_FILE, "w");
    int i;

    if (file == NULL) {
        printf("\nError: Could not save %s. Make sure the data folder exists.\n", USERS_FILE);
        return;
    }

    for (i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].status, "ACTIVE") == 0) {
            fprintf(file, "%s|%s|%s|%s|%s\n",
                    accounts[i].id, accounts[i].password,
                    accounts[i].role, accounts[i].status, accounts[i].name);
        }
    }
    fclose(file);
}

static void loadUsers(void) {
    FILE *file = fopen(USERS_FILE, "r");
    accountCount = 0;

    if (file == NULL)
        return;

    while (accountCount < MAX_USERS) {
        Account a;
        int fields = fscanf(file, "%19[^|]|%49[^|]|%19[^|]|%14[^|]|%99[^\n]",
                            a.id, a.password, a.role, a.status, a.name);

        if (fields == EOF)
            break;

        if (fields == 5) {
            accounts[accountCount++] = a;
            while (1) {
                int ch = fgetc(file);
                if (ch == '\n' || ch == EOF) break;
            }
        } else {
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {}
        }
    }
    fclose(file);
}

static void generateStudentID(char *newID, size_t size) {
    int highest = 0;
    FILE *file;
    char id[20], password[50], role[20], status[15], name[100];
    int number, i;

    for (i = 0; i < accountCount; i++) {
        if (accounts[i].id[0] == 'S' &&
            sscanf(accounts[i].id, "S2026-%d", &number) == 1 &&
            number > highest)
            highest = number;
    }

    file = fopen(REQUESTS_FILE, "r");
    if (file != NULL) {
        while (fscanf(file, "%19[^|]|%49[^|]|%19[^|]|%14[^|]|%99[^\n]",
                      id, password, role, status, name) == 5) {
            if (id[0] == 'S' && sscanf(id, "S2026-%d", &number) == 1 &&
                number > highest)
                highest = number;
            while (1) {
                int ch = fgetc(file);
                if (ch == '\n' || ch == EOF) break;
            }
        }
        fclose(file);
    }

    snprintf(newID, size, "S2026-%04d", highest + 1);
}

static int accountExists(const char *id) {
    int i;
    for (i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].id, id) == 0)
            return 1;
    }
    return 0;
}

static void addDemoAccount(const char *id, const char *password,
                           const char *role, const char *name) {
    FILE *file;

    if (accountExists(id) || accountCount >= MAX_USERS)
        return;

    file = fopen(USERS_FILE, "a");
    if (file == NULL) {
        printf("Error: Could not add demonstration account %s.\n", id);
        return;
    }

    fprintf(file, "%s|%s|%s|ACTIVE|%s\n", id, password, role, name);
    fclose(file);

    snprintf(accounts[accountCount].id, sizeof(accounts[accountCount].id), "%s", id);
    snprintf(accounts[accountCount].password, sizeof(accounts[accountCount].password), "%s", password);
    snprintf(accounts[accountCount].role, sizeof(accounts[accountCount].role), "%s", role);
    snprintf(accounts[accountCount].status, sizeof(accounts[accountCount].status), "ACTIVE");
    snprintf(accounts[accountCount].name, sizeof(accounts[accountCount].name), "%s", name);
    accountCount++;
}

void initializeAccounts(void) {
    loadUsers();

    /* Add missing demo accounts without overwriting existing user records. */
    addDemoAccount("R2026-0001", "admin123", "REGISTRAR", "Default Registrar");
    addDemoAccount("I2026-0001", "teach123", "INSTRUCTOR", "Default Instructor");
    addDemoAccount("I2026-0002", "teach456", "INSTRUCTOR", "Maria Santos");
    addDemoAccount("I2026-0003", "teach789", "INSTRUCTOR", "Juan Reyes");

    printf("\nVLC-SIS demonstration accounts are ready.\n");
    printf("Registrar: R2026-0001 / admin123\n");
    printf("Instructor 1: I2026-0001 / teach123\n");
    printf("Instructor 2: I2026-0002 / teach456\n");
    printf("Instructor 3: I2026-0003 / teach789\n");
}

void listInstructors(void) {
    int i;
    int found = 0;

    printf("\n==============================================\n");
    printf("             INSTRUCTOR DIRECTORY\n");
    printf("==============================================\n");
    printf("%-16s %-25s %-12s\n", "INSTRUCTOR ID", "NAME", "STATUS");
    printf("--------------------------------------------------------------\n");

    for (i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].role, "INSTRUCTOR") == 0) {
            printf("%-16s %-25s %-12s\n",
                   accounts[i].id, accounts[i].name, accounts[i].status);
            found = 1;
        }
    }

    if (!found)
        printf("No instructor accounts found.\n");
}

const Account *getAccount(int index) {
    if (index < 0 || index >= accountCount)
        return NULL;
    return &accounts[index];
}

int login(void) {
    char username[20], password[50];
    int i;

    printf("\n====================================\n");
    printf("                 LOGIN\n");
    printf("====================================\n");
    printf("Username / ID: ");
    readLine(username, sizeof(username));
    printf("Password: ");
    readLine(password, sizeof(password));

    for (i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].id, username) == 0 &&
            strcmp(accounts[i].password, password) == 0) {
            char prefix = (char)toupper((unsigned char)username[0]);
            int roleMatches =
                (prefix == 'S' && strcmp(accounts[i].role, "STUDENT") == 0) ||
                (prefix == 'I' && strcmp(accounts[i].role, "INSTRUCTOR") == 0) ||
                (prefix == 'R' && strcmp(accounts[i].role, "REGISTRAR") == 0);

            if (strcmp(accounts[i].status, "ACTIVE") != 0) {
                printf("\nAccount is not active. Status: %s\n", accounts[i].status);
                return -1;
            }
            if (!roleMatches) {
                printf("\nAccount ID prefix does not match its assigned role.\n");
                return -1;
            }
            printf("\nLogin successful. Welcome, %s!\n", accounts[i].name);
            return i;
        }
    }

    printf("\nIncorrect username or password.\n");
    return -1;
}

void registerStudent(void) {
    Account newAccount;
    FILE *file;

    printf("\n====================================\n");
    printf("         STUDENT REGISTRATION\n");
    printf("====================================\n");

    generateStudentID(newAccount.id, sizeof(newAccount.id));
    printf("Assigned Student ID: %s\n", newAccount.id);
    printf("Enter Full Name: ");
    readLine(newAccount.name, sizeof(newAccount.name));
    printf("Create Password: ");
    readLine(newAccount.password, sizeof(newAccount.password));

    if (newAccount.name[0] == '\0' || newAccount.password[0] == '\0' ||
        containsPipe(newAccount.name) || containsPipe(newAccount.password)) {
        printf("\nInvalid input. Name and password are required; '|' is not allowed.\n");
        return;
    }

    strcpy(newAccount.role, "STUDENT");
    strcpy(newAccount.status, "PENDING");

    file = fopen(REQUESTS_FILE, "a");
    if (file == NULL) {
        printf("\nError: Could not open registration request file.\n");
        return;
    }
    fprintf(file, "%s|%s|%s|%s|%s\n", newAccount.id, newAccount.password,
            newAccount.role, newAccount.status, newAccount.name);
    fclose(file);

    printf("\nRegistration submitted successfully.\n");
    printf("Your account is PENDING Registrar approval.\n");
}

void manageRegistrations(void) {
    FILE *input = fopen(REQUESTS_FILE, "r");
    FILE *temp;
    char id[20], password[50], role[20], status[15], name[100];
    char targetID[20];
    int found = 0, choice, processed = 0;

    printf("\n====================================\n");
    printf("       STUDENT ACCOUNT REQUESTS\n");
    printf("====================================\n");

    if (input == NULL) {
        printf("\nNo registration requests found.\n");
        return;
    }

    while (fscanf(input, "%19[^|]|%49[^|]|%19[^|]|%14[^|]|%99[^\n]",
                  id, password, role, status, name) == 5) {
        if (strcmp(status, "PENDING") == 0) {
            printf("\nID: %s\nName: %s\nStatus: %s\n", id, name, status);
            found = 1;
        }
        while (1) {
            int ch = fgetc(input);
            if (ch == '\n' || ch == EOF) break;
        }
    }
    fclose(input);

    if (!found) {
        printf("\nNo pending registrations.\n");
        return;
    }

    printf("\nEnter Student ID to process: ");
    readLine(targetID, sizeof(targetID));
    printf("\n[1] Approve Registration\n[2] Reject Registration\nChoice: ");
    choice = readChoice();
    if (choice != 1 && choice != 2) {
        printf("\nInvalid choice.\n");
        return;
    }

    input = fopen(REQUESTS_FILE, "r");
    temp = fopen("data/registration_temp.txt", "w");
    if (input == NULL || temp == NULL) {
        if (input) fclose(input);
        if (temp) fclose(temp);
        printf("\nError processing registration requests.\n");
        return;
    }

    while (fscanf(input, "%19[^|]|%49[^|]|%19[^|]|%14[^|]|%99[^\n]",
                  id, password, role, status, name) == 5) {
        int isTarget = strcmp(id, targetID) == 0 &&
                       strcmp(status, "PENDING") == 0;

        if (isTarget && choice == 1) {
            FILE *users = fopen(USERS_FILE, "a");
            if (users == NULL) {
                printf("\nCould not open users file. Request kept pending.\n");
                fprintf(temp, "%s|%s|%s|%s|%s\n", id, password, role, status, name);
            } else {
                fprintf(users, "%s|%s|%s|ACTIVE|%s\n", id, password, role, name);
                fclose(users);
                printf("\nStudent account approved.\n");
                processed = 1;
            }
        } else if (isTarget && choice == 2) {
            printf("\nStudent registration rejected.\n");
            processed = 1;
        } else {
            fprintf(temp, "%s|%s|%s|%s|%s\n", id, password, role, status, name);
        }

        while (1) {
            int ch = fgetc(input);
            if (ch == '\n' || ch == EOF) break;
        }
    }

    fclose(input);
    fclose(temp);
    remove(REQUESTS_FILE);
    rename("data/registration_temp.txt", REQUESTS_FILE);

    if (!processed)
        printf("\nPending student request not found. No changes made.\n");

    loadUsers();
}

void changePassword(int index) {
    char oldPassword[50], newPassword[50];

    if (index < 0 || index >= accountCount)
        return;

    printf("\n====================================\n");
    printf("            CHANGE PASSWORD\n");
    printf("====================================\n");
    printf("Enter Current Password: ");
    readLine(oldPassword, sizeof(oldPassword));

    if (strcmp(oldPassword, accounts[index].password) != 0) {
        printf("\nIncorrect current password.\n");
        return;
    }

    printf("Enter New Password: ");
    readLine(newPassword, sizeof(newPassword));

    if (newPassword[0] == '\0' || containsPipe(newPassword)) {
        printf("\nInvalid password.\n");
        return;
    }

    strcpy(accounts[index].password, newPassword);
    saveUsers();
    printf("\nPassword changed successfully.\n");
}
