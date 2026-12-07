#include <stdio.h>

#include "auth.h"
#include "menu.h"

int main(void) {
    int choice;

    initializeAccounts();

    do {
        printf("\n====================================\n");
        printf("               VLC-SIS\n");
        printf("       Vayaugh LOCAL COLLEGE\n");
        printf("     STUDENT INFORMATION SYSTEM\n");
        printf("====================================\n");
        printf("\n[1] Log In");
        printf("\n[2] Register (Student Only)");
        printf("\n[0] Exit");
        printf("\nSelect Option: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            choice = -1;
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }

        switch (choice) {
            case 1: {
                int loggedInUser = login();
                const Account *user = getAccount(loggedInUser);

                if (user != NULL) {
                    if (user->id[0] == 'S')
                        studentDashboard(loggedInUser);
                    else if (user->id[0] == 'I')
                        instructorDashboard(loggedInUser);
                    else if (user->id[0] == 'R')
                        registrarDashboard(loggedInUser);
                }
                break;
            }
            case 2:
                registerStudent();
                break;
            case 0:
                printf("\nThank you for using VLC-SIS!\n");
                break;
            default:
                printf("\nInvalid option. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
