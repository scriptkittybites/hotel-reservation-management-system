# 🏨 Hotel Reservation Management System (HRMS)

A modular, console-based **Hotel Reservation Management System** written in **C** for structured programming lab demonstration. The system implements Role-Based Access Control (RBAC), salted DJB2 password hashing, masked password input, CSV file persistence, automated data backup, and text invoice generation.

---

## ✨ Key Features

- **Modular 8-File Architecture:** Clean separation of concerns across header, authentication, utility, and role-specific modules.
- **Role-Based Access Control (RBAC):** Dedicated dashboards and permissions for **Admin**, **Manager**, **Receptionist**, and **Auditor**.
- **Security & Input Validation:**
  - Salted **DJB2** password hashing (`HRMS26` salt) stored in `users.csv` (no plaintext passwords).
  - Real-time password masking (`*`) using `_getch()` with `Tab` key visibility toggle.
  - Strict email domain validation (`@gmail.com` / `@diu.edu.bd`), password strength rules, and 3-attempt login lockout with security-question recovery.
- **Persistent CSV Storage:** Automatic initialization and synchronization across `users.csv`, `rooms.csv`, and `bookings.csv`.
- **Front-Desk & Billing Workflow:** Auto-incrementing Booking IDs (`1001+`), active guest protection, discount & 15% VAT calculation, and automated `.txt` invoice generation upon check-out.
- **Data Backup Engine:** One-click CSV backup generation from the Admin dashboard.

---

## 📂 Project Structure

| File | Responsibility |
| :--- | :--- |
| `hrms.h` | Shared `struct` definitions (`User`, `Room`, `Booking`), macros, constants, and function prototypes |
| `main.c` | Program entry point, CSV initialization, and main authentication menu |
| `utils.c` | Safe input helpers, `_getch()` password reader, DJB2 hash generator, and shared display/report helpers |
| `auth.c` | Staff registration, role-based login, attempt tracking, and password recovery |
| `admin.c` | Hardcoded Admin controls, room creation/management, user list view, and CSV backup engine |
| `manager.c` | Operational room status and discount management |
| `receptionist.c` | Room availability check, reservation creation, check-in, check-out, and `.txt` invoice generator |
| `auditor.c` | Read-only audit summaries and revenue/record verification |

---

## 👥 User Roles & Access

1. **Admin:** System-level control (hardcoded credentials), manages rooms, views registered staff, and creates data backups.
2. **Manager:** Updates room discounts and operational room states.
3. **Receptionist:** Handles guest bookings, check-ins, check-outs, and invoice generation.
4. **Auditor:** Views financial reports and verifies completed booking records.

---

## 🛠️ How to Build & Run (Code::Blocks / GCC)

### Using Code::Blocks (Windows)
1. Clone or download this repository.
2. Open `HRMS_Project.cbp` in **Code::Blocks**.
3. Click **Build → Rebuild** (`0 error(s), 0 warning(s)`).
4. Press **F9** (Build and Run).

### Using GCC (Terminal)
```bash
gcc main.c utils.c auth.c admin.c manager.c receptionist.c auditor.c -o hrms
./hrms