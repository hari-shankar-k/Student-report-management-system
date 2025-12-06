#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE    "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct student {
    int roll;
    char name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

/* Function prototypes */
void initializeFiles();

int  loginSystem();
void mainMenu();
void adminMenu();
void userMenu();
void staffMenu();
void guestMenu();

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

/* Unique features */
void viewToppers();
void viewHighScorers();

/* Helpers */
int  parseStudentLine(const char *line, struct student *s);
void writeStudentLine(FILE *fp, struct student s);
void clearInputBuffer();

/* ====================== MAIN ====================== */

int main() {
    initializeFiles();   // <-- auto-create txt files if missing

    if (loginSystem()) {
        printf("\nLogin successful! Welcome, %s (%s)\n",
               currentUser, currentRole);
        mainMenu();
    } else {
        printf("\nAccess Denied. Exiting...\n");
    }
    return 0;
}

/* ====================== INITIAL SETUP ====================== */

void initializeFiles() {

    /* --- Create credentials.txt if missing --- */
    FILE *cred = fopen(CREDENTIAL_FILE, "r");
    if (!cred) {
        cred = fopen(CREDENTIAL_FILE, "w");
        if (cred) {
            fprintf(cred,
                "admin admin123 ADMIN\n"
                "staff staff123 STAFF\n"
                "user user123 USER\n"
                "guest guest123 GUEST\n"
            );
            printf("[INFO] Created credentials.txt with default accounts.\n");
        } else {
            printf("[ERROR] Could not create %s\n", CREDENTIAL_FILE);
        }
    }
    if (cred) fclose(cred);

    /* --- Create students.txt if missing --- */
    FILE *stud = fopen(STUDENT_FILE, "r");
    if (!stud) {
        stud = fopen(STUDENT_FILE, "w");
        if (stud) {
            printf("[INFO] Created empty students.txt file.\n");
        } else {
            printf("[ERROR] Could not create %s\n", STUDENT_FILE);
        }
    }
    if (stud) fclose(stud);
}

/* ====================== LOGIN SYSTEM ====================== */

int loginSystem() {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[10];

    printf("==== Login ====\n");
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("ERROR: %s not found!\n", CREDENTIAL_FILE);
        return 0;
    }

    while (fscanf(fp, "%49s %49s %9s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 &&
            strcmp(password, filePass) == 0) {
            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUser);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid username or password.\n");
    return 0;
}

/* ====================== MENU DISPATCH ====================== */

void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else if (strcmp(currentRole, "USER") == 0)
        userMenu();
    else
        guestMenu();
}

/* ====================== MENUS ====================== */

void adminMenu() {
    int choice;
    while (1) {
        printf("\n=========== ADMIN MENU ===========\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student (by roll)\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. View Toppers (highest marks)\n");
        printf("7. View High Scorers (>= cutoff)\n");
        printf("8. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayStudents();  break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: deleteStudent();    break;
            case 6: viewToppers();      break;
            case 7: viewHighScorers();  break;
            case 8: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    }
}

/* USER: read-only + high scorers */
void userMenu() {
    int choice;
    while (1) {
        printf("\n=========== USER MENU ===========\n");
        printf("1. Display All Students\n");
        printf("2. Search Student (by roll)\n");
        printf("3. View High Scorers (>= cutoff)\n");
        printf("4. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: displayStudents();  break;
            case 2: searchStudent();    break;
            case 3: viewHighScorers();  break;
            case 4: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    }
}

/* STAFF: everything except delete */
void staffMenu() {
    int choice;
    while (1) {
        printf("\n=========== STAFF MENU ===========\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student (by roll)\n");
        printf("4. Update Student\n");
        printf("5. View Toppers (highest marks)\n");
        printf("6. View High Scorers (>= cutoff)\n");
        printf("7. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayStudents();  break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: viewToppers();      break;
            case 6: viewHighScorers();  break;
            case 7: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    }
}

/* GUEST: minimal read-only */
void guestMenu() {
    int choice;
    while (1) {
        printf("\n=========== GUEST MENU ===========\n");
        printf("1. Display All Students\n");
        printf("2. Search Student (by roll)\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent();   break;
            case 3: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    }
}

/* ====================== STUDENT OPERATIONS ====================== */

void addStudent() {
    struct student s;
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error: could not open %s\n", STUDENT_FILE);
        return;
    }

    printf("\n--- Add Student ---\n");
    printf("Roll: ");
    scanf("%d", &s.roll);
    clearInputBuffer();
    printf("Name: ");
    scanf(" %49[^\n]", s.name);
    printf("Marks: ");
    scanf("%f", &s.marks);

    writeStudentLine(fp, s);
    fclose(fp);

    printf("Student added successfully.\n");
}

void displayStudents() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    struct student s;
    char line[256];
    int count = 0;

    printf("\n%-6s %-20s %-6s\n", "Roll", "Name", "Marks");
    printf("---------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s)) {
            printf("%-6d %-20s %-6.2f\n",
                   s.roll, s.name, s.marks);
            count++;
        }
    }

    if (count == 0)
        printf("No records to display.\n");

    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    int roll;
    printf("\n--- Search Student ---\n");
    printf("Enter roll number: ");
    scanf("%d", &roll);

    struct student s;
    char line[256];
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s) && s.roll == roll) {
            printf("\nRecord found:\n");
            printf("Roll : %d\n", s.roll);
            printf("Name : %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student with roll %d not found.\n", roll);

    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    int roll;
    printf("\n--- Update Student ---\n");
    printf("Enter roll to update: ");
    scanf("%d", &roll);
    clearInputBuffer();

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error creating temp file.\n");
        fclose(fp);
        return;
    }

    struct student s;
    char line[256];
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s) && s.roll == roll) {
            printf("Current Name : %s\n", s.name);
            printf("Current Marks: %.2f\n", s.marks);

            printf("New Name : ");
            scanf(" %49[^\n]", s.name);
            printf("New Marks: ");
            scanf("%f", &s.marks);
            clearInputBuffer();

            found = 1;
        }
        writeStudentLine(temp, s);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student updated successfully.\n");
    else
        printf("Student with roll %d not found.\n", roll);
}

void deleteStudent() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    int roll;
    printf("\n--- Delete Student ---\n");
    printf("Enter roll to delete: ");
    scanf("%d", &roll);

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error creating temp file.\n");
        fclose(fp);
        return;
    }

    struct student s;
    char line[256];
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s) && s.roll == roll) {
            found = 1; // skip writing this record
            continue;
        }
        writeStudentLine(temp, s);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student deleted successfully.\n");
    else
        printf("Student with roll %d not found.\n", roll);
}

/* ====================== UNIQUE FEATURES ====================== */

/* Show student(s) with maximum marks */
void viewToppers() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    struct student s;
    char line[256];
    float maxMarks = -1.0f;

    /* First pass: find max marks */
    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s)) {
            if (s.marks > maxMarks)
                maxMarks = s.marks;
        }
    }

    if (maxMarks < 0) {
        printf("No records found.\n");
        fclose(fp);
        return;
    }

    /* Second pass: print all with maxMarks */
    rewind(fp);
    printf("\n--- Toppers (Marks = %.2f) ---\n", maxMarks);
    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s) && s.marks == maxMarks) {
            printf("Roll: %d, Name: %s, Marks: %.2f\n",
                   s.roll, s.name, s.marks);
        }
    }

    fclose(fp);
}

/* Show all students with marks >= cutoff */
void viewHighScorers() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    float cutoff;
    printf("\nEnter marks cutoff: ");
    scanf("%f", &cutoff);

    struct student s;
    char line[256];
    int found = 0;

    printf("\nStudents with marks >= %.2f:\n", cutoff);
    while (fgets(line, sizeof(line), fp)) {
        if (parseStudentLine(line, &s) && s.marks >= cutoff) {
            printf("Roll: %d, Name: %s, Marks: %.2f\n",
                   s.roll, s.name, s.marks);
            found = 1;
        }
    }

    if (!found)
        printf("No students found with marks >= %.2f\n", cutoff);

    fclose(fp);
}

/* ====================== HELPERS ====================== */

int parseStudentLine(const char *line, struct student *s) {
    /* Format in file: roll|name|marks */
    return (sscanf(line, "%d|%49[^|]|%f",
                   &s->roll, s->name, &s->marks) == 3);
}

void writeStudentLine(FILE *fp, struct student s) {
    fprintf(fp, "%d|%s|%.2f\n", s.roll, s.name, s.marks);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}
