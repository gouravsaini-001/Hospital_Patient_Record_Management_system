
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "patients.dat"

struct Patient {
    int id, age;
    char name[50], gender[10], disease[50];
    char doctor[50], phone[15], date[20];
    struct Patient *next;
};

struct Patient *head = NULL;

void input(char *s, int n) {
    scanf(" %*c");
    fgets(s, n, stdin);
    s[strcspn(s, "\n")] = 0;
}

void addPatient() {
    struct Patient *p = malloc(sizeof(struct Patient)), *t = head;
    if (!p) return;

    printf("ID: "); scanf("%d", &p->id);

    while (t) {
        if (t->id == p->id) {
            printf("ID already exists!\n");
            free(p); return;
        }
        t = t->next;
    }

    printf("Name: "); input(p->name, 50);
    printf("Age: "); scanf("%d", &p->age);
    printf("Gender: "); input(p->gender, 10);
    printf("Disease: "); input(p->disease, 50);
    printf("Doctor: "); input(p->doctor, 50);
    printf("Phone: "); input(p->phone, 15);
    printf("Admission Date: "); input(p->date, 20);

    p->next = NULL;

    if (!head) head = p;
    else {
        t = head;
        while (t->next) t = t->next;
        t->next = p;
    }
    printf("Patient added!\n");
}

void show(struct Patient *p) {
    printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\nDisease: %s\nDoctor: %s\nPhone: %s\nDate: %s\n",
    p->id, p->name, p->age, p->gender, p->disease,
    p->doctor, p->phone, p->date);
}

struct Patient *search(int id) {
    struct Patient *t = head;
    while (t && t->id != id) t = t->next;
    return t;
}

void display() {
    struct Patient *t = head;
    if (!t) printf("No records found!\n");
    while (t) { show(t); t = t->next; }
}

void searchPatient() {
    int id;
    printf("Enter ID: "); scanf("%d", &id);
    struct Patient *p = search(id);
    if (p) show(p);
    else printf("Patient not found!\n");
}

void updatePatient() {
    int id;
    printf("Enter ID: "); scanf("%d", &id);
    struct Patient *p = search(id);
    if (!p) { printf("Not found!\n"); return; }

    printf("New Name: "); input(p->name, 50);
    printf("New Age: "); scanf("%d", &p->age);
    printf("New Gender: "); input(p->gender, 10);
    printf("New Disease: "); input(p->disease, 50);
    printf("New Doctor: "); input(p->doctor, 50);
    printf("New Phone: "); input(p->phone, 15);
    printf("New Date: "); input(p->date, 20);
    printf("Record updated!\n");
}

void deletePatient() {
    int id;
    struct Patient *t = head, *prev = NULL;
    printf("Enter ID: "); scanf("%d", &id);

    while (t && t->id != id) {
        prev = t; t = t->next;
    }
    if (!t) { printf("Not found!\n"); return; }

    if (prev) prev->next = t->next;
    else head = t->next;

    free(t);
    printf("Patient deleted!\n");
}

void sortPatients() {
    struct Patient *i, *j;
    if (!head) return;

    for (i = head; i->next; i = i->next)
        for (j = i->next; j; j = j->next)
            if (i->id > j->id) {
                struct Patient temp = *i;
                *i = *j; *j = temp;
                struct Patient *n = i->next;
                i->next = j->next;
                j->next = n;
            }
    printf("Records sorted!\n");
}

void emergency() {
    struct Patient *t = head;
    int found = 0;
    while (t) {
        if (!strcmp(t->disease, "Emergency") ||
            !strcmp(t->disease, "emergency")) {
            show(t); found = 1;
        }
        t = t->next;
    }
    if (!found) printf("No emergency records!\n");
}

void countPatients() {
    int count = 0;
    struct Patient *t = head;
    while (t) { count++; t = t->next; }
    printf("Total Patients: %d\n", count);
}

void save() {
    FILE *f = fopen(FILE_NAME, "wb");
    struct Patient *t = head;
    if (!f) { printf("Save failed!\n"); return; }
    while (t) {
        struct Patient p = *t;
        p.next = NULL;
        fwrite(&p, sizeof(p), 1, f);
        t = t->next;
    }
    fclose(f);
    printf("Records saved!\n");
}

void load() {
    FILE *f = fopen(FILE_NAME, "rb");
    struct Patient p, *t;
    if (!f) return;

    while (fread(&p, sizeof(p), 1, f) == 1) {
        t = malloc(sizeof(p));
        if (!t) break;
        *t = p;
        t->next = NULL;
        if (!head) head = t;
        else {
            struct Patient *last = head;
            while (last->next) last = last->next;
            last->next = t;
        }
    }
    fclose(f);
}

void cleanup() {
    while (head) {
        struct Patient *t = head;
        head = head->next;
        free(t);
    }
}

int main() {
    int ch;
    load();

    do {
        printf("\n--- HOSPITAL PATIENT RECORD SYSTEM ---\n");
        printf("1.Add  2.Display  3.Search  4.Update\n");
        printf("5.Delete  6.Sort  7.Emergency  8.Count\n");
        printf("9.Save  0.Exit\nChoice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addPatient(); break;
            case 2: display(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: sortPatients(); break;
            case 7: emergency(); break;
            case 8: countPatients(); break;
            case 9: save(); break;
            case 0: save(); printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (ch != 0);

    cleanup();
    return 0;
}
