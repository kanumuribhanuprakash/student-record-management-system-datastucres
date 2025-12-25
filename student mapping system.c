#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    float marks;
    float cgpa;
    int year;
    char club[50];
    struct Student *next;
};

struct Student *head = NULL;

// Function prototypes
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void filterByYear();
void filterByClub();
void calculateAverageCGPA();

int main() {
    int choice;
    while (1) {
        printf("\n==== STUDENT RECORD MANAGEMENT SYSTEM ====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Filter Students by Year\n");
        printf("7. Filter Students by Club\n");
        printf("8. Calculate Average CGPA\n");
        printf("9. Exit\n");
        printf("------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: filterByYear(); break;
            case 7: filterByClub(); break;
            case 8: calculateAverageCGPA(); break;
            case 9: 
                printf("Exiting program... 👋\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Function to add student
void addStudent() {
    struct Student *newStudent = (struct Student*)malloc(sizeof(struct Student));
    if (newStudent == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter ID: ");
    scanf("%d", &newStudent->id);
    printf("Enter Name: ");
    scanf(" %[^\n]", newStudent->name);
    printf("Enter Age: ");
    scanf("%d", &newStudent->age);
    printf("Enter Marks: ");
    scanf("%f", &newStudent->marks);
    printf("Enter CGPA: ");
    scanf("%f", &newStudent->cgpa);
    printf("Enter Year (1-4): ");
    scanf("%d", &newStudent->year);
    printf("Enter Club Joined (or 'None'): ");
    scanf(" %[^\n]", newStudent->club);

    newStudent->next = NULL;

    if (head == NULL)
        head = newStudent;
    else {
        struct Student *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newStudent;
    }

    printf("✅ Student added successfully!\n");
}

// Display all students
void displayStudents() {
    struct Student *temp = head;
    if (temp == NULL) {
        printf("⚠️ No records found.\n");
        return;
    }

    printf("\n---- Student Records ----\n");
    while (temp != NULL) {
        printf("ID: %d | Name: %s | Age: %d | Marks: %.2f | CGPA: %.2f | Year: %d | Club: %s\n",
               temp->id, temp->name, temp->age, temp->marks, temp->cgpa, temp->year, temp->club);
        temp = temp->next;
    }
}

// Search student by ID
void searchStudent() {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);

    struct Student *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("\n✅ Record Found:\n");
            printf("ID: %d | Name: %s | Age: %d | Marks: %.2f | CGPA: %.2f | Year: %d | Club: %s\n",
                   temp->id, temp->name, temp->age, temp->marks, temp->cgpa, temp->year, temp->club);
            return;
        }
        temp = temp->next;
    }
    printf("❌ Student not found.\n");
}

// Update student record
void updateStudent() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);
    struct Student *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", temp->name);
            printf("Enter new Age: ");
            scanf("%d", &temp->age);
            printf("Enter new Marks: ");
            scanf("%f", &temp->marks);
            printf("Enter new CGPA: ");
            scanf("%f", &temp->cgpa);
            printf("Enter new Year: ");
            scanf("%d", &temp->year);
            printf("Enter new Club: ");
            scanf(" %[^\n]", temp->club);
            printf("✅ Record updated successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("❌ Student not found.\n");
}

// Delete student record
void deleteStudent() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    struct Student *temp = head, *prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("❌ Student not found.\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("✅ Record deleted successfully!\n");
}

// Filter by year
void filterByYear() {
    int year;
    printf("Enter Year (1-4) to filter: ");
    scanf("%d", &year);

    struct Student *temp = head;
    int found = 0;
    printf("\n---- Students in Year %d ----\n", year);
    while (temp != NULL) {
        if (temp->year == year) {
            printf("ID: %d | Name: %s | CGPA: %.2f | Club: %s\n",
                   temp->id, temp->name, temp->cgpa, temp->club);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found)
        printf("No students found in this year.\n");
}

// Filter by club
void filterByClub() {
    char clubName[50];
    printf("Enter Club name to filter: ");
    scanf(" %[^\n]", clubName);

    struct Student *temp = head;
    int found = 0;
    printf("\n---- Students in Club '%s' ----\n", clubName);
    while (temp != NULL) {
        if (strcasecmp(temp->club, clubName) == 0) {
            printf("ID: %d | Name: %s | Year: %d | CGPA: %.2f\n",
                   temp->id, temp->name, temp->year, temp->cgpa);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found)
        printf("No students found in this club.\n");
}

// Calculate average CGPA
void calculateAverageCGPA() {
    struct Student *temp = head;
    int count = 0;
    float total = 0.0;

    if (temp == NULL) {
        printf("⚠️ No records to calculate.\n");
        return;
    }

    while (temp != NULL) {
        total += temp->cgpa;
        count++;
        temp = temp->next;
    }

    printf("📊 Average CGPA of all students: %.2f\n", total / count);
}