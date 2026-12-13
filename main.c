#include <stdio.h>
#include "student.h"

int main(void)
{
    int choice;

    /* Load previously saved records */
    loadRecords();

    do
    {
        printf("\n====================================\n");
        printf(" STUDENT PERFORMANCE MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Enter Marks\n");
        printf("6. Display Individual Result\n");
        printf("7. Find Class Topper\n");
        printf("8. Display Grade Report\n");
        printf("9. Class Performance\n");
        printf("10. Generate Performance Report\n");
        printf("11. Student Improvement Alert\n");
        printf("12. Save Records\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear invalid input */
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                saveRecords();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                saveRecords();
                break;

            case 5:
                enterMarks();
                saveRecords();
                break;

            case 6:
                displayResult();
                break;

            case 7:
                findTopper();
                break;

            case 8:
                displayGradeReport();
                break;

            case 9:
                classPerformance();
                break;

            case 10:
                generateReport();
                break;

            case 11:
                improvementAlert();
                break;

            case 12:
                saveRecords();
                break;

            case 0:
                saveRecords();
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Please select again.\n");
        }

    } while (choice != 0);

    return 0;  
}

