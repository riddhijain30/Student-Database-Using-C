#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME_LEN 50
#define FILE_NAME "students.bin"

//Student structure
typedef struct {
    int roll_no;
    char name[MAX_NAME_LEN];
    float gpa;
} Student;

Student *database = NULL;
int student_count = 0;
int capacity = 0;
void add_student() {
    // If array is full, double its capacity
    if (student_count == capacity) {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        Student *temp = realloc(database, capacity * sizeof(Student));
        if (temp == NULL) {
            printf("Error: Memory allocation failed!\n");
            return;
        }
        database = temp;
    }

    Student s;
    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll_no);
    
    // Clear buffer before reading string input
    getchar(); 
    
    printf("Enter Full Name: ");
    fgets(s.name, MAX_NAME_LEN, stdin);
    s.name[strcspn(s.name, "\n")] = 0; // Remove trailing newline character

    printf("Enter GPA (0.0 - 4.0): ");
    scanf("%f", &s.gpa);

    database[student_count] = s;
    student_count++;

    printf("Student added successfully!\n");
}
void display_all() {
    if (student_count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n%-10s %-30s %-5s\n", "Roll No", "Name", "GPA");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < student_count; i++) {
        printf("%-10d %-30s %-5.2f\n", database[i].roll_no, database[i].name, database[i].gpa);
    }
}
void save_to_file() {
    FILE *file = fopen(FILE_NAME, "wb");
    if (file == NULL) {
        printf("Error opening file for saving!\n");
        return;
    }

    // Write the count first, then the array data
    fwrite(&student_count, sizeof(int), 1, file);
    fwrite(database, sizeof(Student), student_count, file);

    fclose(file);
    printf("✓ Data saved to %s successfully!\n", FILE_NAME);
}

void load_from_file() {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        // File doesn't exist yet
        return;
    }

    // Read total saved student count
    fread(&student_count, sizeof(int), 1, file);
    capacity = student_count;

    if (student_count > 0) {
        database = malloc(capacity * sizeof(Student));
        if (database != NULL) {
            fread(database, sizeof(Student), student_count, file);
            printf("Loaded %d record(s) from disk.\n", student_count);
        }
    }

    fclose(file);
}
int main() {
    load_from_file(); // Load past data on startup

    int choice;
    do {
        printf("\n====================================\n");
        printf("      STUDENT DATABASE SYSTEM       \n");
        printf("====================================\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Save & Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_all();
                break;
            case 3:
                save_to_file();
                free(database); // Always free dynamic memory before exit!
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 3);

    return 0;
}
