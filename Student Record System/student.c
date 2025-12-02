#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
    char first_name[20];
    char last_name[20];
    int roll_no;
    char Class[10];
    char vill[20];
    float per;
};

void addStudent();
void studentRecord();
void searchStudent();
void deleteStudent();

int main() {
    int choice;

    do {
        printf("\n===== STUDENT DATABASE MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Student Records\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Delete Student Record\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                studentRecord();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}

void addStudent() {
    struct student info;
    FILE *fp = fopen("student_info.txt", "ab");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter First Name: ");
    scanf("%s", info.first_name);

    printf("Enter Last Name: ");
    scanf("%s", info.last_name);

    printf("Enter Roll Number: ");
    scanf("%d", &info.roll_no);

    printf("Enter Class: ");
    scanf("%s", info.Class);

    printf("Enter Village: ");
    scanf("%s", info.vill);

    printf("Enter Percentage: ");
    scanf("%f", &info.per);

    fwrite(&info, sizeof(struct student), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

void studentRecord() {
    struct student info;
    FILE *fp = fopen("student_info.txt", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n===== All Student Records =====\n");
    printf("------------------------------------\n");

    while (fread(&info, sizeof(struct student), 1, fp)) {
        printf("Name: %s %s\n", info.first_name, info.last_name);
        printf("Roll No: %d\n", info.roll_no);
        printf("Class: %s\n", info.Class);
        printf("Village: %s\n", info.vill);
        printf("Percentage: %.2f\n", info.per);
        printf("------------------------------------\n");
    }

    fclose(fp);
}

void searchStudent() {
    int roll;
    int found = 0;
    struct student info;
    FILE *fp = fopen("student_info.txt", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);

    while (fread(&info, sizeof(struct student), 1, fp)) {
        if (info.roll_no == roll) {
            printf("\n===== Student Found =====\n");
            printf("Name: %s %s\n", info.first_name, info.last_name);
            printf("Roll No: %d\n", info.roll_no);
            printf("Class: %s\n", info.Class);
            printf("Village: %s\n", info.vill);
            printf("Percentage: %.2f\n", info.per);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with Roll No %d not found.\n", roll);
    }

    fclose(fp);
}

void deleteStudent() {
    int roll;
    int found = 0;
    struct student info;

    FILE *fp = fopen("student_info.txt", "rb");
    FILE *temp = fopen("temp.txt", "wb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);

    while (fread(&info, sizeof(struct student), 1, fp)) {
        if (info.roll_no != roll) {
            fwrite(&info, sizeof(struct student), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("student_info.txt");
    rename("temp.txt", "student_info.txt");

    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Student with Roll No %d not found.\n", roll);
}
