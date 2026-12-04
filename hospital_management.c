
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "patients.dat"

struct Patient {
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char doctor[50];
    char phone[15];
    char admissionDate[20];
    struct Patient *next;
};

struct Patient *head = NULL;

struct Patient* createPatient() {
    struct Patient *newPatient;

    newPatient = (struct Patient*)malloc(sizeof(struct Patient));

    if (newPatient == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    printf("Enter Patient ID: ");
    scanf("%d", &newPatient->id);

    printf("Enter Name: ");
    scanf(" %49[^\n]", newPatient->name);

    printf("Enter Age: ");
    scanf("%d", &newPatient->age);

    printf("Enter Gender: ");
    scanf(" %9[^\n]", newPatient->gender);

    printf("Enter Disease: ");
    scanf(" %49[^\n]", newPatient->disease);

    printf("Enter Doctor Name: ");
    scanf(" %49[^\n]", newPatient->doctor);

    printf("Enter Phone Number: ");
    scanf(" %14[^\n]", newPatient->phone);

    printf("Enter Admission Date: ");
    scanf(" %19[^\n]", newPatient->admissionDate);

    newPatient->next = NULL;

    return newPatient;
}

void addPatient() {
    struct Patient *newPatient;
    struct Patient *temp;

    newPatient = createPatient();

    if (newPatient == NULL)
        return;

    temp = head;

    while (temp != NULL) {
        if (temp->id == newPatient->id) {
            printf("Patient ID already exists!\n");
            free(newPatient);
            return;
        }
        temp = temp->next;
    }

    if (head == NULL) {
        head = newPatient;
    } else {
        temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newPatient;
    }

    printf("\nPatient added successfully!\n");
}

void displayPatients() {
    struct Patient *temp = head;

    if (head == NULL) {
        printf("\nNo patient records found!\n");
        return;
    }

    printf("\n========== PATIENT RECORDS ==========\n");

    while (temp != NULL) {
        printf("\nPatient ID: %d\n", temp->id);
        printf("Name: %s\n", temp->name);
        printf("Age: %d\n", temp->age);
        printf("Gender: %s\n", temp->gender);
        printf("Disease: %s\n", temp->disease);
        printf("Doctor: %s\n", temp->doctor);
        printf("Phone: %s\n", temp->phone);
        printf("Admission Date: %s\n", temp->admissionDate);

        temp = temp->next;
    }
}

void searchPatient() {
    int id;
    struct Patient *temp = head;

    printf("Enter Patient ID to search: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nPatient Found!\n");
            printf("ID: %d\n", temp->id);
            printf("Name: %s\n", temp->name);
            printf("Age: %d\n", temp->age);
            printf("Gender: %s\n", temp->gender);
            printf("Disease: %s\n", temp->disease);
            printf("Doctor: %s\n", temp->doctor);
            printf("Phone: %s\n", temp->phone);
            printf("Admission Date: %s\n", temp->admissionDate);
            return;
        }

        temp = temp->next;
    }

    printf("\nPatient not found!\n");
}

void updatePatient() {
    int id;
    struct Patient *temp = head;

    printf("Enter Patient ID to update: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", temp->name);

            printf("Enter New Age: ");
            scanf("%d", &temp->age);

            printf("Enter New Gender: ");
            scanf(" %9[^\n]", temp->gender);

            printf("Enter New Disease: ");
            scanf(" %49[^\n]", temp->disease);

            printf("Enter New Doctor Name: ");
            scanf(" %49[^\n]", temp->doctor);

            printf("Enter New Phone Number: ");
            scanf(" %14[^\n]", temp->phone);

            printf("Enter New Admission Date: ");
            scanf(" %19[^\n]", temp->admissionDate);

            printf("\nPatient record updated successfully!\n");
            return;
        }

        temp = temp->next;
    }

    printf("\nPatient not found!\n");
}

void deletePatient() {
    int id;
    struct Patient *temp = head;
    struct Patient *prev = NULL;

    printf("Enter Patient ID to delete: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL) {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }

            free(temp);

            printf("\nPatient deleted successfully!\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nPatient not found!\n");
}

void sortPatients() {
    struct Patient *i, *j;
    struct Patient temp;

    if (head == NULL || head->next == NULL) {
        printf("\nNot enough records to sort!\n");
        return;
    }

    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->id > j->id) {
                temp = *i;
                *i = *j;
                *j = temp;

                struct Patient *nextNode = i->next;
                i->next = j->next;
                j->next = nextNode;
            }
        }
    }

    printf("\nPatients sorted by ID successfully!\n");
}

void countPatients() {
    int count = 0;
    struct Patient *temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    printf("\nTotal Patients: %d\n", count);
}

void emergencyPatients() {
    struct Patient *temp = head;
    int found = 0;

    printf("\n========== EMERGENCY PATIENTS ==========\n");

    while (temp != NULL) {
        if (strcmp(temp->disease, "Emergency") == 0 ||
            strcmp(temp->disease, "emergency") == 0) {

            printf("\nID: %d\n", temp->id);
            printf("Name: %s\n", temp->name);
            printf("Doctor: %s\n", temp->doctor);

            found = 1;
        }

        temp = temp->next;
    }

    if (!found) {
        printf("No emergency records found!\n");
    }
}

void saveRecords() {
    FILE *fp;
    struct Patient *temp = head;

    fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("Unable to save records!\n");
        return;
    }

    while (temp != NULL) {
        fwrite(temp, sizeof(struct Patient), 1, fp);
        temp = temp->next;
    }

    fclose(fp);

    printf("\nRecords saved successfully!\n");
}

void loadRecords() {
    FILE *fp;
    struct Patient p;
    struct Patient *newPatient, *temp;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return;

    while (fread(&p, sizeof(struct Patient), 1, fp) == 1) {
        newPatient = (struct Patient*)malloc(sizeof(struct Patient));

        if (newPatient == NULL) {
            printf("Memory allocation failed!\n");
            break;
        }

        *newPatient = p;
        newPatient->next = NULL;

        if (head == NULL) {
            head = newPatient;
        } else {
            temp = head;

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = newPatient;
        }
    }

    fclose(fp);
}

void freeMemory() {
    struct Patient *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    int choice;

    loadRecords();

    do {
        printf("\n========================================\n");
        printf(" HOSPITAL PATIENT RECORD MANAGEMENT\n");
        printf("========================================\n");

        printf("1. Add New Patient\n");
        printf("2. Display All Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient Record\n");
        printf("5. Delete Patient Record\n");
        printf("6. Sort Patients by ID\n");
        printf("7. Emergency Patient Records\n");
        printf("8. Total Patient Count\n");
        printf("9. Save Records\n");
        printf("0. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPatient();
                break;

            case 2:
                displayPatients();
                break;

            case 3:
                searchPatient();
                break;

            case 4:
                updatePatient();
                break;

            case 5:
                deletePatient();
                break;

            case 6:
                sortPatients();
                break;

            case 7:
                emergencyPatients();
                break;

            case 8:
                countPatients();
                break;

            case 9:
                saveRecords();
                break;

            case 0:
                saveRecords();
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    freeMemory();

    return 0;
}
