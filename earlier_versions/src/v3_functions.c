/*
 * Student Grading and Ranking System
 * Version 3 (Module 3): functions and modular programming
 *
 * Same behaviour as V2, but each job now has its own function.
 * The input check that was written four times in V2 is written once here.
 *
 * Compile: gcc -Wall -Wextra -std=c11 v3_functions.c -o v3
 */
#include <stdio.h>
#include <stdlib.h>

/* Pass rules and grade bands: VTU B.E./B.Tech Regulations 2025,
   clauses 25OB11.1, 25OB12.0 and 25OB22.0. Credits are sample values. */
#define COURSES       3
#define COURSE_MAX    100
#define PART_MAX      50     /* maximum for CIE and for SEE            */
#define CIE_MIN       20     /* 40% of 50                              */
#define SEE_MIN       18     /* 35% of 50, rounded up                  */
#define TOTAL_MIN     40     /* CIE + SEE                              */
#define MAX_STUDENTS  60

/* Function declarations (prototypes) */
int   readNumber(int min, int max);
int   readSee(int cie);
int   courseCredits(int course);
int   findGradePoint(int cie, int see);
float findSgpa(int creditPoints, int totalCredits);
int   isBetter(int points, int total, int topPoints, int topTotal);
void  printCourseName(int course);
void  printGrade(int gradePoint);
void  printFailReason(int cie, int see);
void  printSummary(int rollNo, int grandTotal, float sgpa, int failed);
void  printTopper(int topCount, int topRoll, int topTotal);

int main(void)
{
    int students, student, course, rollNo;
    int cie, see, gradePoint;
    int grandTotal, creditPoints, totalCredits, failed;
    int topRoll = 0, topPoints = -1, topTotal = -1, topCount = 0;

    printf("=== Student Grading and Ranking System (V3) ===\n");
    printf("How many students (1-%d)? ", MAX_STUDENTS);
    students = readNumber(1, MAX_STUDENTS);

    for (student = 1; student <= students; student++) {
        grandTotal = 0;
        creditPoints = 0;
        totalCredits = 0;
        failed = 0;

        printf("\nStudent %d roll number (1-999): ", student);
        rollNo = readNumber(1, 999);

        for (course = 1; course <= COURSES; course++) {
            printCourseName(course);
            printf("\n  CIE (0-%d): ", PART_MAX);
            cie = readNumber(0, PART_MAX);
            see = readSee(cie);

            gradePoint = findGradePoint(cie, see);
            printf("  Total %d/%d  Grade ", cie + see, COURSE_MAX);
            printGrade(gradePoint);
            if (gradePoint == 0) {
                printFailReason(cie, see);
                failed++;
            }
            printf("\n");

            grandTotal   += cie + see;
            creditPoints += courseCredits(course) * gradePoint;
            totalCredits += courseCredits(course);
        }

        printSummary(rollNo, grandTotal, findSgpa(creditPoints, totalCredits), failed);

        /* Only a student who passed every course can be topper */
        if (failed == 0) {
            if (isBetter(creditPoints, grandTotal, topPoints, topTotal)) {
                topRoll = rollNo;
                topPoints = creditPoints;
                topTotal = grandTotal;
                topCount = 1;
            } else if (creditPoints == topPoints && grandTotal == topTotal) {
                topCount++;
            }
        }
    }

    printTopper(topCount, topRoll, topTotal);
    return 0;
}

/* Keeps asking until the line holds one whole number from min to max. */
int readNumber(int min, int max)
{
    int value = 0, status, ch, extra;

    while (1) {
        status = scanf("%4d", &value);          /* 4 digits at most */
        if (status == EOF) {
            printf("\nInput ended early.\n");
            exit(1);
        }
        extra = 0;
        while ((ch = getchar()) != '\n' && ch != EOF)
            if (ch != ' ' && ch != '\r')
                extra = 1;                      /* something after the number */
        if (status == 1 && extra == 0 && value >= min && value <= max)
            return value;
        printf("  Enter a whole number from %d to %d: ", min, max);
    }
}

/* Reads SEE marks, or returns 0 when the CIE is too low to write the SEE. */
int readSee(int cie)
{
    if (cie < CIE_MIN) {
        printf("  CIE is below %d, so not eligible for SEE (SEE taken as 0)\n", CIE_MIN);
        return 0;
    }
    printf("  SEE (0-%d): ", PART_MAX);
    return readNumber(0, PART_MAX);
}

int courseCredits(int course)
{
    switch (course) {
        case 1:  return 4;      /* Maths   */
        case 2:  return 4;      /* Physics */
        default: return 3;      /* C Prog  */
    }
}

/* Returns 0 for a failed course, otherwise a grade point from 4 to 10. */
int findGradePoint(int cie, int see)
{
    int total = cie + see;      /* local: exists only inside this function */

    if (cie < CIE_MIN || see < SEE_MIN || total < TOTAL_MIN)
        return 0;
    if (total >= 90) return 10;
    if (total >= 80) return 9;
    if (total >= 70) return 8;
    if (total >= 60) return 7;
    if (total >= 55) return 6;
    if (total >= 50) return 5;
    return 4;
}

float findSgpa(int creditPoints, int totalCredits)
{
    return (float)creditPoints / (float)totalCredits;
}

/* Returns 1 if (points, total) beats the topper so far, otherwise 0. */
int isBetter(int points, int total, int topPoints, int topTotal)
{
    if (points != topPoints)
        return points > topPoints;
    return total > topTotal;
}

void printCourseName(int course)
{
    switch (course) {
        case 1:  printf("Maths");   break;
        case 2:  printf("Physics"); break;
        default: printf("C Prog");  break;
    }
}

void printGrade(int gradePoint)
{
    switch (gradePoint) {
        case 10: printf("O");  break;
        case 9:  printf("A+"); break;
        case 8:  printf("A");  break;
        case 7:  printf("B+"); break;
        case 6:  printf("B");  break;
        case 5:  printf("C");  break;
        case 4:  printf("P");  break;
        default: printf("F");  break;
    }
}

/* Says which pass rule was broken. Call it only for a failed course. */
void printFailReason(int cie, int see)
{
    if (cie < CIE_MIN)
        printf("  (CIE below %d)", CIE_MIN);
    else if (see < SEE_MIN)
        printf("  (SEE below %d)", SEE_MIN);
    else
        printf("  (total below %d)", TOTAL_MIN);
}

void printSummary(int rollNo, int grandTotal, float sgpa, int failed)
{
    float percentage = (float)grandTotal * 100 / (COURSES * COURSE_MAX);

    printf("Roll %d: total %d/%d, %.2f%%, SGPA %.2f, %s\n", rollNo, grandTotal,
           COURSES * COURSE_MAX, percentage, sgpa, failed == 0 ? "PASS" : "FAIL");
}

void printTopper(int topCount, int topRoll, int topTotal)
{
    printf("\n----- Class topper -----\n");
    if (topCount == 0)
        printf("No student passed every course.\n");
    else if (topCount == 1)
        printf("Roll %d with total %d\n", topRoll, topTotal);
    else
        printf("%d students are equal at the top; the first is roll %d\n", topCount, topRoll);
}
