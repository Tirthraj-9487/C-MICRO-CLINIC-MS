/* Sageleaf Clinic - Hospital Management System */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_LINE    256

/* Structures */

struct User {
    char username[30];
    char password[30];
    char role[15];   /* Admin, Doctor, Nurse, Patient */
    int  linkedId;
    char fullName[50];
};

struct Patient {
    int  id;
    char name[50];
    int  age;
    char gender[10];
    char phone[20];
};

struct Doctor {
    int   id;
    char  name[50];
    char  specialization[50];
    float fee;
    char  schedule[40];
    char  status[15]; /* Available or Unavailable */
};

struct Appointment {
    int  id;
    int  patientId;
    int  doctorId;
    char date[15];    /* DD/MM/YYYY */
    char time[10];    /* HH:MM */
    char status[15];  /* Scheduled, Rescheduled, Completed, Cancelled */
};

struct Bill {
    int   billId;
    int   patientId;
    float consultFee;
    float medicineFee;
    float total;
    char  status[15]; /* Paid or Pending */
};

/* Input helper functions */

void removeNewline(char *text) {
    int len = (int)strlen(text);
    while (len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r')) {
        text[len - 1] = '\0';
        len--;
    }
}

void readText(const char *label, char *buffer, int size) {
    printf("%s", label);
    if (fgets(buffer, size, stdin) != NULL) {
        removeNewline(buffer);
    } else {
        buffer[0] = '\0';
    }
}

int readNumber(const char *label) {
    char temp[32];
    readText(label, temp, sizeof(temp));
    return atoi(temp);
}

float readAmount(const char *label) {
    char temp[32];
    readText(label, temp, sizeof(temp));
    return (float)atof(temp);
}

int isValidPhone(const char *phone) {
    int i, start = 3, digits = 0;
    if (strncmp(phone, "+91", 3) != 0) return 0;
    if (phone[3] == ' ') start = 4;
    for (i = start; phone[i] != '\0'; i++) {
        if (phone[i] < '0' || phone[i] > '9') return 0;
        digits++;
    }
    return digits == 10;
}

void readPhone(char *buffer, int size) {
    while (1) {
        readText("Mobile Number (+91 9876543210): ", buffer, size);
        if (isValidPhone(buffer)) return;
        printf("Invalid format. Enter +91 followed by exact 10 digits.\n");
    }
}

/* File load and save functions using structs */

int loadUsers(struct User list[]) {
    FILE *fp = fopen("users.txt", "r");
    char line[MAX_LINE];
    int count = 0;

    if (fp == NULL) return 0;

    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL) {
        removeNewline(line);
        if (sscanf(line, "%29[^|]|%29[^|]|%14[^|]|%d|%49[^\n]",
                   list[count].username, list[count].password, list[count].role,
                   &list[count].linkedId, list[count].fullName) == 5) {
            count++;
        }
    }
    fclose(fp);
    return count;
}

void saveUsers(struct User list[], int count) {
    FILE *fp = fopen("users.txt", "w");
    int i;
    if (fp == NULL) return;
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%s|%d|%s\n",
                list[i].username, list[i].password, list[i].role,
                list[i].linkedId, list[i].fullName);
    }
    fclose(fp);
}

void normalizePhone(char *phone) {
    char digits[20];
    int i, start = 0, d = 0;

    if (strncmp(phone, "+91", 3) == 0) {
        start = 3;
    } else if (strncmp(phone, "91", 2) == 0 && strlen(phone) > 10) {
        start = 2;
    }

    for (i = start; phone[i] != '\0' && d < 15; i++) {
        if (phone[i] >= '0' && phone[i] <= '9') {
            digits[d++] = phone[i];
        }
    }
    digits[d] = '\0';

    if (d > 10) {
        memmove(digits, digits + (d - 10), 11);
    } else {
        if (d == 0) digits[d++] = '9';
        while (d < 10) digits[d++] = '0';
        digits[d] = '\0';
    }

    sprintf(phone, "+91 %s", digits);
}

void savePatients(struct Patient list[], int count) {
    FILE *fp = fopen("patients.txt", "w");
    int i;
    if (fp == NULL) return;
    for (i = 0; i < count; i++) {
        if (!isValidPhone(list[i].phone)) {
            normalizePhone(list[i].phone);
        }
        fprintf(fp, "%d|%s|%d|%s|%s\n",
                list[i].id, list[i].name, list[i].age, list[i].gender, list[i].phone);
    }
    fclose(fp);
}

int loadPatients(struct Patient list[]) {
    FILE *fp = fopen("patients.txt", "r");
    char line[MAX_LINE];
    int count = 0;
    int needsSave = 0;

    if (fp == NULL) return 0;

    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL) {
        removeNewline(line);
        if (sscanf(line, "%d|%49[^|]|%d|%9[^|]|%19[^\n]",
                   &list[count].id, list[count].name, &list[count].age,
                   list[count].gender, list[count].phone) == 5) {
            if (!isValidPhone(list[count].phone)) {
                normalizePhone(list[count].phone);
                needsSave = 1;
            }
            count++;
        }
    }
    fclose(fp);
    if (needsSave) {
        savePatients(list, count);
    }
    return count;
}

int loadDoctors(struct Doctor list[]) {
    FILE *fp = fopen("doctors.txt", "r");
    char line[MAX_LINE];
    int count = 0;

    if (fp == NULL) return 0;

    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL) {
        removeNewline(line);
        if (sscanf(line, "%d|%49[^|]|%49[^|]|%f|%39[^|]|%14[^\n]",
                   &list[count].id, list[count].name, list[count].specialization,
                   &list[count].fee, list[count].schedule, list[count].status) == 6) {
            count++;
        }
    }
    fclose(fp);
    return count;
}

void saveDoctors(struct Doctor list[], int count) {
    FILE *fp = fopen("doctors.txt", "w");
    int i;
    if (fp == NULL) return;
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%.2f|%s|%s\n",
                list[i].id, list[i].name, list[i].specialization,
                list[i].fee, list[i].schedule, list[i].status);
    }
    fclose(fp);
}

int loadAppointments(struct Appointment list[]) {
    FILE *fp = fopen("appointments.txt", "r");
    char line[MAX_LINE];
    int count = 0;

    if (fp == NULL) return 0;

    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL) {
        removeNewline(line);
        if (sscanf(line, "%d|%d|%d|%14[^|]|%9[^|]|%14[^\n]",
                   &list[count].id, &list[count].patientId, &list[count].doctorId,
                   list[count].date, list[count].time, list[count].status) == 6) {
            count++;
        }
    }
    fclose(fp);
    return count;
}

void saveAppointments(struct Appointment list[], int count) {
    FILE *fp = fopen("appointments.txt", "w");
    int i;
    if (fp == NULL) return;
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%d|%d|%s|%s|%s\n",
                list[i].id, list[i].patientId, list[i].doctorId,
                list[i].date, list[i].time, list[i].status);
    }
    fclose(fp);
}

int loadBills(struct Bill list[]) {
    FILE *fp = fopen("bills.txt", "r");
    char line[MAX_LINE];
    int count = 0;

    if (fp == NULL) return 0;

    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL) {
        removeNewline(line);
        if (sscanf(line, "%d|%d|%f|%f|%f|%14[^\n]",
                   &list[count].billId, &list[count].patientId,
                   &list[count].consultFee, &list[count].medicineFee,
                   &list[count].total, list[count].status) == 6) {
            count++;
        }
    }
    fclose(fp);
    return count;
}

void saveBills(struct Bill list[], int count) {
    FILE *fp = fopen("bills.txt", "w");
    int i;
    if (fp == NULL) return;
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%d|%.2f|%.2f|%.2f|%s\n",
                list[i].billId, list[i].patientId,
                list[i].consultFee, list[i].medicineFee,
                list[i].total, list[i].status);
    }
    fclose(fp);
}

void createSampleDataIfMissing(void) {
    FILE *fp;

    fp = fopen("users.txt", "r");
    if (fp == NULL) {
        fp = fopen("users.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "admin|admin123|Admin|1|Kavita Deshpande\n");
            fprintf(fp, "dr.ananya|doc123|Doctor|101|Dr. Ananya Kulkarni\n");
            fprintf(fp, "dr.rajesh|doc123|Doctor|102|Dr. Rajesh Deshmukh\n");
            fprintf(fp, "nurse.meera|nurse123|Nurse|201|Meera Nair\n");
            fprintf(fp, "aarav|pat123|Patient|1001|Aarav Sharma\n");
            fclose(fp);
        }
    } else {
        fclose(fp);
    }

    fp = fopen("patients.txt", "r");
    if (fp == NULL) {
        fp = fopen("patients.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "1001|Aarav Sharma|29|Male|+91 9820144512\n");
            fprintf(fp, "1002|Priya Nair|34|Female|+91 9867231094\n");
            fprintf(fp, "1003|Rohan Patil|46|Male|+91 9765420811\n");
            fclose(fp);
        }
    } else {
        fclose(fp);
    }

    fp = fopen("doctors.txt", "r");
    if (fp == NULL) {
        fp = fopen("doctors.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "101|Dr. Ananya Kulkarni|Ayurvedic General Medicine|500.00|Mon-Sat 09:00-17:00|Available\n");
            fprintf(fp, "102|Dr. Rajesh Deshmukh|Internal Medicine|600.00|Mon-Sat 10:00-18:00|Available\n");
            fprintf(fp, "103|Dr. Vikram Joshi|Herbal Dermatology|550.00|Mon-Fri 09:30-16:30|Available\n");
            fclose(fp);
        }
    } else {
        fclose(fp);
    }

    fp = fopen("appointments.txt", "r");
    if (fp == NULL) {
        fp = fopen("appointments.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "2001|1001|101|14/12/2026|10:30|Scheduled\n");
            fprintf(fp, "2002|1002|101|14/12/2026|11:30|Scheduled\n");
            fprintf(fp, "2003|1003|102|14/12/2026|11:00|Completed\n");
            fclose(fp);
        }
    } else {
        fclose(fp);
    }

    fp = fopen("bills.txt", "r");
    if (fp == NULL) {
        fp = fopen("bills.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "4001|1003|600.00|240.00|840.00|Paid\n");
            fprintf(fp, "4002|1001|500.00|180.00|680.00|Pending\n");
            fclose(fp);
        }
    } else {
        fclose(fp);
    }
}

/* Login and Registration */

int loginUser(struct User *currentUser) {
    struct User users[MAX_RECORDS];
    int count = loadUsers(users);
    char uname[30], pass[30];
    int i;

    printf("\n--- Login ---\n");
    printf("Sample accounts: admin/admin123, dr.ananya/doc123, nurse.meera/nurse123, aarav/pat123\n");
    readText("Username: ", uname, sizeof(uname));
    readText("Password: ", pass, sizeof(pass));

    for (i = 0; i < count; i++) {
        if (strcmp(users[i].username, uname) == 0 && strcmp(users[i].password, pass) == 0) {
            *currentUser = users[i];
            printf("Welcome, %s (%s)!\n", currentUser->fullName, currentUser->role);
            return 1;
        }
    }
    printf("Invalid username or password.\n");
    return 0;
}

void registerPatientAccount(void) {
    struct User users[MAX_RECORDS];
    struct Patient patients[MAX_RECORDS];
    int userCount = loadUsers(users);
    int patCount = loadPatients(patients);
    struct User u;
    struct Patient p;
    int i, maxId = 1000;

    printf("\n--- New Patient Registration ---\n");
    readText("Choose Username: ", u.username, sizeof(u.username));
    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, u.username) == 0) {
            printf("Username already exists. Try another.\n");
            return;
        }
    }

    readText("Choose Password: ", u.password, sizeof(u.password));
    readText("Full Name: ", p.name, sizeof(p.name));
    p.age = readNumber("Age: ");
    readText("Gender (Male/Female/Other): ", p.gender, sizeof(p.gender));
    readPhone(p.phone, sizeof(p.phone));

    for (i = 0; i < patCount; i++) {
        if (patients[i].id > maxId) maxId = patients[i].id;
    }
    p.id = maxId + 1;

    patients[patCount++] = p;
    savePatients(patients, patCount);

    strcpy(u.role, "Patient");
    u.linkedId = p.id;
    strcpy(u.fullName, p.name);
    users[userCount++] = u;
    saveUsers(users, userCount);

    printf("Registration successful! Patient ID: %d. You can now log in.\n", p.id);
}

/* Clinic Functions */

void addPatient(void) {
    struct Patient list[MAX_RECORDS];
    int count = loadPatients(list);
    struct Patient p;
    int i, maxId = 1000;

    if (count >= MAX_RECORDS) {
        printf("Patient list is full.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (list[i].id > maxId) maxId = list[i].id;
    }
    p.id = maxId + 1;

    printf("\n--- Add New Patient ---\n");
    readText("Enter Patient Name: ", p.name, sizeof(p.name));
    p.age = readNumber("Enter Age: ");
    readText("Enter Gender (Male/Female/Other): ", p.gender, sizeof(p.gender));
    readPhone(p.phone, sizeof(p.phone));

    list[count++] = p;
    savePatients(list, count);

    printf("Patient added! Assigned Patient ID: %d\n", p.id);
}

void viewPatients(void) {
    struct Patient list[MAX_RECORDS];
    int count = loadPatients(list);
    int i;

    printf("\n--- All Registered Patients ---\n");
    if (count == 0) {
        printf("No patient records found.\n");
        return;
    }

    printf("%-6s %-22s %-5s %-8s %-18s\n", "ID", "Name", "Age", "Gender", "Phone");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-6d %-22s %-5d %-8s %-18s\n",
               list[i].id, list[i].name, list[i].age, list[i].gender, list[i].phone);
    }
}

void searchPatientById(void) {
    struct Patient list[MAX_RECORDS];
    int count = loadPatients(list);
    int searchId, i, found = 0;

    printf("\n--- Search Patient by ID ---\n");
    searchId = readNumber("Enter Patient ID (e.g. 1001): ");

    for (i = 0; i < count; i++) {
        if (list[i].id == searchId) {
            printf("\nPatient Found:\n");
            printf("  ID     : %d\n", list[i].id);
            printf("  Name   : %s\n", list[i].name);
            printf("  Age    : %d\n", list[i].age);
            printf("  Gender : %s\n", list[i].gender);
            printf("  Phone  : %s\n", list[i].phone);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No patient found with ID %d.\n", searchId);
    }
}

void manageDoctors(void) {
    struct Doctor list[MAX_RECORDS];
    int count = loadDoctors(list);
    int i, docId, opt;

    printf("\n--- Doctors & Availability ---\n");
    printf("%-5s %-22s %-28s %-8s %-12s %s\n", "ID", "Doctor", "Specialization", "Fee(Rs)", "Status", "Schedule");
    printf("---------------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-5d %-22s %-28s %-8.2f %-12s %s\n",
               list[i].id, list[i].name, list[i].specialization,
               list[i].fee, list[i].status, list[i].schedule);
    }

    opt = readNumber("\nChange a doctor's availability? (1 = Yes, 0 = No): ");
    if (opt != 1) return;

    docId = readNumber("Enter Doctor ID (e.g. 101): ");
    for (i = 0; i < count; i++) {
        if (list[i].id == docId) {
            int st = readNumber("Enter 1 for Available, 2 for Unavailable: ");
            strcpy(list[i].status, st == 1 ? "Available" : "Unavailable");
            saveDoctors(list, count);
            printf("Updated %s status to %s.\n", list[i].name, list[i].status);
            return;
        }
    }
    printf("Doctor ID %d not found.\n", docId);
}

int hasAppointmentConflict(struct Appointment list[], int count, int docId, const char *date, const char *time, int ignoreId) {
    int i;
    for (i = 0; i < count; i++) {
        if (list[i].id == ignoreId) continue;
        if (strcmp(list[i].status, "Cancelled") == 0) continue;
        if (list[i].doctorId == docId &&
            strcmp(list[i].date, date) == 0 &&
            strcmp(list[i].time, time) == 0) {
            return 1;
        }
    }
    return 0;
}

void bookAppointment(void) {
    struct Appointment appts[MAX_RECORDS];
    struct Doctor docs[MAX_RECORDS];
    int apptCount = loadAppointments(appts);
    int docCount = loadDoctors(docs);
    struct Appointment a;
    int i, docFound = 0, maxId = 2000;

    printf("\n--- Book Appointment ---\n");
    a.patientId = readNumber("Enter Patient ID (e.g. 1001): ");
    a.doctorId  = readNumber("Enter Doctor ID (e.g. 101): ");

    for (i = 0; i < docCount; i++) {
        if (docs[i].id == a.doctorId) {
            docFound = 1;
            if (strcmp(docs[i].status, "Available") != 0) {
                printf("Booking blocked: %s is currently Unavailable.\n", docs[i].name);
                return;
            }
            break;
        }
    }
    if (!docFound) {
        printf("Doctor ID %d not found.\n", a.doctorId);
        return;
    }

    readText("Enter Date (DD/MM/YYYY): ", a.date, sizeof(a.date));
    readText("Enter Time (HH:MM): ", a.time, sizeof(a.time));

    if (hasAppointmentConflict(appts, apptCount, a.doctorId, a.date, a.time, -1)) {
        printf("Conflict: Doctor %d already has an appointment on %s at %s.\n",
               a.doctorId, a.date, a.time);
        return;
    }

    for (i = 0; i < apptCount; i++) {
        if (appts[i].id > maxId) maxId = appts[i].id;
    }
    a.id = maxId + 1;
    strcpy(a.status, "Scheduled");

    appts[apptCount++] = a;
    saveAppointments(appts, apptCount);

    printf("Appointment confirmed! Appointment ID: %d\n", a.id);
}

void manageAppointments(void) {
    struct Appointment appts[MAX_RECORDS];
    struct Doctor docs[MAX_RECORDS];
    int apptCount = loadAppointments(appts);
    int docCount = loadDoctors(docs);
    int i, action, targetId;

    printf("\n--- All Appointments ---\n");
    printf("%-7s %-10s %-9s %-12s %-8s %s\n", "ApptID", "PatientID", "DoctorID", "Date", "Time", "Status");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < apptCount; i++) {
        printf("%-7d %-10d %-9d %-12s %-8s %s\n",
               appts[i].id, appts[i].patientId, appts[i].doctorId,
               appts[i].date, appts[i].time, appts[i].status);
    }

    action = readNumber("\n1 = Reschedule, 2 = Cancel, 0 = Back: ");
    if (action == 0) return;

    targetId = readNumber("Enter Appointment ID (e.g. 2001): ");
    for (i = 0; i < apptCount; i++) {
        if (appts[i].id == targetId) {
            if (action == 2) {
                strcpy(appts[i].status, "Cancelled");
                saveAppointments(appts, apptCount);
                printf("Appointment %d has been Cancelled.\n", appts[i].id);
                return;
            }
            if (action == 1) {
                int newDoc, j, avail = 0;
                char newDate[15], newTime[10];

                newDoc = readNumber("Enter New Doctor ID (or same ID): ");
                for (j = 0; j < docCount; j++) {
                    if (docs[j].id == newDoc && strcmp(docs[j].status, "Available") == 0) {
                        avail = 1;
                        break;
                    }
                }
                if (!avail) {
                    printf("Reschedule blocked: Doctor %d is not Available.\n", newDoc);
                    return;
                }

                readText("Enter New Date (DD/MM/YYYY): ", newDate, sizeof(newDate));
                readText("Enter New Time (HH:MM): ", newTime, sizeof(newTime));

                if (hasAppointmentConflict(appts, apptCount, newDoc, newDate, newTime, appts[i].id)) {
                    printf("Conflict: Slot already booked for Doctor %d.\n", newDoc);
                    return;
                }

                appts[i].doctorId = newDoc;
                strcpy(appts[i].date, newDate);
                strcpy(appts[i].time, newTime);
                strcpy(appts[i].status, "Rescheduled");
                saveAppointments(appts, apptCount);

                printf("\n*** PATIENT NOTIFICATION ***\n");
                printf("Appointment %d (Patient %d) is RESCHEDULED.\n", appts[i].id, appts[i].patientId);
                printf("New Doctor ID: %d | Date: %s | Time: %s\n", appts[i].doctorId, appts[i].date, appts[i].time);
                return;
            }
        }
    }
    printf("Appointment ID %d not found.\n", targetId);
}

void generateBill(void) {
    struct Bill bills[MAX_RECORDS];
    int count = loadBills(bills);
    struct Bill b;
    int i, maxId = 4000, paidChoice;

    printf("\n--- Generate Bill (Rs.) ---\n");
    b.patientId   = readNumber("Enter Patient ID (e.g. 1001): ");
    b.consultFee  = readAmount("Enter Consultation Fee (Rs.): ");
    b.medicineFee = readAmount("Enter Medicine Charges (Rs.): ");
    b.total       = b.consultFee + b.medicineFee;

    paidChoice = readNumber("Payment Status (1 = Paid, 2 = Pending): ");
    strcpy(b.status, paidChoice == 1 ? "Paid" : "Pending");

    for (i = 0; i < count; i++) {
        if (bills[i].billId > maxId) maxId = bills[i].billId;
    }
    b.billId = maxId + 1;

    bills[count++] = b;
    saveBills(bills, count);

    printf("\n========== SAGELEAF CLINIC RECEIPT ==========\n");
    printf("Bill ID          : %d\n", b.billId);
    printf("Patient ID       : %d\n", b.patientId);
    printf("Consultation Fee : Rs. %.2f\n", b.consultFee);
    printf("Medicine Charges : Rs. %.2f\n", b.medicineFee);
    printf("---------------------------------------------\n");
    printf("Total Amount     : Rs. %.2f\n", b.total);
    printf("Payment Status   : %s\n", b.status);
    printf("=============================================\n");
}

void viewBills(void) {
    struct Bill bills[MAX_RECORDS];
    int count = loadBills(bills);
    int i;

    printf("\n--- All Billing Records ---\n");
    if (count == 0) {
        printf("No bills recorded yet.\n");
        return;
    }

    printf("%-8s %-10s %-11s %-11s %-11s %s\n", "BillID", "PatientID", "Consult", "Medicine", "Total(Rs)", "Status");
    printf("-----------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-8d %-10d %-11.2f %-11.2f %-11.2f %s\n",
               bills[i].billId, bills[i].patientId,
               bills[i].consultFee, bills[i].medicineFee,
               bills[i].total, bills[i].status);
    }
}

void clinicMenu(struct User *currentUser) {
    int choice;

    while (1) {
        printf("\n=============================================\n");
        printf("   SAGELEAF CLINIC  (%s - %s)\n", currentUser->fullName, currentUser->role);
        printf("=============================================\n");
        printf("  1. Add New Patient\n");
        printf("  2. View All Patients\n");
        printf("  3. Search Patient by ID\n");
        printf("  4. View Doctors & Availability\n");
        printf("  5. Book Appointment\n");
        printf("  6. View / Reschedule / Cancel Appointment\n");
        printf("  7. Generate Bill & Receipt\n");
        printf("  8. View All Bills\n");
        printf("  0. Logout\n");
        printf("---------------------------------------------\n");

        choice = readNumber("Enter choice (0-8): ");

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatientById(); break;
            case 4: manageDoctors(); break;
            case 5: bookAppointment(); break;
            case 6: manageAppointments(); break;
            case 7: generateBill(); break;
            case 8: viewBills(); break;
            case 0:
                printf("Logged out.\n");
                return;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }
}

int main(void) {
    struct User currentUser;
    int choice;

    createSampleDataIfMissing();

    while (1) {
        printf("\n=============================================\n");
        printf("   SAGELEAF CLINIC - WELCOME\n");
        printf("=============================================\n");
        printf("  1. Login\n");
        printf("  2. Register as New Patient\n");
        printf("  0. Exit\n");
        printf("---------------------------------------------\n");

        choice = readNumber("Enter choice (0-2): ");
        switch (choice) {
            case 1:
                if (loginUser(&currentUser)) {
                    clinicMenu(&currentUser);
                }
                break;
            case 2:
                registerPatientAccount();
                break;
            case 0:
                printf("Goodbye.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}

