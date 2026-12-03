
#include "hrms.h"

void addRoom() {
    struct Room r, temp;
    char header[256];
    FILE *fp;

    printf("\n+--------------------------------------------------+\n");
    printf("|                   ADD NEW ROOM                   |\n");
    printf("+--------------------------------------------------+\n");

    printf("  Room Number (e.g., 101): ");
    if (scanf("%d", &r.roomNo) != 1 || r.roomNo <= 0) {
        clearBuffer();
        printf("  [!] Invalid room number! Must be a positive number.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    fp = fopen(ROOMS_FILE, "r");
    if (fp != NULL) {
        fgets(header, sizeof(header), fp);
        while (fscanf(fp, " %d,%d,%f,%f,%d",
                      &temp.roomNo, &temp.type, &temp.price,
                      &temp.discount, &temp.status) == 5) {
            if (temp.roomNo == r.roomNo) {
                printf("  [!] Room %d already exists! No cloning rooms allowed.\n", r.roomNo);
                fclose(fp);
                pauseScreen();
                return;
            }
        }
        fclose(fp);
    }

    printf("  Room Type (1.Single  2.Double  3.Suite): ");
    if (scanf("%d", &r.type) != 1 || r.type < 1 || r.type > 3) {
        clearBuffer();
        printf("  [!] Invalid room type! Pick 1, 2, or 3.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    printf("  Rate per Night (BDT): ");
    if (scanf("%f", &r.price) != 1 || r.price <= 0) {
        clearBuffer();
        printf("  [!] Invalid price! We are a hotel, not a charity.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    printf("  Initial Discount (0 - 100%%): ");
    if (scanf("%f", &r.discount) != 1 || r.discount < 0 || r.discount > 100) {
        clearBuffer();
        printf("  [!] Discount must be between 0 and 100.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    r.status = 1;

    fp = fopen(ROOMS_FILE, "a");
    if (fp == NULL) {
        printf("  [!] Error: Could not save to %s.\n", ROOMS_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "%d,%d,%.2f,%.2f,%d\n", r.roomNo, r.type, r.price, r.discount, r.status);
    fclose(fp);

    printf("----------------------------------------------------\n");
    printf("  [+] Room %d (%s) added and ready for guests!\n", r.roomNo, getRoomTypeName(r.type));
    pauseScreen();
}

void deleteRoom() {
    struct Room list[100];
    int count = 0, targetNo, idx = -1;
    char header[256];

    FILE *fp = fopen(ROOMS_FILE, "r");
    if (fp == NULL) {
        printf("  [!] Could not open %s.\n", ROOMS_FILE);
        pauseScreen();
        return;
    }

    fgets(header, sizeof(header), fp);
    while (count < 100 && fscanf(fp, " %d,%d,%f,%f,%d",
                                 &list[count].roomNo, &list[count].type,
                                 &list[count].price, &list[count].discount,
                                 &list[count].status) == 5) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("  [!] No rooms to delete!\n");
        pauseScreen();
        return;
    }

    viewAllRooms();
    printf("  Enter Room Number to Delete: ");
    if (scanf("%d", &targetNo) != 1) {
        clearBuffer();
        printf("  [!] Invalid input!\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    for (int i = 0; i < count; i++) {
        if (list[i].roomNo == targetNo) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("  [!] Room %d not found!\n", targetNo);
        pauseScreen();
        return;
    }

    if (list[idx].status == 2 || list[idx].status == 3) {
        printf("  [!] Cannot delete Room %d! It is currently %s.\n",
               targetNo, getRoomStatusName(list[idx].status));
        pauseScreen();
        return;
    }

    fp = fopen(ROOMS_FILE, "w");
    if (fp == NULL) {
        printf("  [!] Error: Could not update %s.\n", ROOMS_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "RoomNo,Type,Price,Discount,Status\n");
    for (int i = 0; i < count; i++) {
        if (i == idx) continue;
        fprintf(fp, "%d,%d,%.2f,%.2f,%d\n",
                list[i].roomNo, list[i].type, list[i].price,
                list[i].discount, list[i].status);
    }
    fclose(fp);

    printf("  [+] Room %d deleted successfully!\n", targetNo);
    pauseScreen();
}

void viewRegisteredUsers() {
    struct User u;
    char header[256];
    int count = 0;

    FILE *fp = fopen(USERS_FILE, "r");
    if (fp == NULL) {
        printf("  [!] Could not open %s.\n", USERS_FILE);
        pauseScreen();
        return;
    }

    fgets(header, sizeof(header), fp);

    printf("\n+--------------------------------------------------+\n");
    printf("| Role           | Email                           |\n");
    printf("+--------------------------------------------------+\n");

    while (fscanf(fp, " %d,%49[^,],%29[^,],%99[^,],%49[^\n]",
                  &u.role, u.email, u.password, u.question, u.answer) == 5) {
        printf("| %-14s | %-31s |\n", getRoleName(u.role), u.email);
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("| No registered users found!                       |\n");
    }
    printf("+--------------------------------------------------+\n");
    printf("  Total Users: %d (Passwords hidden for security)\n", count);
    pauseScreen();
}

int copyFile(const char src[], const char dest[]) {
    FILE *in = fopen(src, "r");
    if (in == NULL) return 0;

    FILE *out = fopen(dest, "w");
    if (out == NULL) {
        fclose(in);
        return 0;
    }

    char line[256];
    while (fgets(line, sizeof(line), in) != NULL) {
        fputs(line, out);
    }

    fclose(in);
    fclose(out);
    return 1;
}

void backupData() {
    int okRooms = copyFile(ROOMS_FILE, "backup_rooms.csv");
    int okBookings = copyFile(BOOKINGS_FILE, "backup_bookings.csv");

    printf("\n+--------------------------------------------------+\n");
    printf("|                   DATA BACKUP                    |\n");
    printf("+--------------------------------------------------+\n");

    if (okRooms && okBookings) {
        printf("  [+] Backup created: backup_rooms.csv\n");
        printf("  [+] Backup created: backup_bookings.csv\n");
        printf("  [+] All safe! Even a sudden power cut can't beat us.\n");
    } else {
        printf("  [!] Backup partially failed! Check file permissions.\n");
    }
    pauseScreen();
}

void adminDashboard(char email[]) {
    int choice, res;

    while (1) {
        printf("\n====================================================\n");
        printf("  ADMIN DASHBOARD | %s\n", email);
        printf("====================================================\n");
        printf("  1. Add New Room\n");
        printf("  2. View All Rooms\n");
        printf("  3. Delete Room\n");
        printf("  4. View Registered Users\n");
        printf("  5. Backup Data (CSV)\n");
        printf("  6. View Reports\n");
        printf("  7. Logout\n");
        printf("----------------------------------------------------\n");
        printf("  Choice: ");

        res = scanf("%d", &choice);
        if (res == EOF) break;
        if (res != 1) {
            clearBuffer();
            printf("  [!] Numbers only, boss!\n");
            continue;
        }
        clearBuffer();

        if (choice == 1) addRoom();
        else if (choice == 2) { viewAllRooms(); pauseScreen(); }
        else if (choice == 3) deleteRoom();
        else if (choice == 4) viewRegisteredUsers();
        else if (choice == 5) backupData();
        else if (choice == 6) { viewReports(); pauseScreen(); }
        else if (choice == 7) {
            printf("  Logging out... Coffee break time!\n");
            break;
        } else {
            printf("  [!] Pick a number between 1 and 7.\n");
        }
    }
}
