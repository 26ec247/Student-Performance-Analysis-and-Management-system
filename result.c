#include <stdio.h>
#include "student.h"

/* Helper function to check whether all marks are entered */
static int hasCompleteMarks(int index)
{
    for (int i = 0; i < SUBJECTS; i++)
    {
        if (students[index].marks[i] < 0 ||
            students[index].marks[i] > 100)
        {
            return 0;
        }
    }

    return 1;
}


/* Function 1: Display Individual Student Result */
void displayResult(void)
{
    int reg, found = 0;

    printf("\n===== STUDENT RESULT =====\n");

    printf("Enter Register Number: ");
    scanf("%d", &reg);

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].regNo == reg)
        {
            found = 1;

            if (!hasCompleteMarks(i))
            {
                printf("\nMarks are not entered completely!\n");
                return;
            }

            Student *s = &students[i];

            calculateTotal(i);
            calculateAverage(i);
            calculateGrade(i);

            printf("\n===== RESULT DETAILS =====\n");

            printf("Register Number : %d\n", s->regNo);
            printf("Student Name    : %s\n", s->name);
            printf("Department      : %s\n", s->department);

            printf("\nSubject Marks:\n");

            for (int j = 0; j < SUBJECTS; j++)
            {
                printf("Subject %d : %d\n",
                       j + 1, s->marks[j]);
            }

            printf("\nTotal Marks   : %.0f\n", s->total);
            printf("Average Marks : %.2f\n", s->average);
            printf("Grade         : %c\n", s->grade);

            break;
        }
    }

    if (found == 0)
    {
        printf("\nStudent Not Found!\n");
    }
}


/* Function 2: Find Class Topper */
void findTopper(void)
{
    int topperIndex = -1;
    int highestTotal = -1;

    printf("\n===== CLASS TOPPER =====\n");

    for (int i = 0; i < studentCount; i++)
    {
        if (hasCompleteMarks(i))
        {
            int total = calculateTotal(i);

            if (total > highestTotal)
            {
                highestTotal = total;
                topperIndex = i;
            }
        }
    }

    if (topperIndex == -1)
    {
        printf("\nNo complete student results available!\n");
        return;
    }

    calculateAverage(topperIndex);
    calculateGrade(topperIndex);

    Student *s = &students[topperIndex];

    printf("\nClass Topper Details\n");

    printf("Register Number : %d\n", s->regNo);
    printf("Name            : %s\n", s->name);
    printf("Department      : %s\n", s->department);
    printf("Total Marks     : %.0f\n", s->total);
    printf("Average         : %.2f\n", s->average);
    printf("Grade           : %c\n", s->grade);
}


/* Function 3: Display Grade Report */
void displayGradeReport(void)
{
    int completed = 0;

    printf("\n===== STUDENT GRADE REPORT =====\n");

    printf("\nReg.No\tName\t\tAverage\tGrade\n");

    for (int i = 0; i < studentCount; i++)
    {
        if (!hasCompleteMarks(i))
        {
            continue;
        }

        calculateTotal(i);
        calculateAverage(i);
        calculateGrade(i);

        printf("%d\t%-15s\t%.2f\t%c\n",
               students[i].regNo,
               students[i].name,
               students[i].average,
               students[i].grade);

        completed++;
    }

    if (completed == 0)
    {
        printf("\nNo complete results available!\n");
    }
}


/* Function 4: Analyse Class Performance */
void classPerformance(void)
{
    int totalStudents = 0;
    float sumOfAverages = 0;
    float classAverage;

    int excellent = 0;
    int good = 0;
    int average = 0;
    int needsImprovement = 0;

    printf("\n===== CLASS PERFORMANCE =====\n");

    for (int i = 0; i < studentCount; i++)
    {
        if (!hasCompleteMarks(i))
        {
            continue;
        }

        calculateAverage(i);

        sumOfAverages += students[i].average;
        totalStudents++;

        if (students[i].average >= 90)
        {
            excellent++;
        }
        else if (students[i].average >= 75)
        {
            good++;
        }
        else if (students[i].average >= 50)
        {
            average++;
        }
        else
        {
            needsImprovement++;
        }
    }

    if (totalStudents == 0)
    {
        printf("\nNo complete student results available!\n");
        return;
    }

    classAverage = sumOfAverages / totalStudents;

    printf("\nTotal Registered Students : %d\n", studentCount);

    printf("Students With Complete Results : %d\n",
           totalStudents);

    printf("Class Average : %.2f\n", classAverage);

    printf("\nPerformance Analysis:\n");

    printf("Excellent Performance : %d\n", excellent);
    printf("Good Performance      : %d\n", good);
    printf("Average Performance   : %d\n", average);
    printf("Needs Improvement     : %d\n", needsImprovement);
}
