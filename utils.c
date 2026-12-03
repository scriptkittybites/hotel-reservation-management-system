
#include "hrms.h"

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseScreen() {
    printf("\n  Press Enter to continue...");
    clearBuffer();
}

void readLine(char str[], int size) {
    if (fgets(str, size, stdin) != NULL) {
        if (strchr(str, '\n') == NULL) {
            clearBuffer();
        } else {
            str[strcspn(str, "\n")] = '\0';
        }
    } else {
        str[0] = '\0';
    }
}

void readPassword(char pass[], int size, const char prompt[]) {
    int i = 0, ch, show = 0;
    printf("%s", prompt);

    while (1) {
        ch = _getch();

        if (ch == 13 || ch == 10) {
            pass[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 0 || ch == 224) {
            _getch();
        } else if (ch == 9) {
            show = !show;
            printf("\r%s", prompt);
            for (int j = 0; j < i; j++) {
                printf("%c", show ? pass[j] : '*');
            }
        } else if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (ch >= 32 && ch <= 126 && i < size - 1) {
            pass[i++] = (char)ch;
            printf("%c", show ? (char)ch : '*');
        }
    }
}

void hashPassword(const char pass[], char outHex[]) {
    unsigned long hash = 5381;
    const char *salt = "HRMS26";

    for (int i = 0; salt[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + (unsigned char)salt[i];
    }
    for (int i = 0; pass[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + (unsigned char)pass[i];
    }

    sprintf(outHex, "%08lx", hash);
}

void ensureCSVFile(const char filename[], const char header[]) {
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        fseek(fp, 0, SEEK_END);
        long size = ftell(fp);
        fclose(fp);
        if (size > 0) return;
    }

    fp = fopen(filename, "w");
    if (fp != NULL) {
        fprintf(fp, "%s\n", header);
        fclose(fp);
    }
}

void initAllFiles() {
    ensureCSVFile(USERS_FILE, "Role,Email,PasswordHash,Question,Answer");
    ensureCSVFile(ROOMS_FILE, "RoomNo,Type,Price,Discount,Status");
    ensureCSVFile(BOOKINGS_FILE, "BookingID,RoomNo,GuestName,Phone,Nights,TotalBill,Status");
}

const char* getRoleName(int role) {
    if (role == 1) return "Admin";
    if (role == 2) return "Manager";
    if (role == 3) return "Receptionist";
    if (role == 4) return "Auditor";
    return "Unknown";
}

const char* getRoomTypeName(int type) {
    if (type == 1) return "Single";
    if (type == 2) return "Double";
    if (type == 3) return "Suite";
    return "Unknown";
}

const char* getRoomStatusName(int status) {
    if (status == 1) return "Available";
    if (status == 2) return "Booked";
    if (status == 3) return "Checked-in";
    if (status == 4) return "Maintenance";
    return "Unknown";
}

const char* getBookingStatusName(int status) {
    if (status == 1) return "Booked";
    if (status == 2) return "Checked-in";
    if (status == 3) return "Checked-out";
    if (status == 4) return "Cancelled";
    return "Unknown";
}

void viewAllRooms() {
    struct Room r;
    char header[256];
    int count = 0;

    FILE *fp = fopen(ROOMS_FILE, "r");
    if (fp == NULL) {
        printf("  [!] Could not open %s.\n", ROOMS_FILE);
        return;
    }

    fgets(header, sizeof(header), fp);

    printf("\n+--------------------------------------------------------------+\n");
    printf("| Room No | Type     | Rate/Night | Discount | Status          |\n");
    printf("+--------------------------------------------------------------+\n");

    while (fscanf(fp, " %d,%d,%f,%f,%d",
                  &r.roomNo, &r.type, &r.price, &r.discount, &r.status) == 5) {
        printf("| %-7d | %-8s | %10.2f | %7.1f%% | %-15s |\n",
               r.roomNo, getRoomTypeName(r.type), r.price, r.discount,
               getRoomStatusName(r.status));
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("|   No rooms added yet! Looks like we're selling invisible beds|\n");
    }
    printf("+--------------------------------------------------------------+\n");
}

void viewReports() {
    struct Room r;
    struct Booking b;
    char header[256];

    int totalRooms = 0, avail = 0, booked = 0, checkedIn = 0, maint = 0;
    int totalBookings = 0, completed = 0, cancelled = 0;
    float totalRevenue = 0.0f;

    FILE *fp = fopen(ROOMS_FILE, "r");
    if (fp != NULL) {
        fgets(header, sizeof(header), fp);
        while (fscanf(fp, " %d,%d,%f,%f,%d",
                      &r.roomNo, &r.type, &r.price, &r.discount, &r.status) == 5) {
            totalRooms++;
            if (r.status == 1) avail++;
            else if (r.status == 2) booked++;
            else if (r.status == 3) checkedIn++;
            else if (r.status == 4) maint++;
        }
        fclose(fp);
    }

    fp = fopen(BOOKINGS_FILE, "r");
    if (fp != NULL) {
        fgets(header, sizeof(header), fp);
        while (fscanf(fp, " %d,%d,%49[^,],%19[^,],%d,%f,%d",
                      &b.bookingId, &b.roomNo, b.guestName, b.phone,
                      &b.nights, &b.totalBill, &b.status) == 7) {
            totalBookings++;
            if (b.status == 3) {
                completed++;
                totalRevenue += b.totalBill;
            } else if (b.status == 4) {
                cancelled++;
            }
        }
        fclose(fp);
    }

    float occupancy = (totalRooms > 0) ? ((float)(booked + checkedIn) / totalRooms) * 100.0f : 0.0f;

    printf("\n+------------------------------------------------+\n");
    printf("|        HOTEL OCCUPANCY & REVENUE REPORT        |\n");
    printf("+------------------------------------------------+\n");
    printf("  Total Rooms          : %d\n", totalRooms);
    printf("  Available Rooms      : %d\n", avail);
    printf("  Booked Rooms         : %d\n", booked);
    printf("  Checked-in Rooms     : %d\n", checkedIn);
    printf("  Under Maintenance    : %d\n", maint);
    printf("  Occupancy Rate       : %.1f%%\n", occupancy);
    printf("--------------------------------------------------\n");
    printf("  Total Bookings       : %d\n", totalBookings);
    printf("  Completed Check-outs : %d\n", completed);
    printf("  Cancelled Bookings   : %d\n", cancelled);
    printf("  Total Revenue        : %.2f BDT\n", totalRevenue);
    printf("+------------------------------------------------+\n");
}
