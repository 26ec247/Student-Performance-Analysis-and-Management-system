#include <stdio.h>
#include <string.h>
#include "student.h"

/* Function 1: Add a new student */
void addStudent(void)
{
    if (studentCount >= MAX_STUDENTS)
    {
        printf("\nStudent limit reached!\n");
        return;
    }

    int reg, duplicate = 0;

    printf("\nEnter Register Number: ");
    scanf("%d", &reg);

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].regNo == reg)
        {
            duplicate = 1;
            break;
        }
    }

    if (duplicate)
    {
        printf("\nRegister number already exists!\n");
        return;
    }

    Student *s = &students[studentCount];

    s->regNo = reg;

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s->name);

    printf("Enter Department: ");
    scanf(" %29[^\n]", s->department);

    printf("\nChoose Student ID Type:\n");
    printf("1. College ID\n");
    printf("2. Admission ID\n");
    printf("Enter choice: ");
    scanf("%d", &s->idType);

    if (s->idType == 1)
    {
        printf("Enter College ID: ");
        scanf("%19s", s->studentID.collegeID);
    }
    else if (s->idType == 2)
    {
        printf("Enter Admission ID: ");
        scanf("%19s", s->studentID.admissionID);
    }
    else
    {
        printf("Invalid ID type! Using College ID.\n");
        s->idType = 1;
        printf("Enter College ID: ");
        scanf("%19s", s->studentID.collegeID);
    }

    for (int i = 0; i < SUBJECTS; i++)
    {
        s->marks[i] = -1;
    }

    s->total = 0;
    s->average = 0;
    s->grade = '-';

    studentCount++;

    printf("\nStudent registered successfully!\n");
}

/* Function 2: Display all students */
void displayStudents(void)
{
    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n------ STUDENT LIST ------\n");

    for (int i = 0; i < studentCount; i++)
    {
        Student *s = &students[i];

        printf("\nRegister Number: %d\n", s->regNo);
        printf("Name: %s\n", s->name);
        printf("Department: %s\n", s->department);

        if (s->idType == 1)
            printf("College ID: %s\n", s->studentID.collegeID);
        else
            printf("Admission ID: %s\n", s->studentID.admissionID);
    }
}

/* Function 3: Search student */
void searchStudent(void)
{
    int reg, found = 0;

    printf("\nEnter Register Number to Search: ");
    scanf("%d", &reg);

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].regNo == reg)
        {
            Student *s = &students[i];

            printf("\nStudent Found!\n");
            printf("Register Number: %d\n", s->regNo);
            printf("Name: %s\n", s->name);
            printf("Department: %s\n", s->department);

            if (s->idType == 1)
                printf("College ID: %s\n", s->studentID.collegeID);
            else
                printf("Admission ID: %s\n", s->studentID.admissionID);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent not found!\n");
}

/* Function 4: Update student details */
void updateStudent(void)
{
    int reg, found = 0;

    printf("\nEnter Register Number to Update: ");
    scanf("%d", &reg);

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].regNo == reg)
        {
            Student *s = &students[i];

            printf("\nEnter New Student Name: ");
            scanf(" %49[^\n]", s->name);

            printf("Enter New Department: ");
            scanf(" %29[^\n]", s->department);

            printf("\nStudent details updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent not found!\n");
}
