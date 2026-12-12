#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct User {
    char username[30];
    char password[30];
    char role[15];
    int linkedId;
};
struct Patient {
    int id;
    char name[50];
    int age;
    char gender[10];
    char phone[20];
};
struct Doctor {
    int id;
    char name[50];
    char spec[40];
    int fee;
    char schedule[40];
    char status[25];
    char note[80];
};
struct Nurse {
    int id;
    char name[50];
    char username[30];
    char shift[40];
    char status[25];
    char note[80];
};
struct Appointment {
    int id;
    int patId;
    int docId;
    char date[20];
    char time[15];
    char status[25];
    char reason[80];
};
struct Bill {
    int id;
    int apptId;
    int patId;
    int consult;
    int med;
    int total;
    char status[15];
};
struct User users[MAX];
struct Patient patients[MAX];
struct Doctor doctors[MAX];
struct Nurse nurses[MAX];
struct Appointment appts[MAX];
struct Bill bills[MAX];

int uCount = 0, pCount = 0, dCount = 0, nCount = 0, aCount = 0, bCount = 0;
void trimNewline(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}
int isValidPhone(char *p) {
    int i;
    if (strncmp(p, "+91 ", 4) != 0 || strlen(p) != 14) return 0;
    for (i = 4; i < 14; i++) {
        if (p[i] < '0' || p[i] > '9') return 0;
    }
    return 1;
}
void saveAll() {
    FILE *fp;
    int i;

    fp = fopen("users.txt", "w");
    if (!fp) { printf("Error: cannot save users.txt\n"); return; }
    for (i = 0; i < uCount; i++)
        fprintf(fp, "%s|%s|%s|%d\n", users[i].username, users[i].password, users[i].role, users[i].linkedId);
    fclose(fp);

    fp = fopen("patients.txt", "w");
    if (!fp) { printf("Error: cannot save patients.txt\n"); return; }
    for (i = 0; i < pCount; i++)
        fprintf(fp, "%d|%s|%d|%s|%s\n", patients[i].id, patients[i].name, patients[i].age, patients[i].gender, patients[i].phone);
    fclose(fp);

    fp = fopen("doctors.txt", "w");
    if (!fp) { printf("Error: cannot save doctors.txt\n"); return; }
    for (i = 0; i < dCount; i++)
        fprintf(fp, "%d|%s|%s|%d|%s|%s|%s\n", doctors[i].id, doctors[i].name, doctors[i].spec, doctors[i].fee, doctors[i].schedule, doctors[i].status, doctors[i].note);
    fclose(fp);

    fp = fopen("nurses.txt", "w");
    if (!fp) { printf("Error: cannot save nurses.txt\n"); return; }
    for (i = 0; i < nCount; i++)
        fprintf(fp, "%d|%s|%s|%s|%s|%s\n", nurses[i].id, nurses[i].name, nurses[i].username, nurses[i].shift, nurses[i].status, nurses[i].note);
    fclose(fp);

    fp = fopen("appointments.txt", "w");
    if (!fp) { printf("Error: cannot save appointments.txt\n"); return; }
    for (i = 0; i < aCount; i++)
        fprintf(fp, "%d|%d|%d|%s|%s|%s|%s\n", appts[i].id, appts[i].patId, appts[i].docId, appts[i].date, appts[i].time, appts[i].status, appts[i].reason);
    fclose(fp);

    fp = fopen("bills.txt", "w");
    if (!fp) { printf("Error: cannot save bills.txt\n"); return; }
    for (i = 0; i < bCount; i++)
        fprintf(fp, "%d|%d|%d|%d|%d|%d|%s\n", bills[i].id, bills[i].apptId, bills[i].patId, bills[i].consult, bills[i].med, bills[i].total, bills[i].status);
    fclose(fp);
}
void initDefaults() {
    uCount = 7;
    strcpy(users[0].username, "admin"); strcpy(users[0].password, "admin123"); strcpy(users[0].role, "Admin"); users[0].linkedId = 0;
    strcpy(users[1].username, "dr.ananya"); strcpy(users[1].password, "doc123"); strcpy(users[1].role, "Doctor"); users[1].linkedId = 101;
    strcpy(users[2].username, "dr.rajesh"); strcpy(users[2].password, "doc123"); strcpy(users[2].role, "Doctor"); users[2].linkedId = 102;
    strcpy(users[3].username, "dr.vikram"); strcpy(users[3].password, "doc123"); strcpy(users[3].role, "Doctor"); users[3].linkedId = 103;
    strcpy(users[4].username, "nurse.meera"); strcpy(users[4].password, "nurse123"); strcpy(users[4].role, "Nurse"); users[4].linkedId = 201;
    strcpy(users[5].username, "nurse.sneha"); strcpy(users[5].password, "nurse123"); strcpy(users[5].role, "Nurse"); users[5].linkedId = 202;
    strcpy(users[6].username, "aarav"); strcpy(users[6].password, "pat123"); strcpy(users[6].role, "Patient"); users[6].linkedId = 1001;

    pCount = 3;
    patients[0].id = 1001; strcpy(patients[0].name, "Aarav Sharma"); patients[0].age = 29; strcpy(patients[0].gender, "Male"); strcpy(patients[0].phone, "+91 9820144512");
    patients[1].id = 1002; strcpy(patients[1].name, "Priya Nair"); patients[1].age = 34; strcpy(patients[1].gender, "Female"); strcpy(patients[1].phone, "+91 9867231094");
    patients[2].id = 1003; strcpy(patients[2].name, "Rohan Patil"); patients[2].age = 46; strcpy(patients[2].gender, "Male"); strcpy(patients[2].phone, "+91 9765420811");

    dCount = 3;
    doctors[0].id = 101; strcpy(doctors[0].name, "Dr. Ananya Kulkarni"); strcpy(doctors[0].spec, "Ayurvedic General Medicine"); doctors[0].fee = 500; strcpy(doctors[0].schedule, "Mon-Sat 09:00-17:00"); strcpy(doctors[0].status, "Available"); strcpy(doctors[0].note, "-");
    doctors[1].id = 102; strcpy(doctors[1].name, "Dr. Rajesh Deshmukh"); strcpy(doctors[1].spec, "Internal Medicine"); doctors[1].fee = 600; strcpy(doctors[1].schedule, "Mon-Sat 10:00-18:00"); strcpy(doctors[1].status, "Available"); strcpy(doctors[1].note, "-");
    doctors[2].id = 103; strcpy(doctors[2].name, "Dr. Vikram Joshi"); strcpy(doctors[2].spec, "Herbal Dermatology"); doctors[2].fee = 550; strcpy(doctors[2].schedule, "Mon-Fri 09:30-16:30"); strcpy(doctors[2].status, "Available"); strcpy(doctors[2].note, "-");

    nCount = 2;
    nurses[0].id = 201; strcpy(nurses[0].name, "Nurse Meera Sawant"); strcpy(nurses[0].username, "nurse.meera"); strcpy(nurses[0].shift, "Morning 08:00-16:00"); strcpy(nurses[0].status, "Present (On Duty)"); strcpy(nurses[0].note, "-");
    nurses[1].id = 202; strcpy(nurses[1].name, "Nurse Sneha Jadhav"); strcpy(nurses[1].username, "nurse.sneha"); strcpy(nurses[1].shift, "Evening 14:00-22:00"); strcpy(nurses[1].status, "Present (On Duty)"); strcpy(nurses[1].note, "-");

    aCount = 2;
    appts[0].id = 5001; appts[0].patId = 1001; appts[0].docId = 101; strcpy(appts[0].date, "2025-05-12"); strcpy(appts[0].time, "10:00"); strcpy(appts[0].status, "Scheduled"); strcpy(appts[0].reason, "-");
    appts[1].id = 5002; appts[1].patId = 1002; appts[1].docId = 102; strcpy(appts[1].date, "2025-05-12"); strcpy(appts[1].time, "11:30"); strcpy(appts[1].status, "Completed"); strcpy(appts[1].reason, "-");

    bCount = 2;
    bills[0].id = 9001; bills[0].apptId = 5002; bills[0].patId = 1002; bills[0].consult = 600; bills[0].med = 350; bills[0].total = 950; strcpy(bills[0].status, "Paid");
    bills[1].id = 9002; bills[1].apptId = 5001; bills[1].patId = 1001; bills[1].consult = 500; bills[1].med = 200; bills[1].total = 700; strcpy(bills[1].status, "Unpaid");

    saveAll();
}
void loadAll() {
    FILE *fp = fopen("users.txt", "r");
    char line[256];
    if (!fp) {
        initDefaults();
        return;
    }
    uCount = pCount = dCount = nCount = aCount = bCount = 0;

    while (uCount < MAX && fgets(line, sizeof(line), fp)) {
        trimNewline(line);
        if (sscanf(line, "%29[^|]|%29[^|]|%14[^|]|%d", users[uCount].username, users[uCount].password, users[uCount].role, &users[uCount].linkedId) == 4)
            uCount++;
    }
    fclose(fp);
    if ((fp = fopen("patients.txt", "r"))) {
        while (pCount < MAX && fgets(line, sizeof(line), fp)) {
            trimNewline(line);
            if (sscanf(line, "%d|%49[^|]|%d|%9[^|]|%19[^|]", &patients[pCount].id, patients[pCount].name, &patients[pCount].age, patients[pCount].gender, patients[pCount].phone) == 5)
                pCount++;
        }
        fclose(fp);
    }
    if ((fp = fopen("doctors.txt", "r"))) {
        while (dCount < MAX && fgets(line, sizeof(line), fp)) {
            trimNewline(line);
            strcpy(doctors[dCount].note, "-");
            if (sscanf(line, "%d|%49[^|]|%39[^|]|%d|%39[^|]|%24[^|]|%79[^|]", &doctors[dCount].id, doctors[dCount].name, doctors[dCount].spec, &doctors[dCount].fee, doctors[dCount].schedule, doctors[dCount].status, doctors[dCount].note) >= 6)
                dCount++;
        }
        fclose(fp);
    }
    if ((fp = fopen("nurses.txt", "r"))) {
        while (nCount < MAX && fgets(line, sizeof(line), fp)) {
            trimNewline(line);
            strcpy(nurses[nCount].note, "-");
            if (sscanf(line, "%d|%49[^|]|%29[^|]|%39[^|]|%24[^|]|%79[^|]", &nurses[nCount].id, nurses[nCount].name, nurses[nCount].username, nurses[nCount].shift, nurses[nCount].status, nurses[nCount].note) >= 5)
                nCount++;
        }
        fclose(fp);
    }
    if ((fp = fopen("appointments.txt", "r"))) {
        while (aCount < MAX && fgets(line, sizeof(line), fp)) {
            trimNewline(line);
            strcpy(appts[aCount].reason, "-");
            if (sscanf(line, "%d|%d|%d|%19[^|]|%14[^|]|%24[^|]|%79[^|]", &appts[aCount].id, &appts[aCount].patId, &appts[aCount].docId, appts[aCount].date, appts[aCount].time, appts[aCount].status, appts[aCount].reason) >= 6)
                aCount++;
        }
        fclose(fp);
    }
    if ((fp = fopen("bills.txt", "r"))) {
        while (bCount < MAX && fgets(line, sizeof(line), fp)) {
            trimNewline(line);
            if (sscanf(line, "%d|%d|%d|%d|%d|%d|%14[^|]", &bills[bCount].id, &bills[bCount].apptId, &bills[bCount].patId, &bills[bCount].consult, &bills[bCount].med, &bills[bCount].total, bills[bCount].status) == 7)
                bCount++;
        }
        fclose(fp);
    }
}
void viewPatients() {
    int i;
    printf("\n--- PATIENT DIRECTORY ---\n");
    for (i = 0; i < pCount; i++)
        printf("ID: %d | %s | Age: %d | %s | %s\n", patients[i].id, patients[i].name, patients[i].age, patients[i].gender, patients[i].phone);
}
void addPatient() {
    char name[50], gender[10], phone[20];
    int age;
    if (pCount >= MAX) { printf("Patient storage is full.\n"); return; }
    printf("Enter Patient Name: "); getchar(); fgets(name, sizeof(name), stdin); trimNewline(name);
    printf("Enter Age: "); scanf("%d", &age);
    printf("Enter Gender (Male/Female/Other): "); scanf("%9s", gender);
    printf("Enter Phone (+91 XXXXXXXXXX): "); getchar(); fgets(phone, sizeof(phone), stdin); trimNewline(phone);
    if (!isValidPhone(phone)) {
        printf("Invalid phone format! Use +91 followed by space and 10 digits.\n");
        return;
    }
    patients[pCount].id = 1001 + pCount;
    strcpy(patients[pCount].name, name);
    patients[pCount].age = age;
    strcpy(patients[pCount].gender, gender);
    strcpy(patients[pCount].phone, phone);
    pCount++;
    saveAll();
    printf("Patient registered successfully! Assigned ID: %d\n", 1000 + pCount);
}
void viewDoctors() {
    int i;
    printf("\n--- CLINIC DOCTORS ---\n");
    for (i = 0; i < dCount; i++)
        printf("ID: %d | %s | %s | Fee: Rs.%d | %s | [%s] (%s)\n", doctors[i].id, doctors[i].name, doctors[i].spec, doctors[i].fee, doctors[i].schedule, doctors[i].status, doctors[i].note);
}
void addDoctor() {
    char name[50], spec[40], sched[40];
    int fee;
    if (dCount >= MAX) { printf("Doctor storage is full.\n"); return; }
    printf("Doctor Name: "); getchar(); fgets(name, sizeof(name), stdin); trimNewline(name);
    printf("Specialization: "); fgets(spec, sizeof(spec), stdin); trimNewline(spec);
    printf("Consultation Fee (INR): "); scanf("%d", &fee);
    printf("Schedule: "); getchar(); fgets(sched, sizeof(sched), stdin); trimNewline(sched);

    doctors[dCount].id = 101 + dCount;
    strcpy(doctors[dCount].name, name);
    strcpy(doctors[dCount].spec, spec);
    doctors[dCount].fee = fee;
    strcpy(doctors[dCount].schedule, sched);
    strcpy(doctors[dCount].status, "Available");
    strcpy(doctors[dCount].note, "-");
    dCount++;
    saveAll();
    printf("Doctor added! ID: %d\n", 100 + dCount);
}
void requestDoctorLeave(int docId) {
    int i;
    char reason[80];
    for (i = 0; i < dCount; i++) {
        if (doctors[i].id == docId) {
            printf("Enter reason for leave: ");
            getchar();
            fgets(reason, sizeof(reason), stdin);
            trimNewline(reason);
            strcpy(doctors[i].status, "Leave Requested");
            strcpy(doctors[i].note, strlen(reason) > 0 ? reason : "Leave requested");
            saveAll();
            printf("Leave request submitted to Admin for approval.\n");
            return;
        }
    }
}
void viewNurses() {
    int i;
    printf("\n--- NURSING STAFF & ATTENDANCE ---\n");
    for (i = 0; i < nCount; i++)
        printf("ID: %d | %s | User: %s | Shift: %s | [%s] (%s)\n", nurses[i].id, nurses[i].name, nurses[i].username, nurses[i].shift, nurses[i].status, nurses[i].note);
}
void addNurse() {
    char name[50], uname[30], pass[30], shift[40];
    if (nCount >= MAX || uCount >= MAX) { printf("Nurse/user storage is full.\n"); return; }
    printf("Nurse Full Name: "); getchar(); fgets(name, sizeof(name), stdin); trimNewline(name);
    printf("Username: "); scanf("%29s", uname);
    printf("Password: "); scanf("%29s", pass);
    printf("Shift (e.g., Morning 08:00-16:00): "); getchar(); fgets(shift, sizeof(shift), stdin); trimNewline(shift);

    int newId = 201 + nCount;
    nurses[nCount].id = newId;
    strcpy(nurses[nCount].name, name);
    strcpy(nurses[nCount].username, uname);
    strcpy(nurses[nCount].shift, shift);
    strcpy(nurses[nCount].status, "Present (On Duty)");
    strcpy(nurses[nCount].note, "-");
    nCount++;

    strcpy(users[uCount].username, uname);
    strcpy(users[uCount].password, pass);
    strcpy(users[uCount].role, "Nurse");
    users[uCount].linkedId = newId;
    uCount++;

    saveAll();
    printf("Nurse added! ID: %d\n", newId);
}
void nurseAttendanceOrLeave(int nurseId) {
    int ch, i;
    char reason[80];
    printf("\n1. Mark Today Present (On Duty)\n2. Request Leave (Admin Approval)\nChoice: ");
    scanf("%d", &ch);
    for (i = 0; i < nCount; i++) {
        if (nurses[i].id == nurseId) {
            if (ch == 1) {
                strcpy(nurses[i].status, "Present (On Duty)");
                strcpy(nurses[i].note, "Checked in today");
                printf("Attendance marked: Present (On Duty).\n");
            } else if (ch == 2) {
                printf("Enter leave date & reason: ");
                getchar();
                fgets(reason, sizeof(reason), stdin);
                trimNewline(reason);
                strcpy(nurses[i].status, "Leave Requested");
                strcpy(nurses[i].note, strlen(reason) > 0 ? reason : "Leave requested");
                printf("Leave request sent to Admin for approval.\n");
            }
            saveAll();
            return;
        }
    }
}
void reviewStaffLeaves() {
    int i, id, choice;
    printf("\n--- PENDING STAFF LEAVE REQUESTS ---\n");
    for (i = 0; i < dCount; i++) {
        if (strcmp(doctors[i].status, "Leave Requested") == 0)
            printf("[Doctor] ID: %d | %s | Reason: %s\n", doctors[i].id, doctors[i].name, doctors[i].note);
    }
    for (i = 0; i < nCount; i++) {
        if (strcmp(nurses[i].status, "Leave Requested") == 0)
            printf("[Nurse]  ID: %d | %s | Reason: %s\n", nurses[i].id, nurses[i].name, nurses[i].note);
    }
    printf("Enter Staff ID (Doctor 10x or Nurse 20x) to review (0 to go back): ");
    scanf("%d", &id);
    if (id == 0) return;

    for (i = 0; i < dCount; i++) {
        if (doctors[i].id == id && strcmp(doctors[i].status, "Leave Requested") == 0) {
            printf("1. Approve Leave\n2. Reject Leave\nChoice: ");
            scanf("%d", &choice);
            if (choice == 1) strcpy(doctors[i].status, "On Leave");
            else { strcpy(doctors[i].status, "Available"); strcpy(doctors[i].note, "Leave Rejected"); }
            saveAll();
            printf("Doctor leave updated.\n");
            return;
        }
    }
    for (i = 0; i < nCount; i++) {
        if (nurses[i].id == id && strcmp(nurses[i].status, "Leave Requested") == 0) {
            printf("1. Approve Leave\n2. Reject Leave\nChoice: ");
            scanf("%d", &choice);
            if (choice == 1) strcpy(nurses[i].status, "On Leave (Approved)");
            else { strcpy(nurses[i].status, "Present (On Duty)"); strcpy(nurses[i].note, "Leave Rejected"); }
            saveAll();
            printf("Nurse leave updated.\n");
            return;
        }
    }
    printf("Pending leave request not found for ID %d.\n", id);
}
void viewAppointments(int filterPatId) {
    int i;
    printf("\n--- APPOINTMENTS ---\n");
    for (i = 0; i < aCount; i++) {
        if (filterPatId != 0 && appts[i].patId != filterPatId) continue;
        printf("Appt #%d | Pat: %d | Doc: %d | %s %s | [%s] | Reason: %s\n",
               appts[i].id, appts[i].patId, appts[i].docId, appts[i].date, appts[i].time, appts[i].status, appts[i].reason);
    }
}
void bookAppointment(int fixedPatId) {
    if (aCount >= MAX) { printf("Appointment storage is full.\n"); return; }
    int patId = fixedPatId, docId, i, validDoc = 0;
    char date[20], time[15];
    if (patId == 0) {
        viewPatients();
        printf("Enter Patient ID: ");
        scanf("%d", &patId);
    }
    viewDoctors();
    printf("Enter Available Doctor ID: ");
    scanf("%d", &docId);
    for (i = 0; i < dCount; i++) {
        if (doctors[i].id == docId && strcmp(doctors[i].status, "Available") == 0) validDoc = 1;
    }
    if (!validDoc) {
        printf("Invalid or unavailable Doctor ID.\n");
        return;
    }
    printf("Enter Date (YYYY-MM-DD): "); scanf("%19s", date);
    printf("Enter Time (HH:MM): "); scanf("%14s", time);
    appts[aCount].id = 5001 + aCount;
    appts[aCount].patId = patId;
    appts[aCount].docId = docId;
    strcpy(appts[aCount].date, date);
    strcpy(appts[aCount].time, time);
    strcpy(appts[aCount].status, "Scheduled");
    strcpy(appts[aCount].reason, "-");
    aCount++;
    saveAll();
    printf("Appointment booked! Reference ID: %d\n", 5000 + aCount);
}
void requestCancelAppointment(int filterPatId, const char *requesterRole) {
    int id, i;
    char reason[70];
    viewAppointments(filterPatId);
    printf("Enter Scheduled Appointment ID to request cancellation: ");
    scanf("%d", &id);

    for (i = 0; i < aCount; i++) {
        if (appts[i].id == id && strcmp(appts[i].status, "Scheduled") == 0) {
            if (filterPatId != 0 && appts[i].patId != filterPatId) continue;
            printf("Enter reason for cancellation: ");
            getchar();
            fgets(reason, sizeof(reason), stdin);
            trimNewline(reason);
            strcpy(appts[i].status, "Cancel Requested");
            sprintf(appts[i].reason, "[%s] %s", requesterRole, strlen(reason) > 0 ? reason : "Cancellation requested");
            saveAll();
            printf("Cancellation request sent to Admin for approval!\n");
            return;
        }
    }
    printf("Scheduled appointment not found.\n");
}
void reviewCancelRequests() {
    int i, id, choice;
    printf("\n--- PENDING CANCELLATION REQUESTS ---\n");
    for (i = 0; i < aCount; i++) {
        if (strcmp(appts[i].status, "Cancel Requested") == 0) {
            printf("Appt #%d | Patient ID: %d | Date: %s | Reason: %s\n",
                   appts[i].id, appts[i].patId, appts[i].date, appts[i].reason);
        }
    }
    printf("Enter Appointment ID to review (0 to go back): ");
    scanf("%d", &id);
    if (id == 0) return;

    for (i = 0; i < aCount; i++) {
        if (appts[i].id == id && strcmp(appts[i].status, "Cancel Requested") == 0) {
            printf("1. Approve Cancellation\n2. Reject Request (Keep Scheduled)\nChoice: ");
            scanf("%d", &choice);
            if (choice == 1) {
                strcpy(appts[i].status, "Cancelled");
                printf("Appointment #%d cancellation approved.\n", id);
            } else {
                strcpy(appts[i].status, "Scheduled");
                strcpy(appts[i].reason, "Rejected by Admin");
                printf("Cancellation request rejected; appointment remains Scheduled.\n");
            }
            saveAll();
            return;
        }
    }
    printf("Pending request not found.\n");
}
void completeAppointment(int isAdmin, int docId) {
    int id, i;
    viewAppointments(0);
    printf("Enter Appointment ID to mark Completed: ");
    scanf("%d", &id);
    for (i = 0; i < aCount; i++) {
        if (appts[i].id == id && strcmp(appts[i].status, "Scheduled") == 0) {
            if (!isAdmin && appts[i].docId != docId) {
                printf("Access Denied: You can only complete your own appointments!\n");
                return;
            }
            strcpy(appts[i].status, "Completed");
            saveAll();
            printf("Appointment #%d marked as Completed.\n", id);
            return;
        }
    }
    printf("Scheduled appointment not found.\n");
}
void adminManageAppointments() {
    int id, choice, i;
    viewAppointments(0);
    printf("Enter Appointment ID to manage (0 to go back): ");
    if (scanf("%d", &id) != 1 || id == 0) return;
    for (i = 0; i < aCount; i++) {
        if (appts[i].id == id) {
            printf("1. Mark Completed\n2. Cancel Appointment\n3. Approve Cancellation Request\n4. Reject Cancellation Request\nChoice: ");
            if (scanf("%d", &choice) != 1) return;
            if (choice == 1 && strcmp(appts[i].status, "Scheduled") == 0) {
                strcpy(appts[i].status, "Completed");
            } else if (choice == 2 && strcmp(appts[i].status, "Scheduled") == 0) {
                strcpy(appts[i].status, "Cancelled");
                strcpy(appts[i].reason, "Cancelled by Admin");
            } else if (choice == 3 && strcmp(appts[i].status, "Cancel Requested") == 0) {
                strcpy(appts[i].status, "Cancelled");
            } else if (choice == 4 && strcmp(appts[i].status, "Cancel Requested") == 0) {
                strcpy(appts[i].status, "Scheduled");
                strcpy(appts[i].reason, "Rejected by Admin");
            } else {
                printf("That action is not valid for the current appointment status.\n");
                return;
            }
            saveAll();
            printf("Appointment #%d updated successfully.\n", id);
            return;
        }
    }
    printf("Appointment ID not found.\n");
}

void viewBills(int filterPatId) {
    int i;
    printf("\n--- BILLING RECORDS ---\n");
    for (i = 0; i < bCount; i++) {
        if (filterPatId != 0 && bills[i].patId != filterPatId) continue;
        printf("Bill #%d | Appt #%d | Pat ID: %d | Consult: Rs.%d | Meds: Rs.%d | Total: Rs.%d | [%s]\n",
               bills[i].id, bills[i].apptId, bills[i].patId, bills[i].consult, bills[i].med, bills[i].total, bills[i].status);
    }
}
void generateBill() {
    if (bCount >= MAX) { printf("Bill storage is full.\n"); return; }
    int apptId, consult, med, i, patId = 0;
    viewAppointments(0);
    printf("Enter Appointment ID to bill: ");
    scanf("%d", &apptId);
    for (i = 0; i < aCount; i++) {
        if (appts[i].id == apptId) patId = appts[i].patId;
    }
    if (patId == 0) {
        printf("Appointment not found.\n");
        return;
    }
    for (i = 0; i < bCount; i++) {
        if (bills[i].apptId == apptId) { printf("A bill already exists for this appointment.\n"); return; }
    }
    printf("Consultation Fee (INR): "); scanf("%d", &consult);
    printf("Medicine/Therapy Charges (INR): "); scanf("%d", &med);
    bills[bCount].id = 9001 + bCount;
    bills[bCount].apptId = apptId;
    bills[bCount].patId = patId;
    bills[bCount].consult = consult;
    bills[bCount].med = med;
    bills[bCount].total = consult + med;
    strcpy(bills[bCount].status, "Unpaid");
    bCount++;
    saveAll();
    printf("Bill #%d generated! Total: Rs.%d\n", 9000 + bCount, consult + med);
}
void payBill(int filterPatId) {
    int id, i;
    viewBills(filterPatId);
    printf("Enter Bill ID to pay: ");
    scanf("%d", &id);
    for (i = 0; i < bCount; i++) {
        if (bills[i].id == id && strcmp(bills[i].status, "Unpaid") == 0) {
            if (filterPatId != 0 && bills[i].patId != filterPatId) {
                printf("Access Denied: You can only pay your own bills.\n");
                return;
            }
            strcpy(bills[i].status, "Paid");
            saveAll();
            printf("Bill #%d marked as Paid!\n", id);
            return;
        }
    }
    printf("Unpaid bill not found.\n");
}
void viewClinicOverview(int showRevenue) {
    int i, rev = 0;
    for (i = 0; i < bCount; i++) {
        if (strcmp(bills[i].status, "Paid") == 0) rev += bills[i].total;
    }
    printf("\n=== CLINIC OVERVIEW ===\n");
    printf("Total Patients: %d | Doctors: %d | Nurses: %d | Appointments: %d\n", pCount, dCount, nCount, aCount);
    if (showRevenue) {
        printf("Total Paid Revenue (Admin Only): Rs. %d\n", rev);
    }
}
void registerPatientAccount() {
    char name[50], uname[30], pass[30], gender[10], phone[20];
    int age, i;
    if (pCount >= MAX || uCount >= MAX) { printf("Patient/user storage is full.\n"); return; }
    printf("\n--- NEW PATIENT REGISTRATION ---\n");
    printf("Full Name: "); getchar(); fgets(name, sizeof(name), stdin); trimNewline(name);
    printf("Choose Username: "); scanf("%29s", uname);
    for (i = 0; i < uCount; i++) {
        if (strcmp(users[i].username, uname) == 0) {
            printf("Username already exists!\n");
            return;
        }
    }
    printf("Choose Password: "); scanf("%29s", pass);
    printf("Age: "); scanf("%d", &age);
    printf("Gender (Male/Female/Other): "); scanf("%9s", gender);
    printf("Mobile (+91 XXXXXXXXXX): "); getchar(); fgets(phone, sizeof(phone), stdin); trimNewline(phone);

    if (!isValidPhone(phone)) {
        printf("Invalid mobile format! Use +91 followed by space and 10 digits.\n");
        return;
    }
    int newId = 1001 + pCount;
    patients[pCount].id = newId;
    strcpy(patients[pCount].name, name);
    patients[pCount].age = age;
    strcpy(patients[pCount].gender, gender);
    strcpy(patients[pCount].phone, phone);
    pCount++;

    strcpy(users[uCount].username, uname);
    strcpy(users[uCount].password, pass);
    strcpy(users[uCount].role, "Patient");
    users[uCount].linkedId = newId;
    uCount++;

    saveAll();
    printf("Registration complete! Your Patient ID is %d.\n", newId);
}
void adminMenu() {
    int ch;
    while (1) {
        printf("\n--- ADMIN PORTAL ---\n");
        printf("1. Clinic Overview (with Revenue)\n2. View/Add Patients\n3. View/Add Doctors\n4. View/Add Nurses\n5. Approve Doctor/Nurse Leave Requests\n6. Review Appointment Cancel Requests\n7. Generate Patient Bill (Admin Only)\n8. Manage Appointments (Complete/Cancel)\n0. Logout\nChoice: ");
        scanf("%d", &ch);
        if (ch == 0) break;
        else if (ch == 1) viewClinicOverview(1);
        else if (ch == 2) { viewPatients(); addPatient(); }
        else if (ch == 3) { viewDoctors(); addDoctor(); }
        else if (ch == 4) { viewNurses(); addNurse(); }
        else if (ch == 5) reviewStaffLeaves();
        else if (ch == 6) reviewCancelRequests();
        else if (ch == 7) { viewBills(0); generateBill(); }
        else if (ch == 8) adminManageAppointments();
    }
}
void doctorMenu(int docId) {
    int ch;
    while (1) {
        printf("\n--- DOCTOR PORTAL (ID: %d) ---\n", docId);
        printf("1. Clinic Stats (No Revenue)\n2. View Patients\n3. View Doctors\n4. Request Leave (Admin Approval)\n5. View Appointments\n6. Complete MY Appointment\n0. Logout\nChoice: ");
        scanf("%d", &ch);
        if (ch == 0) break;
        else if (ch == 1) viewClinicOverview(0);
        else if (ch == 2) viewPatients();
        else if (ch == 3) viewDoctors();
        else if (ch == 4) requestDoctorLeave(docId);
        else if (ch == 5) viewAppointments(0);
        else if (ch == 6) completeAppointment(0, docId);
    }
}
void nurseMenu(int nurseId) {
    int ch;
    while (1) {
        printf("\n--- NURSE PORTAL (ID: %d) ---\n", nurseId);
        printf("1. Mark Shift Attendance / Request Leave\n2. View Shift Roster\n3. View/Register Walk-in Patient\n4. Schedule Appointment\n5. Request Appointment Cancellation (with Reason)\n0. Logout\nChoice: ");
        scanf("%d", &ch);
        if (ch == 0) break;
        else if (ch == 1) nurseAttendanceOrLeave(nurseId);
        else if (ch == 2) viewNurses();
        else if (ch == 3) { viewPatients(); addPatient(); }
        else if (ch == 4) bookAppointment(0);
        else if (ch == 5) requestCancelAppointment(0, "Nurse");
    }
}
void patientMenu(int patId) {
    int ch;
    while (1) {
        printf("\n--- PATIENT PORTAL (ID: %d) ---\n", patId);
        printf("1. View Doctors\n2. Book My Appointment\n3. View My Appointments\n4. Request Appointment Cancellation (with Reason)\n5. View & Pay My Bills\n0. Logout\nChoice: ");
        scanf("%d", &ch);
        if (ch == 0) break;
        else if (ch == 1) viewDoctors();
        else if (ch == 2) bookAppointment(patId);
        else if (ch == 3) viewAppointments(patId);
        else if (ch == 4) requestCancelAppointment(patId, "Patient");
        else if (ch == 5) payBill(patId);
    }
}
int main() {
    int ch, i;
    char uname[30], pass[30];
    loadAll();
    while (1) {
        printf("\n==============================\n");
        printf("  SAGELEAF CLINIC SYSTEM (C)\n");
        printf("==============================\n");
        printf("1. Login\n2. New Patient Registration\n0. Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch == 0) break;
        else if (ch == 2) registerPatientAccount();
        else if (ch == 1) {
            printf("Username: "); scanf("%29s", uname);
            printf("Password: "); scanf("%29s", pass);
            int found = -1;
            for (i = 0; i < uCount; i++) {
                if (strcmp(users[i].username, uname) == 0 && strcmp(users[i].password, pass) == 0) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("Invalid username or password!\n");
            } else if (strcmp(users[found].role, "Admin") == 0) {
                adminMenu();
            } else if (strcmp(users[found].role, "Doctor") == 0) {
                doctorMenu(users[found].linkedId);
            } else if (strcmp(users[found].role, "Nurse") == 0) {
                nurseMenu(users[found].linkedId);
            } else if (strcmp(users[found].role, "Patient") == 0) {
                patientMenu(users[found].linkedId);
            }
        }
    }
    return 0;
}
