#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    float marks;
} Student;

typedef struct Node {
    Student data;
    struct Node* next;
} Node;

// Function prototypes
Node* addStudent(Node* head, int id, char* name, float marks);
void displayStudents(Node* head);
Node* deleteStudent(Node* head, int id);
Node* updateStudent(Node* head, int id);
Node* searchStudent(Node* head, char* name);
void saveToFile(Node* head, const char* filename);
Node* loadFromFile(const char* filename);

int main() {
    Node* head = NULL;
    int choice, id;
    char name[NAME_LEN];
    float marks;
    
    // Load from file if exists
    head = loadFromFile("students.dat");

    do {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n2. Display All Students\n3. Delete Student\n");
        printf("4. Update Student\n5. Search Student\n6. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter ID: ");
                scanf("%d", &id);
                printf("Enter Name: ");
                scanf(" %[^\n]", name);
                printf("Enter Marks: ");
                scanf("%f", &marks);
                head = addStudent(head, id, name, marks);
                break;
            case 2:
                displayStudents(head);
                break;
            case 3:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                head = deleteStudent(head, id);
                break;
            case 4:
                printf("Enter ID to update: ");
                scanf("%d", &id);
                head = updateStudent(head, id);
                break;
            case 5:
                printf("Enter Name to search: ");
                scanf(" %[^\n]", name);
                searchStudent(head, name);
                break;
            case 6:
                saveToFile(head, "students.dat");
                printf("Saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 6);

    // Free memory
    Node* temp;
    while(head) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}

// Add student to the linked list
Node* addStudent(Node* head, int id, char* name, float marks) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.id = id;
    strcpy(newNode->data.name, name);
    newNode->data.marks = marks;
    newNode->next = head;
    printf("Student added successfully.\n");
    return newNode;
}

// Display all students
void displayStudents(Node* head) {
    if (!head) {
        printf("No students to display.\n");
        return;
    }
    printf("\nID\tName\t\tMarks\n");
    printf("-----------------------------\n");
    while(head) {
        printf("%d\t%s\t%.2f\n", head->data.id, head->data.name, head->data.marks);
        head = head->next;
    }
}

// Delete student by ID
Node* deleteStudent(Node* head, int id) {
    Node *temp = head, *prev = NULL;
    while(temp && temp->data.id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp) {
        printf("Student not found.\n");
        return head;
    }
    if (!prev) head = temp->next;
    else prev->next = temp->next;
    free(temp);
    printf("Student deleted.\n");
    return head;
}

// Update student by ID
Node* updateStudent(Node* head, int id) {
    Node* temp = head;
    while(temp && temp->data.id != id) temp = temp->next;
    if (!temp) {
        printf("Student not found.\n");
        return head;
    }
    printf("Enter new Name: ");
    scanf(" %[^\n]", temp->data.name);
    printf("Enter new Marks: ");
    scanf("%f", &temp->data.marks);
    printf("Student updated.\n");
    return head;
}

// Search student by name
Node* searchStudent(Node* head, char* name) {
    Node* temp = head;
    int found = 0;
    while(temp) {
        if (strstr(temp->data.name, name)) {
            printf("Found -> ID: %d, Name: %s, Marks: %.2f\n", temp->data.id, temp->data.name, temp->data.marks);
            found = 1;
        }
        temp = temp->next;
    }
    if(!found) printf("No student found with name containing '%s'\n", name);
    return head;
}

// Save list to file
void saveToFile(Node* head, const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }
    while(head) {
        fwrite(&head->data, sizeof(Student), 1, fp);
        head = head->next;
    }
    fclose(fp);
}

// Load list from file
Node* loadFromFile(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) return NULL;
    Node* head = NULL;
    Student temp;
    while(fread(&temp, sizeof(Student), 1, fp)) {
        head = addStudent(head, temp.id, temp.name, temp.marks);
    }
    fclose(fp);
    return head;
}
