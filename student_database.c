#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float marks;
};

void addStudent(struct Student **students, int *count) {
    *students = realloc(*students, (*count + 1) * sizeof(struct Student));
    printf("Enter student ID: ");
    scanf("%d", &(*students)[*count].id);
    printf("Enter student name: ");
    scanf(" %[^\n]", (*students)[*count].name);
    printf("Enter student marks: ");
    scanf("%f", &(*students)[*count].marks);
    (*count)++;
}

void displayStudents(struct Student *students, int count) {
    if (count == 0) {
        printf("No student records available.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, Marks: %.2f\n", students[i].id, students[i].name, students[i].marks);
    }
}

void searchStudent(struct Student *students, int count) {
    int id, found = 0;
    printf("Enter student ID to search: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("ID: %d, Name: %s, Marks: %.2f\n", students[i].id, students[i].name, students[i].marks);
            found = 1;
            break;
        }
    }
    if (!found) printf("Student with ID %d not found.\n", id);
}

void deleteStudent(struct Student **students, int *count) {
    int id, index = -1;
    printf("Enter student ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < *count; i++) {
        if ((*students)[i].id == id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    for (int i = index; i < *count - 1; i++) {
        (*students)[i] = (*students)[i + 1];
    }
    *students = realloc(*students, (*count - 1) * sizeof(struct Student));
    (*count)--;
    printf("Student with ID %d deleted.\n", id);
}

int main() {
    struct Student *students = NULL;
    int count = 0, choice;
    do {
        printf("\n===== Dynamic Student Database =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(&students, &count); break;
            case 2: displayStudents(students, count); break;
            case 3: searchStudent(students, count); break;
            case 4: deleteStudent(&students, &count); break;
            case 5: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    free(students);
    return 0;
}
