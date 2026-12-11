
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

void strInput(char *s, int n) {
    fgets(s, n, stdin);
    s[strcspn(s, "\n")] = '\0';
}

int number(char *msg) {
    char s[50];
    int n;
    printf("%s", msg);
    fgets(s, sizeof(s), stdin);
    sscanf(s, "%d", &n);
    return n;
}

struct Patient *search(int id) {
    struct Patient *p = head;
    while (p) {
        if (p->id == id) return p;
        p = p->next;
    }
    return NULL;
}

void save() {
    FILE *f = fopen(FILE_NAME, "wb");
    if (!f) return;
    struct Patient *p = head;
    while (p) {
        struct Patient d = *p;
        d.next = NULL;
        fwrite(&d, sizeof(d), 1, f);
        p = p->next;
    }
    fclose(f);
}

void load() {
    FILE *f = fopen(FILE_NAME, "rb");
    if (!f) return;
    struct Patient d;
    while (fread(&d, sizeof(d), 1, f)) {
        struct Patient *p = malloc(sizeof(*p));
        if (!p) break;
        *p = d;
        p->next = NULL;
        if (!head) head = p;
        else {
            struct Patient *t = head;
            while (t->next) t = t->next;
            t->next = p;
        }
    }
    fclose(f);
}

void addPatient() {
    struct Patient *p = malloc(sizeof(*p));
    if (!p) return;

    p->id = number("Enter ID: ");
    if (search(p->id)) {
        printf("ID already exists!\n");
        free(p);
        return;
    }

    printf("Name: "); strInput(p->name, 50);
    p->age = number("Age: ");
    printf("Gender: "); strInput(p->gender, 10);
    printf("Disease: "); strInput(p->disease, 50);
    printf("Doctor: "); strInput(p->doctor, 50);
    printf("Phone: "); strInput(p->phone, 15);
    printf("Date: "); strInput(p->date, 20);

    p->next = NULL;

    if (!head) head = p;
    else {
        struct Patient *t = head;
        while (t->next) t = t->next;
        t->next = p;
    }

    save();
    printf("Patient added!\n");
}

void show(struct Patient *p) {
    printf("\nID:%d Name:%s Age:%d Gender:%s\nDisease:%s Doctor:%s\nPhone:%s Date:%s\n",
    p->id, p->name, p->age, p->gender, p->disease,
    p->doctor, p->phone, p->date);
}

void display() {
    struct Patient *p = head;
    if (!p) printf("No records!\n");
    while (p) {
        show(p);
        p = p->next;
    }
}

void searchPatient() {
    struct Patient *p = search(number("Enter ID: "));
    if (p) show(p);
    else printf("Patient not found!\n");
}

void updatePatient() {
    struct Patient *p = search(number("Enter ID: "));
    if (!p) {
        printf("Not found!\n");
        return;
    }

    printf("New Name: "); strInput(p->name, 50);
    p->age = number("New Age: ");
    printf("Gender: "); strInput(p->gender, 10);
    printf("Disease: "); strInput(p->disease, 50);
    printf("Doctor: "); strInput(p->doctor, 50);
    printf("Phone: "); strInput(p->phone, 15);
    printf("Date: "); strInput(p->date, 20);

    save();
    printf("Updated!\n");
}

void deletePatient() {
    int id = number("Enter ID: ");
    struct Patient *p = head, *prev = NULL;

    while (p && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (!p) {
        printf("Not found!\n");
        return;
    }

    if (prev) prev->next = p->next;
    else head = p->next;

    free(p);
    save();
    printf("Deleted!\n");
}

void sortPatients() {
    struct Patient *i, *j;
    for (i = head; i; i = i->next)
        for (j = i->next; j; j = j->next)
            if (i->id > j->id) {
                struct Patient t = *i;
                *i = *j;
                *j = t;
                struct Patient *n = i->next;
                i->next = j->next;
                j->next = n;
            }

    save();
    printf("Sorted by ID!\n");
}

void emergency() {
    struct Patient *p = head;
    int found = 0;
    while (p) {
        if (!strcmp(p->disease, "Emergency") ||
            !strcmp(p->disease, "emergency")) {
            show(p);
            found = 1;
        }
        p = p->next;
    }
    if (!found) printf("No emergency patients!\n");
}

void countPatients() {
    int n = 0;
    struct Patient *p = head;
    while (p) {
        n++;
        p = p->next;
    }
    printf("Total Patients: %d\n", n);
}

void cleanup() {
    while (head) {
        struct Patient *p = head;
        head = head->next;
        free(p);
    }
}

int main() {
    load();
    int c;

    do {
        printf("\n--- HOSPITAL MANAGEMENT SYSTEM ---\n");
        printf("1.Add  2.Display  3.Search\n");
        printf("4.Update  5.Delete  6.Sort\n");
        printf("7.Emergency  8.Count  9.Save  0.Exit\n");

        c = number("Enter choice: ");

        switch (c) {
            case 1: addPatient(); break;
            case 2: display(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: sortPatients(); break;
            case 7: emergency(); break;
            case 8: countPatients(); break;
            case 9: save(); printf("Saved!\n"); break;
            case 0: save(); printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (c != 0);

    cleanup();
    return 0;
}
