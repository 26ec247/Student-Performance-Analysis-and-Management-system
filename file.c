#include <stdio.h>
#include "student.h"

/* Shared student records */
Student students[MAX_STUDENTS];
int studentCount = 0;

/* Function 1: Save student records */
void saveRecords(void)
{
    FILE *fp = fopen("students.dat", "wb");

    if (fp == NULL)
    {
        printf("Unable to save records!\n");
        return;
    }

    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(students, sizeof(Student), studentCount, fp);

    fclose(fp);
    printf("Records saved successfully!\n");
}

/* Function 2: Load student records */
void loadRecords(void)
{
    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("No previous records found. Starting a new file.\n");
        return;
    }

    int count;

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > MAX_STUDENTS)
    {
        printf("Invalid records file. Starting with empty records.\n");
        fclose(fp);
        return;
    }

    if (fread(students, sizeof(Student), count, fp) != (size_t)count)
    {
        printf("Unable to read all records. Starting with empty records.\n");
        studentCount = 0;
        fclose(fp);
        return;
    }

    studentCount = count;
    fclose(fp);

    printf("%d student record(s) loaded successfully!\n", studentCount);
}

/* Function 3: Generate a performance report */
void generateReport(void)
{
    FILE *fp = fopen("performance_report.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to create report!\n");
        return;
    }

    fprintf(fp, "STUDENT PERFORMANCE REPORT\n");
    fprintf(fp, "==========================\n\n");

    for (int i = 0; i < studentCount; i++)
    {
        int complete = 1;

        for (int j = 0; j < SUBJECTS; j++)
        {
            if (students[i].marks[j] < 0 ||
                students[i].marks[j] > 100)
            {
                complete = 0;
                break;
            }
        }

        fprintf(fp, "Register Number: %d\n", students[i].regNo);
        fprintf(fp, "Name: %s\n", students[i].name);
        fprintf(fp, "Department: %s\n", students[i].department);

        if (complete)
        {
            fprintf(fp, "Marks: ");

            for (int j = 0; j < SUBJECTS; j++)
                fprintf(fp, "%d ", students[i].marks[j]);

            fprintf(fp, "\nTotal: %.0f\n", students[i].total);
            fprintf(fp, "Average: %.2f\n", students[i].average);
            fprintf(fp, "Grade: %c\n", students[i].grade);
        }
        else
        {
            fprintf(fp, "Result: Marks not yet completed\n");
        }

        fprintf(fp, "--------------------------\n");
    }

    fclose(fp);
    printf("Performance report created: performance_report.txt\n");
}

/* Function 4: Student improvement alert */
void improvementAlert(void)
{
    int found = 0;

    printf("\nSTUDENT IMPROVEMENT ALERT\n");
    printf("=========================\n");

    for (int i = 0; i < studentCount; i++)
    {
        int complete = 1;
        int weakestSubject = 0;

        for (int j = 0; j < SUBJECTS; j++)
        {
            if (students[i].marks[j] < 0 ||
                students[i].marks[j] > 100)
            {
                complete = 0;
                break;
            }

            if (students[i].marks[j] <
                students[i].marks[weakestSubject])
            {
                weakestSubject = j;
            }
        }

        if (complete)
        {
            float average = calculateAverage(i);

            if (average < 50)
            {
                found = 1;

                printf("\nRegister Number: %d\n", students[i].regNo);
                printf("Name: %s\n", students[i].name);
                printf("Average: %.2f\n", average);
                printf("Needs improvement in Subject %d.\n",
                       weakestSubject + 1);
                printf("Suggestion: Give more practice to this subject.\n");
            }
        }
    }

    if (!found)
        printf("No students currently need an improvement alert.\n");
}
