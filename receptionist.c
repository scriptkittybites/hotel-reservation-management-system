
#include "hrms.h"

int isValidPhone(const char phone[]) {
    if (strlen(phone) != 11) return 0;
    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)phone[i])) return 0;
    }
    return 1;
}

int loadRooms(struct Room list[], int max) {
    FILE *fp = fopen(ROOMS_FILE, "r");
    if (fp == NULL) return 0;

    char header[256];
    int count = 0;
    fgets(header, sizeof(header), fp);

    while (count < max && fscanf(fp, " %d,%d,%f,%f,%d",
                                 &list[count].roomNo, &list[count].type,
                                 &list[count].price, &list[count].discount,
                                 &list[count].status) == 5) {
        count++;
    }
    fclose(fp);
    return count;
}

int saveRooms(struct Room list[], int count) {
    FILE *fp = fopen(ROOMS_FILE, "w");
    if (fp == NULL) return 0;

    fprintf(fp, "RoomNo,Type,Price,Discount,Status\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%d,%.2f,%.2f,%d\n",
                list[i].roomNo, list[i].type, list[i].price,
                list[i].discount, list[i].status);
    }
    fclose(fp);
    return 1;
}

int loadBookings(struct Booking list[], int max) {
    FILE *fp = fopen(BOOKINGS_FILE, "r");
    if (fp == NULL) return 0;

    char header[256];
    int count = 0;
    fgets(header, sizeof(header), fp);

    while (count < max && fscanf(fp, " %d,%d,%49[^,],%19[^,],%d,%f,%d",
                                 &list[count].bookingId, &list[count].roomNo,
                                 list[count].guestName, list[count].phone,
                                 &list[count].nights, &list[count].totalBill,
                                 &list[count].status) == 7) {
        count++;
    }
    fclose(fp);
    return count;
}

int saveBookings(struct Booking list[], int count) {
    FILE *fp = fopen(BOOKINGS_FILE, "w");
    if (fp == NULL) return 0;

    fprintf(fp, "BookingID,RoomNo,GuestName,Phone,Nights,TotalBill,Status\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%d,%s,%s,%d,%.2f,%d\n",
                list[i].bookingId, list[i].roomNo, list[i].guestName,
                list[i].phone, list[i].nights, list[i].totalBill,
                list[i].status);
    }
    fclose(fp);
    return 1;
}

void checkRoomAvailability() {
    struct Room rooms[100];
    int count = loadRooms(rooms, 100);
    int filter, found = 0;

    printf("\n+--------------------------------------------------+\n");
    printf("|             CHECK ROOM AVAILABILITY              |\n");
    printf("+--------------------------------------------------+\n");
    printf("  Filter (0.All  1.Single  2.Double  3.Suite): ");

    if (scanf("%d", &filter) != 1 || filter < 0 || filter > 3) {
        clearBuffer();
        printf("  [!] Invalid filter! Pick 0 to 3.\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    printf("\n+--------------------------------------------------+\n");
    printf("| Room No | Type     | Rate/Night | Discount       |\n");
    printf("+--------------------------------------------------+\n");

    for (int i = 0; i < count; i++) {
        if (rooms[i].status == 1 && (filter == 0 || rooms[i].type == filter)) {
            printf("| %-7d | %-8s | %10.2f | %13.1f%% |\n",
                   rooms[i].roomNo, getRoomTypeName(rooms[i].type),
                   rooms[i].price, rooms[i].discount);
            found++;
        }
    }

    if (found == 0) {
        printf("|   No available rooms found! Full house today!    |\n");
    }
    printf("+--------------------------------------------------+\n");
    pauseScreen();
}

void createReservation() {
    struct Room rooms[100];
    struct Booking bookings[200];
    struct Booking b;
    int rCount = loadRooms(rooms, 100);
    int bCount = loadBookings(bookings, 200);
    int availCount = 0, roomIdx = -1, maxId = 1000;

    printf("\n+--------------------------------------------------+\n");
    printf("|                CREATE RESERVATION                |\n");
    printf("+--------------------------------------------------+\n");

    printf("\n  Available Rooms:\n");
    printf("  +---------+----------+------------+----------+\n");
    printf("  | Room No | Type     | Rate/Night | Discount |\n");
    printf("  +---------+----------+------------+----------+\n");
    for (int i = 0; i < rCount; i++) {
        if (rooms[i].status == 1) {
            printf("  | %-7d | %-8s | %10.2f | %7.1f%% |\n",
                   rooms[i].roomNo, getRoomTypeName(rooms[i].type),
                   rooms[i].price, rooms[i].discount);
            availCount++;
        }
    }
    printf("  +---------+----------+------------+----------+\n");

    if (availCount == 0) {
        printf("  [!] No rooms available right now! Try again later.\n");
        pauseScreen();
        return;
    }

    printf("\n  Enter Room Number to Book: ");
    if (scanf("%d", &b.roomNo) != 1) {
        clearBuffer();
        printf("  [!] Invalid room number!\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    for (int i = 0; i < rCount; i++) {
        if (rooms[i].roomNo == b.roomNo) {
            roomIdx = i;
            break;
        }
    }

    if (roomIdx == -1) {
        printf("  [!] Room %d does not exist!\n", b.roomNo);
        pauseScreen();
        return;
    }

    if (rooms[roomIdx].status != 1) {
        printf("  [!] Room %d is currently %s! Cannot book.\n",
               b.roomNo, getRoomStatusName(rooms[roomIdx].status));
        pauseScreen();
        return;
    }

    printf("  Guest Full Name: ");
    readLine(b.guestName, sizeof(b.guestName));
    if (strlen(b.guestName) == 0 || strchr(b.guestName, ',') != NULL) {
        printf("  [!] Name cannot be empty or contain commas.\n");
        pauseScreen();
        return;
    }

    printf("  Phone Number (11 digits): ");
    readLine(b.phone, sizeof(b.phone));
    if (!isValidPhone(b.phone)) {
        printf("  [!] Invalid phone! Enter exactly 11 digits (e.g., 01712345678).\n");
        pauseScreen();
        return;
    }

    printf("  Number of Nights: ");
    if (scanf("%d", &b.nights) != 1 || b.nights < 1) {
        clearBuffer();
        printf("  [!] Stay must be at least 1 night!\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    for (int i = 0; i < bCount; i++) {
        if (bookings[i].bookingId > maxId) {
            maxId = bookings[i].bookingId;
        }
    }
    b.bookingId = maxId + 1;

    float base = rooms[roomIdx].price * b.nights;
    float disc = base * (rooms[roomIdx].discount / 100.0f);
    float sub = base - disc;
    float vat = sub * 0.15f;
    b.totalBill = sub + vat;
    b.status = 1;

    rooms[roomIdx].status = 2;
    if (!saveRooms(rooms, rCount)) {
        printf("  [!] Error updating %s.\n", ROOMS_FILE);
        pauseScreen();
        return;
    }

    FILE *fp = fopen(BOOKINGS_FILE, "a");
    if (fp == NULL) {
        printf("  [!] Error saving to %s.\n", BOOKINGS_FILE);
        pauseScreen();
        return;
    }
    fprintf(fp, "%d,%d,%s,%s,%d,%.2f,%d\n",
            b.bookingId, b.roomNo, b.guestName, b.phone,
            b.nights, b.totalBill, b.status);
    fclose(fp);

    printf("----------------------------------------------------\n");
    printf("  [+] Reservation Confirmed! Booking ID: B-%d\n", b.bookingId);
    printf("  [+] Room %d is now BOOKED for %s.\n", b.roomNo, b.guestName);
    printf("  [+] Estimated Bill (incl. VAT): %.2f BDT\n", b.totalBill);
    pauseScreen();
}

void checkInGuest() {
    struct Room rooms[100];
    struct Booking bookings[200];
    int rCount = loadRooms(rooms, 100);
    int bCount = loadBookings(bookings, 200);
    int pending = 0, targetId, bIdx = -1;

    printf("\n+--------------------------------------------------+\n");
    printf("|                  CHECK-IN GUEST                  |\n");
    printf("+--------------------------------------------------+\n");

    printf("  Pending Booked Reservations:\n");
    printf("  +------+------+--------------------+-------------+\n");
    printf("  | ID   | Room | Guest Name         | Phone       |\n");
    printf("  +------+------+--------------------+-------------+\n");
    for (int i = 0; i < bCount; i++) {
        if (bookings[i].status == 1) {
            printf("  | %-4d | %-4d | %-18.18s | %-11s |\n",
                   bookings[i].bookingId, bookings[i].roomNo,
                   bookings[i].guestName, bookings[i].phone);
            pending++;
        }
    }
    printf("  +------+------+--------------------+-------------+\n");

    if (pending == 0) {
        printf("  [!] No pending bookings waiting for check-in.\n");
        pauseScreen();
        return;
    }

    printf("\n  Enter Booking ID to Check-in (e.g., 1001): ");
    if (scanf("%d", &targetId) != 1) {
        clearBuffer();
        printf("  [!] Invalid Booking ID!\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    for (int i = 0; i < bCount; i++) {
        if (bookings[i].bookingId == targetId && bookings[i].status == 1) {
            bIdx = i;
            break;
        }
    }

    if (bIdx == -1) {
        printf("  [!] Active booking ID %d not found!\n", targetId);
        pauseScreen();
        return;
    }

    bookings[bIdx].status = 2;
    for (int i = 0; i < rCount; i++) {
        if (rooms[i].roomNo == bookings[bIdx].roomNo) {
            rooms[i].status = 3;
            break;
        }
    }

    saveBookings(bookings, bCount);
    saveRooms(rooms, rCount);

    printf("----------------------------------------------------\n");
    printf("  [+] %s checked into Room %d! Hand over the keys.\n",
           bookings[bIdx].guestName, bookings[bIdx].roomNo);
    pauseScreen();
}

void checkOutAndInvoice() {
    struct Room rooms[100];
    struct Booking bookings[200];
    int rCount = loadRooms(rooms, 100);
    int bCount = loadBookings(bookings, 200);
    int active = 0, targetId, bIdx = -1, rIdx = -1;

    printf("\n+--------------------------------------------------+\n");
    printf("|           CHECK-OUT & GENERATE INVOICE           |\n");
    printf("+--------------------------------------------------+\n");

    printf("  Currently Checked-in Guests:\n");
    printf("  +------+------+--------------------+--------+\n");
    printf("  | ID   | Room | Guest Name         | Nights |\n");
    printf("  +------+------+--------------------+--------+\n");
    for (int i = 0; i < bCount; i++) {
        if (bookings[i].status == 2) {
            printf("  | %-4d | %-4d | %-18.18s | %-6d |\n",
                   bookings[i].bookingId, bookings[i].roomNo,
                   bookings[i].guestName, bookings[i].nights);
            active++;
        }
    }
    printf("  +------+------+--------------------+--------+\n");

    if (active == 0) {
        printf("  [!] No checked-in guests right now!\n");
        pauseScreen();
        return;
    }

    printf("\n  Enter Booking ID for Check-out: ");
    if (scanf("%d", &targetId) != 1) {
        clearBuffer();
        printf("  [!] Invalid Booking ID!\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    for (int i = 0; i < bCount; i++) {
        if (bookings[i].bookingId == targetId && bookings[i].status == 2) {
            bIdx = i;
            break;
        }
    }

    if (bIdx == -1) {
        printf("  [!] Checked-in booking ID %d not found!\n", targetId);
        pauseScreen();
        return;
    }

    for (int i = 0; i < rCount; i++) {
        if (rooms[i].roomNo == bookings[bIdx].roomNo) {
            rIdx = i;
            break;
        }
    }

    float rate = (rIdx != -1) ? rooms[rIdx].price : 0.0f;
    float discPercent = (rIdx != -1) ? rooms[rIdx].discount : 0.0f;
    const char *typeName = (rIdx != -1) ? getRoomTypeName(rooms[rIdx].type) : "Room";

    float base = rate * bookings[bIdx].nights;
    float discAmt = base * (discPercent / 100.0f);
    float afterDisc = base - discAmt;
    float vatAmt = afterDisc * 0.15f;
    float grandTotal = afterDisc + vatAmt;

    bookings[bIdx].totalBill = grandTotal;
    bookings[bIdx].status = 3;
    if (rIdx != -1) {
        rooms[rIdx].status = 1;
    }

    saveBookings(bookings, bCount);
    saveRooms(rooms, rCount);

    printf("\n====================================================\n");
    printf("               HOTEL CHECKOUT INVOICE               \n");
    printf("====================================================\n");
    printf("  Booking ID    : B-%d\n", bookings[bIdx].bookingId);
    printf("  Guest Name    : %s\n", bookings[bIdx].guestName);
    printf("  Phone Number  : %s\n", bookings[bIdx].phone);
    printf("  Room No       : %d (%s)\n", bookings[bIdx].roomNo, typeName);
    printf("  Stay Duration : %d Night(s)\n", bookings[bIdx].nights);
    printf("----------------------------------------------------\n");
    printf("  Base Charge (%d x %.2f) : %10.2f BDT\n", bookings[bIdx].nights, rate, base);
    printf("  Discount (%.1f%%)          : -%9.2f BDT\n", discPercent, discAmt);
    printf("  VAT (15%%)                : +%9.2f BDT\n", vatAmt);
    printf("----------------------------------------------------\n");
    printf("  GRAND TOTAL PAYABLE      : %10.2f BDT\n", grandTotal);
    printf("====================================================\n");

    char fileName[40];
    sprintf(fileName, "Invoice_%d.txt", bookings[bIdx].bookingId);
    FILE *inv = fopen(fileName, "w");
    if (inv != NULL) {
        fprintf(inv, "====================================================\n");
        fprintf(inv, "               HOTEL CHECKOUT INVOICE               \n");
        fprintf(inv, "====================================================\n");
        fprintf(inv, "  Booking ID    : B-%d\n", bookings[bIdx].bookingId);
        fprintf(inv, "  Guest Name    : %s\n", bookings[bIdx].guestName);
        fprintf(inv, "  Phone Number  : %s\n", bookings[bIdx].phone);
        fprintf(inv, "  Room No       : %d (%s)\n", bookings[bIdx].roomNo, typeName);
        fprintf(inv, "  Stay Duration : %d Night(s)\n", bookings[bIdx].nights);
        fprintf(inv, "----------------------------------------------------\n");
        fprintf(inv, "  Base Charge (%d x %.2f) : %10.2f BDT\n", bookings[bIdx].nights, rate, base);
        fprintf(inv, "  Discount (%.1f%%)          : -%9.2f BDT\n", discPercent, discAmt);
        fprintf(inv, "  VAT (15%%)                : +%9.2f BDT\n", vatAmt);
        fprintf(inv, "----------------------------------------------------\n");
        fprintf(inv, "  GRAND TOTAL PAYABLE      : %10.2f BDT\n", grandTotal);
        fprintf(inv, "====================================================\n");
        fclose(inv);
        printf("  [+] Receipt saved to %s\n", fileName);
    }

    printf("  [+] Room %d is now AVAILABLE. Hope they leave a 5-star review!\n",
           bookings[bIdx].roomNo);
    pauseScreen();
}

void cancelReservation() {
    struct Room rooms[100];
    struct Booking bookings[200];
    int rCount = loadRooms(rooms, 100);
    int bCount = loadBookings(bookings, 200);
    int pending = 0, targetId, bIdx = -1;

    printf("\n+--------------------------------------------------+\n");
    printf("|                CANCEL RESERVATION                |\n");
    printf("+--------------------------------------------------+\n");

    printf("  Cancellable (Booked) Reservations:\n");
    printf("  +------+------+--------------------+-------------+\n");
    printf("  | ID   | Room | Guest Name         | Phone       |\n");
    printf("  +------+------+--------------------+-------------+\n");
    for (int i = 0; i < bCount; i++) {
        if (bookings[i].status == 1) {
            printf("  | %-4d | %-4d | %-18.18s | %-11s |\n",
                   bookings[i].bookingId, bookings[i].roomNo,
                   bookings[i].guestName, bookings[i].phone);
            pending++;
        }
    }
    printf("  +------+------+--------------------+-------------+\n");

    if (pending == 0) {
        printf("  [!] No active booked reservations to cancel.\n");
        pauseScreen();
        return;
    }

    printf("\n  Enter Booking ID to Cancel: ");
    if (scanf("%d", &targetId) != 1) {
        clearBuffer();
        printf("  [!] Invalid Booking ID!\n");
        pauseScreen();
        return;
    }
    clearBuffer();

    for (int i = 0; i < bCount; i++) {
        if (bookings[i].bookingId == targetId && bookings[i].status == 1) {
            bIdx = i;
            break;
        }
    }

    if (bIdx == -1) {
        printf("  [!] Booked reservation ID %d not found!\n", targetId);
        pauseScreen();
        return;
    }

    bookings[bIdx].status = 4;
    for (int i = 0; i < rCount; i++) {
        if (rooms[i].roomNo == bookings[bIdx].roomNo) {
            rooms[i].status = 1;
            break;
        }
    }

    saveBookings(bookings, bCount);
    saveRooms(rooms, rCount);

    printf("----------------------------------------------------\n");
    printf("  [+] Booking B-%d cancelled. Room %d is AVAILABLE again.\n",
           targetId, bookings[bIdx].roomNo);
    pauseScreen();
}

void receptionistDashboard(char email[]) {
    int choice, res;

    while (1) {
        printf("\n====================================================\n");
        printf("  RECEPTIONIST DASHBOARD | %s\n", email);
        printf("====================================================\n");
        printf("  1. Check Room Availability\n");
        printf("  2. Create Reservation\n");
        printf("  3. Check-in Guest\n");
        printf("  4. Check-out & Generate Invoice\n");
        printf("  5. Cancel Reservation\n");
        printf("  6. Logout\n");
        printf("----------------------------------------------------\n");
        printf("  Choice: ");

        res = scanf("%d", &choice);
        if (res == EOF) break;
        if (res != 1) {
            clearBuffer();
            printf("  [!] That's not a number!\n");
            continue;
        }
        clearBuffer();

        if (choice == 1) checkRoomAvailability();
        else if (choice == 2) createReservation();
        else if (choice == 3) checkInGuest();
        else if (choice == 4) checkOutAndInvoice();
        else if (choice == 5) cancelReservation();
        else if (choice == 6) {
            printf("  Logging out... Front desk closed for now!\n");
            break;
        } else {
            printf("  [!] Pick a number between 1 and 6.\n");
        }
    }
}
