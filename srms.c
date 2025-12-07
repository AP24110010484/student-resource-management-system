#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 100

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    float score;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Cannot add more students.\n");
        return;
    }

    Student s;
    printf("Enter student ID: ");
    scanf("%d", &s.id);
    getchar();

    printf("Enter name: ");
    fgets(s.name, NAME_LEN, stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter age: ");
    scanf("%d", &s.age);

    printf("Enter score: ");
    scanf("%f", &s.score);

    students[student_count++] = s;
    printf("Student added.\n");
}

void display_students() {
    if (student_count == 0) {
        printf("No students to display.\n");
        return;
    }

    printf("\n---- Student List ----\n");
    for (int i = 0; i < student_count; i++) {
        printf("ID: %d | Name: %s | Age: %d | Score: %.2f\n",
               students[i].id, students[i].name,
               students[i].age, students[i].score);
    }
}

void search_student() {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            printf("Found: ID: %d | Name: %s | Age: %d | Score: %.2f\n",
                   students[i].id, students[i].name,
                   students[i].age, students[i].score);
            return;
        }
    }
    printf("Student not found.\n");
}

void update_student() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            printf("Enter new name: ");
            fgets(students[i].name, NAME_LEN, stdin);
            students[i].name[strcspn(students[i].name, "\n")] = '\0';

            printf("Enter new age: ");
            scanf("%d", &students[i].age);

            printf("Enter new score: ");
            scanf("%f", &students[i].score);

            printf("Student updated.\n");
            return;
        }
    }
    printf("Student not found.\n");
}

void delete_student() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id) {
            // shift left
            for (int j = i; j < student_count - 1; j++) {
                students[j] = students[j + 1];
            }
            student_count--;
            printf("Student removed.\n");
            return;
        }
    }
    printf("Student not found.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add student\n");
        printf("2. Display students\n");
        printf("3. Search student\n");
        printf("4. Update student\n");
        printf("5. Delete student\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: add_student(); break;
            case 2: display_students(); break;
            case 3: search_student(); break;
            case 4: update_student(); break;
            case 5: delete_student(); break;
            case 6: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice.\n");
        }
    }

    return 0;
}
