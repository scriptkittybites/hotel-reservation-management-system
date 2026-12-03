
#include "hrms.h"

void viewAllBookings() {
    struct Booking b;
    char header[256];
    int count = 0;

    FILE *fp = fopen(BOOKINGS_FILE, "r");
    if (fp == NULL) {
        printf("  [!] Could not open %s.\n", BOOKINGS_FILE);
        return;
    }

    fgets(header, sizeof(header), fp);

    printf("\n+-------------------------------------------------------------------------------+\n");
    printf("| ID   | Room | Guest Name         | Phone       | Nights | Total Bill | Status |\n");
    printf("+-------------------------------------------------------------------------------+\n");

    while (fscanf(fp, " %d,%d,%49[^,],%19[^,],%d,%f,%d",
                  &b.bookingId, &b.roomNo, b.guestName, b.phone,
                  &b.nights, &b.totalBill, &b.status) == 7) {
        printf("| %-4d | %-4d | %-18.18s | %-11s | %-6d | %10.2f | %-11s |\n",
               b.bookingId, b.roomNo, b.guestName, b.phone,
               b.nights, b.totalBill, getBookingStatusName(b.status));
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("|   No bookings recorded yet! Time to run a Facebook ad?                        |\n");
    }
    printf("+-------------------------------------------------------------------------------+\n");
}

void setRoomPricing() {
    struct Room list[100];
    int count = 0, targetNo, idx = -1;
    float newPrice, newDiscount;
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
        printf("  [!] No rooms found! Ask Admin to add rooms first.\n");
        pauseScreen();
        return;
    }

    viewAllRooms();
    printf("  Enter Room Number to Update Price/Discount: ");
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

    printf("  Current Rate: %.2f BDT | Current Discount: %.1f%%\n",
           list[idx].price, list[idx].discount);

    printf("  New Rate per Night (BDT): ");
    if (scanf("%f", &newPrice) != 1 || newPrice <= 0) {
        clearBuffer();
        printf("  [!] Price must be greater than 0.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    printf("  New Seasonal Discount (0 - 100%%): ");
    if (scanf("%f", &newDiscount) != 1 || newDiscount < 0 || newDiscount > 100) {
        clearBuffer();
        printf("  [!] Discount must be between 0 and 100.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    list[idx].price = newPrice;
    list[idx].discount = newDiscount;

    fp = fopen(ROOMS_FILE, "w");
    if (fp == NULL) {
        printf("  [!] Error: Could not update %s.\n", ROOMS_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "RoomNo,Type,Price,Discount,Status\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%d,%.2f,%.2f,%d\n",
                list[i].roomNo, list[i].type, list[i].price,
                list[i].discount, list[i].status);
    }
    fclose(fp);

    printf("  [+] Room %d updated: %.2f BDT/night with %.1f%% discount.\n",
           targetNo, newPrice, newDiscount);
    pauseScreen();
}

void updateRoomStatus() {
    struct Room list[100];
    int count = 0, targetNo, idx = -1, statusChoice;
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
        printf("  [!] No rooms available to update!\n");
        pauseScreen();
        return;
    }

    viewAllRooms();
    printf("  Enter Room Number to Change Status: ");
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
        printf("  [!] Room %d is currently %s! Cannot change status manually.\n",
               targetNo, getRoomStatusName(list[idx].status));
        pauseScreen();
        return;
    }

    printf("  Set New Status (1.Available  2.Maintenance): ");
    if (scanf("%d", &statusChoice) != 1 || (statusChoice != 1 && statusChoice != 2)) {
        clearBuffer();
        printf("  [!] Invalid option! Pick 1 or 2.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    list[idx].status = (statusChoice == 1) ? 1 : 4;

    fp = fopen(ROOMS_FILE, "w");
    if (fp == NULL) {
        printf("  [!] Error: Could not update %s.\n", ROOMS_FILE);
        pauseScreen();
        return;
    }

    fprintf(fp, "RoomNo,Type,Price,Discount,Status\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%d,%.2f,%.2f,%d\n",
                list[i].roomNo, list[i].type, list[i].price,
                list[i].discount, list[i].status);
    }
    fclose(fp);

    printf("  [+] Room %d is now marked as %s.\n",
           targetNo, getRoomStatusName(list[idx].status));
    pauseScreen();
}

void managerDashboard(char email[]) {
    int choice, res;

    while (1) {
        printf("\n====================================================\n");
        printf("  MANAGER DASHBOARD | %s\n", email);
        printf("====================================================\n");
        printf("  1. View All Rooms\n");
         printf("  2. Set Room Price & Seasonal Discount\n");
        printf("  3. Update Room Status (Available / Maintenance)\n");
        printf("  4. View All Bookings\n");
        printf("  5. View Reports\n");
        printf("  6. Logout\n");
        printf("----------------------------------------------------\n");
        printf("  Choice: ");

        res = scanf("%d", &choice);
        if (res == EOF) break;
        if (res != 1) {
            clearBuffer();
            printf("  [!] Numbers only, Manager!\n");
            continue;
        }
        clearBuffer();

        if (choice == 1) { viewAllRooms(); pauseScreen(); }
        else if (choice == 2) setRoomPricing();
        else if (choice == 3) updateRoomStatus();
        else if (choice == 4) { viewAllBookings(); pauseScreen(); }
        else if (choice == 5) { viewReports(); pauseScreen(); }
        else if (choice == 6) {
            printf("  Logging out... Operations look smooth today!\n");
            break;
        } else {
            printf("  [!] Pick a number between 1 and 6.\n");
        }
    }
}
