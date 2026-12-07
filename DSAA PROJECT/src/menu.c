#include <stdio.h>

#include "auth.h"
#include "menu.h"

static void feature(const char *title) {
    printf("\n====================================\n");
    printf(" %s\n", title);
    printf("====================================\n");
    printf("This module is a placeholder and will be implemented later.\n");
}

void studentDashboard(int index) {
    const Account *user = getAccount(index);
    int choice;

    if (user == NULL) return;

    do {
        printf("\n====================================\n");
        printf("           STUDENT DASHBOARD\n");
        printf("====================================\n");
        printf("Welcome, %s!\nStudent ID: %s\n", user->name, user->id);
        printf("\n[1] View Own Profile");
        printf("\n[2] View Own Grades");
        printf("\n[3] View Own Attendance");
        printf("\n[4] View Class Schedule");
        printf("\n[5] View Academic Records");
        printf("\n[6] View School Announcements");
        printf("\n[7] Download Report Cards");
        printf("\n[8] Change Password");
        printf("\n[0] Logout");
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
            case 1:
                printf("\nStudent Name: %s\nStudent ID: %s\n", user->name, user->id);
                break;
            case 2: feature("OWN GRADES"); break;
            case 3: feature("OWN ATTENDANCE"); break;
            case 4: feature("CLASS SCHEDULE"); break;
            case 5: feature("ACADEMIC RECORDS"); break;
            case 6: feature("SCHOOL ANNOUNCEMENTS"); break;
            case 7: feature("REPORT CARD DOWNLOAD"); break;
            case 8: changePassword(index); break;
            case 0: printf("\nLogging out...\n"); break;
            default: printf("\nInvalid option.\n");
        }
    } while (choice != 0);
}

void instructorDashboard(int index) {
    const Account *user = getAccount(index);
    int choice;

    if (user == NULL) return;

    do {
        printf("\n====================================\n");
        printf("          INSTRUCTOR DASHBOARD\n");
        printf("====================================\n");
        printf("Welcome, %s!\n", user->name);
        printf("\n[1] View Own Profile");
        printf("\n[2] View Assigned Classes");
        printf("\n[3] View Assigned Student Lists");
        printf("\n[4] View Student Academic Information");
        printf("\n[5] Record Student Attendance");
        printf("\n[6] Update Attendance Records");
        printf("\n[7] Encode Student Grades");
        printf("\n[8] Update Student Grades");
        printf("\n[9] View Class Performance");
        printf("\n[10] Generate Class Lists");
        printf("\n[11] Generate Grade Reports");
        printf("\n[12] Change Password");
        printf("\n[0] Logout");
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
            case 1: printf("\nInstructor Name: %s\nInstructor ID: %s\n", user->name, user->id); break;
            case 2: feature("ASSIGNED CLASSES"); break;
            case 3: feature("ASSIGNED STUDENT LISTS"); break;
            case 4: feature("STUDENT ACADEMIC INFORMATION"); break;
            case 5: feature("RECORD STUDENT ATTENDANCE"); break;
            case 6: feature("UPDATE ATTENDANCE RECORDS"); break;
            case 7: feature("ENCODE STUDENT GRADES"); break;
            case 8: feature("UPDATE STUDENT GRADES"); break;
            case 9: feature("CLASS PERFORMANCE"); break;
            case 10: feature("GENERATE CLASS LISTS"); break;
            case 11: feature("GENERATE GRADE REPORTS"); break;
            case 12: changePassword(index); break;
            case 0: printf("\nLogging out...\n"); break;
            default: printf("\nInvalid option.\n");
        }
    } while (choice != 0);
}

void registrarDashboard(int index) {
    const Account *user = getAccount(index);
    int choice;

    if (user == NULL) return;

    do {
        printf("\n====================================\n");
        printf("           REGISTRAR DASHBOARD\n");
        printf("====================================\n");
        printf("Welcome, %s!\n", user->name);
        printf("\n[1] View Own Profile");
        printf("\n[2] View Student Account Requests");
        printf("\n[3] Approve / Reject Registrations");
        printf("\n[4] Create Student Accounts");
        printf("\n[5] View Student Records");
        printf("\n[6] Add New Student Records");
        printf("\n[7] Update Student Personal Information");
        printf("\n[8] Update Student Academic Information");
        printf("\n[9] Manage Student Enrollment Records");
        printf("\n[10] Enroll Students in Classes / Subjects");
        printf("\n[11] Update Student Class Assignments");
        printf("\n[12] View Student Grades and Attendance");
        printf("\n[13] View Instructor Information");
        printf("\n[14] View Class Schedules");
        printf("\n[15] Manage Class Schedules");
        printf("\n[16] View Academic Records");
        printf("\n[17] Generate Student Lists / Enrollment Reports");
        printf("\n[18] Generate Academic Reports");
        printf("\n[19] Publish School Announcements");
        printf("\n[20] Change Password");
        printf("\n[0] Logout");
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
            case 1: printf("\nRegistrar Name: %s\nRegistrar ID: %s\n", user->name, user->id); break;
            case 2:
            case 3: manageRegistrations(); break;
            case 4: registerStudent(); break;
            case 5: feature("VIEW STUDENT RECORDS"); break;
            case 6: feature("ADD NEW STUDENT RECORDS"); break;
            case 7: feature("UPDATE STUDENT PERSONAL INFORMATION"); break;
            case 8: feature("UPDATE STUDENT ACADEMIC INFORMATION"); break;
            case 9: feature("STUDENT ENROLLMENT MANAGEMENT"); break;
            case 10: feature("ENROLL STUDENTS IN CLASSES / SUBJECTS"); break;
            case 11: feature("UPDATE STUDENT CLASS ASSIGNMENTS"); break;
            case 12: feature("VIEW STUDENT GRADES AND ATTENDANCE"); break;
            case 13: listInstructors(); break;
            case 14: feature("VIEW CLASS SCHEDULES"); break;
            case 15: feature("MANAGE CLASS SCHEDULES"); break;
            case 16: feature("ACADEMIC RECORDS"); break;
            case 17: feature("STUDENT LISTS / ENROLLMENT REPORTS"); break;
            case 18: feature("ACADEMIC REPORTS"); break;
            case 19: feature("PUBLISH SCHOOL ANNOUNCEMENTS"); break;
            case 20: changePassword(index); break;
            case 0: printf("\nLogging out...\n"); break;
            default: printf("\nInvalid option.\n");
        }
    } while (choice != 0);
}
