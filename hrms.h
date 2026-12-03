#ifndef HRMS_H
#define HRMS_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define USERS_FILE    "users.csv"
#define ROOMS_FILE    "rooms.csv"
#define BOOKINGS_FILE "bookings.csv"

struct User {
    int role;
    char email[50];
    char password[30];
    char question[100];
    char answer[50];
};

struct Room {
    int roomNo;
    int type;
    float price;
    float discount;
    int status;
};

struct Booking {
    int bookingId;
    int roomNo;
    char guestName[50];
    char phone[20];
    int nights;
    float totalBill;
    int status;
};

void clearBuffer();
void pauseScreen();
void readLine(char str[], int size);
void readPassword(char pass[], int size, const char prompt[]);
void hashPassword(const char pass[], char outHex[]);
void ensureCSVFile(const char filename[], const char header[]);
void initAllFiles();

const char* getRoleName(int role);
const char* getRoomTypeName(int type);
const char* getRoomStatusName(int status);
const char* getBookingStatusName(int status);

void viewAllRooms();
void viewReports();

void registerUser();
void loginUser();
void forgotPassword();

void adminDashboard(char email[]);
void managerDashboard(char email[]);
void receptionistDashboard(char email[]);
void auditorDashboard(char email[]);

#endif
