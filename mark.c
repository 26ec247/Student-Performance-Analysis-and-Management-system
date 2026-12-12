#include <stdio.h>
#include "student.h"

/* Find student using register number */
static int findStudent(int reg)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].regNo == reg)
            return i;
    }
    return -1;
}

/* Function 1: Enter marks */
void enterMarks(void)
{
    int reg;

    printf("\nEnter Register Number: ");
    scanf("%d", &reg);

    int index = findStudent(reg);

    if (index == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    Student *s = &students[index];

    for (int i = 0; i < SUBJECTS; i++)
    {
        do
        {
            printf("Enter marks for Subject %d (0-100): ", i + 1);
            scanf("%d", &s->marks[i]);

            if (s->marks[i] < 0 || s->marks[i] > 100)
                printf("Invalid marks! Enter between 0 and 100.\n");

        } while (s->marks[i] < 0 || s->marks[i] > 100);
    }

    s->total = calculateTotal(index);
    s->average = calculateAverage(index);
    s->grade = calculateGrade(index);

    printf("\nMarks entered successfully!\n");
}

/* Function 2: Calculate total */
int calculateTotal(int index)
{
    int total = 0;

    for (int i = 0; i < SUBJECTS; i++)
    {
        if (students[index].marks[i] < 0 ||
            students[index].marks[i] > 100)
            return -1;

        total += students[index].marks[i];
    }

    students[index].total = total;
    return total;
}

/* Function 3: Calculate average */
float calculateAverage(int index)
{
    int total = calculateTotal(index);

    if (total == -1)
        return -1;

    students[index].average = (float)total / SUBJECTS;
    return students[index].average;
}

/* Function 4: Calculate grade */
char calculateGrade(int index)
{
    float average = calculateAverage(index);

    if (average < 0)
        return '-';
    else if (average >= 90)
        return 'O';
    else if (average >= 80)
        return 'A';
    else if (average >= 70)
        return 'B';
    else if (average >= 60)
        return 'C';
    else if (average >= 50)
        return 'D';
    else
        return 'F';
}
