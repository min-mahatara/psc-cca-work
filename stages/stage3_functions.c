// Student Grading and Ranking System - Stage 3 (Module 3: functions)
// Same work as Stage 2, but each job is now a function.
#include <stdio.h>
#include <stdlib.h>

#define SUBJECTS 3
#define MAX_MARKS 100        // CIE 50 + SEE 50

int  readNumber(int min, int max);
int  gradePoint(int cie, int see);
void printGrade(int gp);
void printReason(int cie, int see);
int  credits(int subject);
void printSubject(int subject);

int main(void)
{
    int n, i, j, roll, cie, see, gp;
    int total, points, passed;

    printf("How many students? ");
    n = readNumber(1, 60);

    for (i = 1; i <= n; i++) {
        total = 0;
        points = 0;
        passed = 1;
        printf("\nRoll number: ");
        roll = readNumber(1, 999);

        for (j = 1; j <= SUBJECTS; j++) {
            printSubject(j);
            printf("  CIE (0-50): ");
            cie = readNumber(0, 50);
            printf("  SEE (0-50): ");
            see = readNumber(0, 50);

            gp = gradePoint(cie, see);
            printf("  %d ", cie + see);
            printGrade(gp);
            if (gp == 0) {
                printReason(cie, see);
                passed = 0;
            }
            printf("\n");
            total = total + cie + see;
            points = points + credits(j) * gp;
        }
        printf("Roll %d: total %d, %.2f%%, SGPA %.2f, %s\n", roll, total,
               total * 100.0f / (SUBJECTS * MAX_MARKS), points / 11.0f,
               passed ? "PASS" : "FAIL");
    }
    return 0;
}

// Reads one line and asks again until it holds a whole number from min to max
int readNumber(int min, int max)
{
    char line[50], extra;
    int n;

    while (1) {
        if (fgets(line, 50, stdin) == NULL)      // no more input
            exit(0);
        if (sscanf(line, "%4d %c", &n, &extra) == 1 && n >= min && n <= max)
            return n;
        printf("  Enter a whole number from %d to %d: ", min, max);
    }
}

// Returns 0 for fail, or 4 to 10
int gradePoint(int cie, int see)
{
    int marks = cie + see;

    if (cie < 20 || see < 18 || marks < 40) return 0;
    if (marks >= 90) return 10;
    if (marks >= 80) return 9;
    if (marks >= 70) return 8;
    if (marks >= 60) return 7;
    if (marks >= 55) return 6;
    if (marks >= 50) return 5;
    return 4;
}

void printGrade(int gp)
{
    switch (gp) {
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

void printReason(int cie, int see)
{
    if (cie < 20)      printf(" (CIE below 20)");
    else if (see < 18) printf(" (SEE below 18)");
    else               printf(" (total below 40)");
}

int credits(int subject)
{
    if (subject == 3)
        return 3;
    return 4;
}

void printSubject(int subject)
{
    if (subject == 1)      printf("Maths\n");
    else if (subject == 2) printf("Physics\n");
    else                   printf("C Prog\n");
}
