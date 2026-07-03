#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

// Structure to store student details
struct Student {
    int roll;
    char name[50];
    char course[30];
    float marks;
};

// Function declarations
void addRecord();
void deleteRecord();
void updateRecord();
void searchRecord();
void displayAllRecords();
int isRollExist(int roll);

int main() {
    int choice;

    printf("=====================================\n");
    printf("   HIGHEST STUDENT MANAGEMENT SYSTEM  \n");
    printf("=====================================\n");

    while (1) {
        printf("\n----------- MENU -----------\n");
        printf("1. Add Student Record\n");
        printf("2. Delete Student Record\n");
        printf("3. Update Student Record\n");
        printf("4. Search Student Record\n");
        printf("5. Display All Records\n");
        printf("6. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecord();
                break;
            case 2:
                deleteRecord();
                break;
            case 3:
                updateRecord();
                break;
            case 4:
                searchRecord();
                break;
            case 5:
                displayAllRecords();
                break;
            case 6:
                printf("Exiting program. Data saved successfully!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Check if a roll number already exists
int isRollExist(int roll) {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return 0;

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll == roll) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// Add a new student record
void addRecord() {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Add Student Record ---\n");
    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    if (isRollExist(s.roll)) {
        printf("Error: Roll number %d already exists!\n", s.roll);
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter Course: ");
    scanf(" %[^\n]", s.course);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);

    printf("Record added successfully!\n");
}

// Delete a student record by roll number
void deleteRecord() {
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n--- Delete Student Record ---\n");
    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll != roll) {
            fwrite(&s, sizeof(struct Student), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found)
        printf("Record with Roll No %d deleted successfully!\n", roll);
    else
        printf("Record with Roll No %d not found!\n", roll);
}

// Update an existing student record
void updateRecord() {
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("Error opening file or no records exist!\n");
        return;
    }

    printf("\n--- Update Student Record ---\n");
    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1;
            printf("Enter New Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter New Course: ");
            scanf(" %[^\n]", s.course);
            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(struct Student), SEEK_CUR);
            fwrite(&s, sizeof(struct Student), 1, fp);
            printf("Record updated successfully!\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Record with Roll No %d not found!\n", roll);
}

// Search for a student record by roll number
void searchRecord() {
    struct Student s;
    int roll, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("Error opening file or no records exist!\n");
        return;
    }

    printf("\n--- Search Student Record ---\n");
    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1;
            printf("\n----- Record Found -----\n");
            printf("Roll No : %d\n", s.roll);
            printf("Name    : %s\n", s.name);
            printf("Course  : %s\n", s.course);
            printf("Marks   : %.2f\n", s.marks);
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Record with Roll No %d not found!\n", roll);
}

// Display all student records
void displayAllRecords() {
    struct Student s;
    int count = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n===================== ALL STUDENT RECORDS =====================\n");
    printf("%-10s %-20s %-15s %-10s\n", "Roll No", "Name", "Course", "Marks");
    printf("-----------------------------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        printf("%-10d %-20s %-15s %-10.2f\n", s.roll, s.name, s.course, s.marks);
        count++;
    }

    printf("-----------------------------------------------------------------\n");

    if (count == 0)
        printf("No records to display!\n");
    else
        printf("Total Records: %d\n", count);

    fclose(fp);
}
