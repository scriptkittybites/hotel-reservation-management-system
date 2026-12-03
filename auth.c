#include "hrms.h"

#define ADMIN1_EMAIL "admin1@diu.edu.bd"
#define ADMIN1_PASS  "Admin@123"
#define ADMIN2_EMAIL "admin2@diu.edu.bd"
#define ADMIN2_PASS  "Admin@456"

int isAdminEmail(const char email[]) {
    if (strcmp(email, ADMIN1_EMAIL) == 0 || strcmp(email, ADMIN2_EMAIL) == 0) {
        return 1;
    }
    return 0;
}

int isValidEmail(char email[]) {
    int len = strlen(email);
    int atCount = 0;

    for (int i = 0; i < len; i++) {
        email[i] = tolower((unsigned char)email[i]);
        if (email[i] == ' ' || email[i] == '\t' || email[i] == ',') {
            return 0;
        }
        if (email[i] == '@') {
            atCount++;
        }
    }

    if (atCount != 1) return 0;

    if (len > 10 && strcmp(email + len - 10, "@gmail.com") == 0) {
        return 1;
    }
    if (len > 11 && strcmp(email + len - 11, "@diu.edu.bd") == 0) {
        return 1;
    }
    return 0;
}

int isStrongPassword(char pass[]) {
    int len = strlen(pass);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    if (len < 6) return 0;

    for (int i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)pass[i];
        if (ch == ' ' || ch == '\t' || ch == ',') {
            return 0;
        }
        if (isupper(ch)) hasUpper = 1;
        else if (islower(ch)) hasLower = 1;
        else if (isdigit(ch)) hasDigit = 1;
        else hasSpecial = 1;
    }

    return (hasUpper && hasLower && hasDigit && hasSpecial);
}

void registerUser() {
    struct User u, temp;
    char rawPass[30], confirmPass[30], header[256];
    int roleChoice;
    FILE *fp;

    printf("\n+--------------------------------------------------+\n");
    printf("|                USER REGISTRATION                 |\n");
    printf("+--------------------------------------------------+\n");

    printf("  Role (1.Manager  2.Receptionist  3.Auditor): ");
    if (scanf("%d", &roleChoice) != 1 || roleChoice < 1 || roleChoice > 3) {
        clearBuffer();
        printf("  [!] Invalid role! Pick 1, 2, or 3.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    u.role = roleChoice + 1;

    printf("  Email (@gmail.com / @diu.edu.bd): ");
    readLine(u.email, sizeof(u.email));

    if (!isValidEmail(u.email)) {
        printf("  [!] Invalid email! Use @gmail.com or @diu.edu.bd.\n");
        pauseScreen();
        return;
    }

    if (isAdminEmail(u.email)) {
        printf("  [!] Nice try! This email is reserved for System Admin.\n");
        pauseScreen();
        return;
    }

    fp = fopen(USERS_FILE, "r");
    if (fp != NULL) {
        fgets(header, sizeof(header), fp);
        while (fscanf(fp, " %d,%49[^,],%29[^,],%99[^,],%49[^\n]",
                      &temp.role, temp.email, temp.password,
                      temp.question, temp.answer) == 5) {
            if (strcmp(u.email, temp.email) == 0) {
                printf("  [!] This email is already registered! Try logging in.\n");
                fclose(fp);
                pauseScreen();
                return;
            }
        }
        fclose(fp);
    }

    printf("  [Rule: Min 6 chars, 1 Cap, 1 Small, 1 Digit, 1 Symbol | Tab = Show/Hide]\n");
    readPassword(rawPass, sizeof(rawPass), "  Password        : ");

    if (!isStrongPassword(rawPass)) {
        printf("  [!] Weak password! Even a sleepy hacker could guess that.\n");
        pauseScreen();
        return;
    }

    readPassword(confirmPass, sizeof(confirmPass), "  Confirm Password: ");

    if (strcmp(rawPass, confirmPass) != 0) {
        printf("  [!] Passwords do not match! Check your typing.\n");
        pauseScreen();
        return;
    }

    printf("  Security Question (e.g., Favorite food?): ");
    readLine(u.question, sizeof(u.question));

    printf("  Security Answer: ");
    readLine(u.answer, sizeof(u.answer));

    if (strlen(u.question) == 0 || strlen(u.answer) == 0 ||
        strchr(u.question, ',') != NULL || strchr(u.answer, ',') != NULL) {
        printf("  [!] Question/Answer cannot be empty or contain commas.\n");
        pauseScreen();
        return;
    }

    hashPassword(rawPass, u.password);

    fp = fopen(USERS_FILE, "a");
    if (fp == NULL) {
        printf("  [!] Error: Could not save to %s.\n", USERS_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "%d,%s,%s,%s,%s\n", u.role, u.email, u.password, u.question, u.answer);
    fclose(fp);

    printf("----------------------------------------------------\n");
    printf("  [+] Account created as %s! Welcome to the HRMS crew.\n", getRoleName(u.role));
    pauseScreen();
}

void loginUser() {
    struct User u;
    char inputEmail[50], rawPass[30], hashedPass[30], header[256];
    int attempts = 0;

    printf("\n+--------------------------------------------------+\n");
    printf("|                    USER LOGIN                    |\n");
    printf("+--------------------------------------------------+\n");
    printf("  [Tip: Press Tab while typing password to Show/Hide]\n");

    while (attempts < 3) {
        int found = 0, userCount = 0;

        printf("\n  Email    : ");
        readLine(inputEmail, sizeof(inputEmail));

        for (int i = 0; inputEmail[i]; i++) {
            inputEmail[i] = tolower((unsigned char)inputEmail[i]);
        }

        readPassword(rawPass, sizeof(rawPass), "  Password : ");

        if ((strcmp(inputEmail, ADMIN1_EMAIL) == 0 && strcmp(rawPass, ADMIN1_PASS) == 0) ||
            (strcmp(inputEmail, ADMIN2_EMAIL) == 0 && strcmp(rawPass, ADMIN2_PASS) == 0)) {
            printf("----------------------------------------------------\n");
            printf("  [+] Admin Verified! Welcome back, Boss.\n");
            adminDashboard(inputEmail);
            return;
        }

        hashPassword(rawPass, hashedPass);

        FILE *fp = fopen(USERS_FILE, "r");
        if (fp != NULL) {
            fgets(header, sizeof(header), fp);
            while (fscanf(fp, " %d,%49[^,],%29[^,],%99[^,],%49[^\n]",
                          &u.role, u.email, u.password, u.question, u.answer) == 5) {
                userCount++;
                if (u.role != 1 && strcmp(inputEmail, u.email) == 0 && strcmp(hashedPass, u.password) == 0) {
                    found = 1;
                    break;
                }
            }
            fclose(fp);
        }

        if (found == 1) {
            printf("----------------------------------------------------\n");
            printf("  [+] Login Successful! Opening %s Dashboard...\n", getRoleName(u.role));
            if (u.role == 2) managerDashboard(u.email);
            else if (u.role == 3) receptionistDashboard(u.email);
            else if (u.role == 4) auditorDashboard(u.email);
            return;
        }

        if (userCount == 0 && !isAdminEmail(inputEmail)) {
            printf("  [!] No staff accounts registered yet! Please register first.\n");
            pauseScreen();
            return;
        }

        attempts++;
        if (attempts < 3) {
            printf("  [!] Wrong email or password! (%d tries left)\n", 3 - attempts);
        }
    }

    printf("----------------------------------------------------\n");
    printf("  [!] 3 strikes! Take a deep breath and try Forgot Password.\n");
    pauseScreen();
}

void forgotPassword() {
    struct User list[100];
    int count = 0, idx = -1;
    char searchEmail[50], inputAns[50], newPass[30], confPass[30], header[256];

    printf("\n+--------------------------------------------------+\n");
    printf("|                 FORGOT PASSWORD                  |\n");
    printf("+--------------------------------------------------+\n");
    printf("  Registered Email : ");
    readLine(searchEmail, sizeof(searchEmail));

    for (int i = 0; searchEmail[i]; i++) {
        searchEmail[i] = tolower((unsigned char)searchEmail[i]);
    }

    if (isAdminEmail(searchEmail)) {
        printf("  [!] Admin credentials are system-locked and cannot be reset here.\n");
        pauseScreen();
        return;
    }

    FILE *fp = fopen(USERS_FILE, "r");
    if (fp == NULL) {
        printf("  [!] No user records found! Register first.\n");
        pauseScreen();
        return;
    }

    fgets(header, sizeof(header), fp);
    while (count < 100 && fscanf(fp, " %d,%49[^,],%29[^,],%99[^,],%49[^\n]",
                                 &list[count].role, list[count].email, list[count].password,
                                 list[count].question, list[count].answer) == 5) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("  [!] No accounts exist yet! Register one first.\n");
        pauseScreen();
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(searchEmail, list[i].email) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("  [!] Email not found in our records.\n");
        pauseScreen();
        return;
    }

    printf("  Security Question: %s\n", list[idx].question);
    printf("  Your Answer      : ");
    readLine(inputAns, sizeof(inputAns));

    if (strcmp(inputAns, list[idx].answer) != 0) {
        printf("  [!] Wrong answer! Nice try though.\n");
        pauseScreen();
        return;
    }

    printf("  [+] Memory check passed! [Tab = Show/Hide]\n");
    readPassword(newPass, sizeof(newPass), "  New Strong Password : ");

    if (!isStrongPassword(newPass)) {
        printf("  [!] Too weak! Password reset cancelled.\n");
        pauseScreen();
        return;
    }

    readPassword(confPass, sizeof(confPass), "  Confirm New Password: ");

    if (strcmp(newPass, confPass) != 0) {
        printf("  [!] Passwords do not match! Reset cancelled.\n");
        pauseScreen();
        return;
    }

    hashPassword(newPass, list[idx].password);

    fp = fopen(USERS_FILE, "w");
    if (fp == NULL) {
        printf("  [!] Error: Could not update %s.\n", USERS_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "Role,Email,PasswordHash,Question,Answer\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%s,%s\n",
                list[i].role, list[i].email, list[i].password,
                list[i].question, list[i].answer);
    }
    fclose(fp);

    printf("  [+] Password updated! Try not to forget this one.\n");
    pauseScreen();
}
