#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    int priority;
    struct Patient *next;
};

struct Patient *head = NULL;

// Add patient
void addPatient() {
    struct Patient *newNode, *temp;

    newNode = (struct Patient *)malloc(sizeof(struct Patient));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Patient Name: ");
    scanf(" %49[^\n]", newNode->name);

    printf("Enter Patient Age: ");
    scanf("%d", &newNode->age);

    if (newNode->age <= 0) {
        printf("Invalid age!\n");
        free(newNode);
        return;
    }

    printf("Priority (1 = High, 0 = Normal): ");
    scanf("%d", &newNode->priority);

    if (newNode->priority != 0 && newNode->priority != 1) {
        printf("Invalid priority!\n");
        free(newNode);
        return;
    }

    newNode->next = NULL;

    // Insert according to priority
    if (head == NULL || newNode->priority > head->priority) {
        newNode->next = head;
        head = newNode;
    } else {
        temp = head;

        while (temp->next != NULL &&
               temp->next->priority >= newNode->priority) {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    printf("Patient added successfully!\n");
}

// Display patient queue
void displayPatients() {
    struct Patient *temp = head;

    if (head == NULL) {
        printf("Patient queue is empty!\n");
        return;
    }

    printf("\n===== PATIENT QUEUE =====\n");

    while (temp != NULL) {
        printf("\nPatient ID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nAge: %d", temp->age);
        printf("\nPriority: %s\n",
               temp->priority == 1 ? "High" : "Normal");

        temp = temp->next;
    }
}

// Serve next patient
void servePatient() {
    struct Patient *temp;

    if (head == NULL) {
        printf("No patients waiting!\n");
        return;
    }

    temp = head;

    printf("Serving patient: %s\n", temp->name);

    head = head->next;

    free(temp);

    printf("Patient served successfully!\n");
}

// Search patient by ID
void searchPatient() {
    struct Patient *temp = head;
    int id;

    printf("Enter Patient ID to search: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nPatient Found!\n");
            printf("ID: %d\n", temp->id);
            printf("Name: %s\n", temp->name);
            printf("Age: %d\n", temp->age);
            printf("Priority: %s\n",
                   temp->priority == 1 ? "High" : "Normal");
            return;
        }

        temp = temp->next;
    }

    printf("Patient not found!\n");
}

// Delete patient by ID
void deletePatient() {
    struct Patient *temp = head;
    struct Patient *prev = NULL;
    int id;

    printf("Enter Patient ID to delete: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Patient not found!\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);

    printf("Patient deleted successfully!\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n===== HOSPITAL PATIENT QUEUE =====\n");
        printf("1. Add Patient\n");
        printf("2. Display Patients\n");
        printf("3. Serve Patient\n");
        printf("4. Search Patient\n");
        printf("5. Delete Patient\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPatient();
                break;

            case 2:
                displayPatients();
                break;

            case 3:
                servePatient();
                break;

            case 4:
                searchPatient();
                break;

            case 5:
                deletePatient();
                break;

            case 6:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    // Free remaining memory
    while (head != NULL) {
        struct Patient *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
