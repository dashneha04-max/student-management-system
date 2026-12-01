#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    char course[30];
    float marks;
};

void addStudent() {
    FILE *fp = fopen("students.txt", "a");
    struct Student s;
    printf("\nRoll No: ");
    scanf("%d", &s.roll);
    printf("Name: ");
    scanf(" %[^\n]", s.name);
    printf("Course: ");
    scanf(" %[^\n]", s.course);
    printf("Marks: ");
    scanf("%f", &s.marks);
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("\nStudent Added Successfully!\n");
}

void displayStudents() {
    FILE *fp = fopen("students.txt", "r");
    struct Student s;
    printf("\n--- All Students ---\n");
    while(fread(&s, sizeof(s), 1, fp)) {
        printf("Roll: %d | Name: %s | Course: %s | Marks: %.2f\n", s.roll, s.name, s.course, s.marks);
    }
    fclose(fp);
}

void searchStudent() {
    int r, found = 0;
    FILE *fp = fopen("students.txt", "r");
    struct Student s;
    printf("\nEnter Roll to Search: ");
    scanf("%d", &r);
    while(fread(&s, sizeof(s), 1, fp)) {
        if(s.roll == r) {
            printf("Found: %s | %s | Marks: %.2f\n", s.name, s.course, s.marks);
            found = 1;
        }
    }
    if(!found) printf("Student Not Found!\n");
    fclose(fp);
}

int main() {
    int choice;
    while(1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        if(choice == 1) addStudent();
        else if(choice == 2) displayStudents();
        else if(choice == 3) searchStudent();
        else if(choice == 4) break;
        else printf("Wrong choice!\n");
    }
    return 0;
}
