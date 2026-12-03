
#include "hrms.h"

int main() {
    int choice, res;

    initAllFiles();

    while (1) {
        printf("\n====================================================\n");
        printf("      HOTEL RESERVATION MANAGEMENT SYSTEM (HRMS)    \n");
        printf("====================================================\n");
        printf("  1. Login\n");
        printf("  2. Register New Account\n");
        printf("  3. Forgot Password\n");
        printf("  4. Exit\n");
        printf("----------------------------------------------------\n");
        printf("  Enter your choice: ");

        res = scanf("%d", &choice);
        if (res == EOF) break;
        if (res != 1) {
            clearBuffer();
            printf("  [!] Invalid input! Type a number (1-4).\n");
            continue;
        }
        clearBuffer();

        if (choice == 1) loginUser();
        else if (choice == 2) registerUser();
        else if (choice == 3) forgotPassword();
        else if (choice == 4) {
            printf("\n  Exiting HRMS... Don't forget to lock the front door!\n");
            break;
        } else {
            printf("  [!] Invalid choice! Select 1-4.\n");
        }
    }

    return 0;
}
