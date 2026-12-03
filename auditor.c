
#include "hrms.h"

void viewCheckoutHistory() {
    struct Booking b;
    char header[256];
    int count = 0;
    float totalRevenue = 0.0f;

    FILE *fp = fopen(BOOKINGS_FILE, "r");
    if (fp == NULL) {
        printf("  [!] Could not open %s.\n", BOOKINGS_FILE);
        pauseScreen();
        return;
    }

    fgets(header, sizeof(header), fp);

    printf("\n+------------------------------------------------------------------+\n");
    printf("|                  COMPLETED CHECKOUT AUDIT LOG                    |\n");
    printf("+------+------+--------------------+--------+----------------------+\n");
    printf("| ID   | Room | Guest Name         | Nights | Paid Amount (BDT)    |\n");
    printf("+------+------+--------------------+--------+----------------------+\n");

    while (fscanf(fp, " %d,%d,%49[^,],%19[^,],%d,%f,%d",
                  &b.bookingId, &b.roomNo, b.guestName, b.phone,
                  &b.nights, &b.totalBill, &b.status) == 7) {
        if (b.status == 3) {
            printf("| %-4d | %-4d | %-18.18s | %-6d | %20.2f |\n",
                   b.bookingId, b.roomNo, b.guestName, b.nights, b.totalBill);
            totalRevenue += b.totalBill;
            count++;
        }
    }
    fclose(fp);

    if (count == 0) {
        printf("|   No completed check-outs yet! The cash register is still quiet. |\n");
    }
    printf("+------------------------------------------------------------------+\n");
    printf("  Completed Check-outs: %d | Verified Revenue: %.2f BDT\n", count, totalRevenue);
    pauseScreen();
}

void auditorDashboard(char email[]) {
    int choice, res;

    while (1) {
        printf("\n====================================================\n");
        printf("  AUDITOR DASHBOARD | %s\n", email);
        printf("====================================================\n");
        printf("  1. View Financial & Occupancy Reports\n");
        printf("  2. View Completed Checkout History\n");
        printf("  3. Logout\n");
        printf("----------------------------------------------------\n");
        printf("  Choice: ");

        res = scanf("%d", &choice);
        if (res == EOF) break;
        if (res != 1) {
            clearBuffer();
            printf("  [!] Numbers only, please!\n");
            continue;
        }
        clearBuffer();

        if (choice == 1) { viewReports(); pauseScreen(); }
        else if (choice == 2) viewCheckoutHistory();
        else if (choice == 3) {
            printf("  Logging out... Numbers look safe and sound!\n");
            break;
        } else {
            printf("  [!] Pick a number between 1 and 3.\n");
        }
    }
}
