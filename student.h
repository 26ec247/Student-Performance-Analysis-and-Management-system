#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 100
#define SUBJECTS 5

typedef struct
{
    int regNo;
    char name[50];
    char department[30];
    int marks[SUBJECTS];
    float total;
    float average;
    char grade;
    int idType;

    union
    {
        char collegeID[20];
        char admissionID[20];
    } studentID;

} Student;

/* Shared global variables */
extern Student students[MAX_STUDENTS];
extern int studentCount;

/* MEMBER 1 - Student Registration */
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);

/* MEMBER 2 - Marks Management */
void enterMarks(void);
int calculateTotal(int index);
float calculateAverage(int index);
char calculateGrade(int index);

/* MEMBER 3 - Results and Topper */
void displayResult(void);
void findTopper(void);
void displayGradeReport(void);
void classPerformance(void);

/* MEMBER 4 - File Management */
void saveRecords(void);
void loadRecords(void);
void generateReport(void);
void improvementAlert(void);

#endif
