
#include <stdio.h>

struct Student {
    int id;
    char name[50];
    float marks;
};

// Function to save student records
void saveStudents(struct Student students[], int count) {
    FILE *file = fopen("students.txt", "w");

    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%.2f\n",
                students[i].id,
                students[i].name,
                students[i].marks);
    }

    fclose(file);

    printf("Student records saved successfully!\n");
}

// Function to load student records
void loadStudents(struct Student students[], int *count) {
    FILE *file = fopen("students.txt", "r");

    if (file == NULL) {
        printf("No previous student records found.\n");
        return;
    }

    *count = 0;

    while (*count < 100 &&
           fscanf(file, " %d|%49[^|]|%f",
                  &students[*count].id,
                  students[*count].name,
                  &students[*count].marks) == 3) {

        (*count)++;
    }

    fclose(file);

    printf("%d student record(s) loaded successfully!\n", *count);
}

int main(void) {

    struct Student students[100];

    int count = 0;
    int choice;
    int i;
    int search_id;
    int found;

    // Load previously saved records
    loadStudents(students, &count);

    do {

        printf("\n=== Student Record Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        if (choice == 1) {

            if (count >= 100) {
                printf("Student limit reached!\n");
                continue;
            }

            printf("Enter Student ID: ");
            if (scanf("%d", &students[count].id) != 1) {
                printf("Invalid ID!\n");
                return 1;
            }

            printf("Enter Student Name: ");
            if (scanf(" %49[^\n]", students[count].name) != 1) {
                printf("Invalid name!\n");
                return 1;
            }

            printf("Enter Student Marks: ");
            if (scanf("%f", &students[count].marks) != 1) {
                printf("Invalid marks!\n");
                return 1;
            }

            count++;

            printf("Student added successfully!\n");
        }

        else if (choice == 2) {

            if (count == 0) {
                printf("No student records available.\n");
            }

            else {

                printf("\n--- All Student Records ---\n");

                for (i = 0; i < count; i++) {

                    printf("\nStudent %d\n", i + 1);
                    printf("ID: %d\n", students[i].id);
                    printf("Name: %s\n", students[i].name);
                    printf("Marks: %.2f\n", students[i].marks);
                }
            }
        }

        else if (choice == 3) {

            printf("Enter Student ID to search: ");

            if (scanf("%d", &search_id) != 1) {
                printf("Invalid ID!\n");
                return 1;
            }

            found = 0;

            for (i = 0; i < count; i++) {

                if (students[i].id == search_id) {

                    printf("\nStudent Found!\n");
                    printf("ID: %d\n", students[i].id);
                    printf("Name: %s\n", students[i].name);
                    printf("Marks: %.2f\n", students[i].marks);

                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Student not found.\n");
            }
        }

        else if (choice == 4) {

            // Save records before exiting
            saveStudents(students, count);

            printf("Exiting program. Goodbye!\n");
        }

        else {

            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}
