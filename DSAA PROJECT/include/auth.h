#ifndef AUTH_H
#define AUTH_H

#define MAX_USERS 200

typedef struct {
    char id[20];
    char password[50];
    char role[20];
    char status[15];
    char name[100];
} Account;

void initializeAccounts(void);
void listInstructors(void);
int login(void);
void registerStudent(void);
void manageRegistrations(void);
void changePassword(int index);
const Account *getAccount(int index);

#endif
