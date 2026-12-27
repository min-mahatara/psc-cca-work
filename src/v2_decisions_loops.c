/*
 * Student Grading and Ranking System
 * Version 2 (Module 2): decision making and loops
 *
 * New in V2: many students, checked input, letter grades, pass/fail with the
 * reason, SGPA, and the class topper.
 *
 * Compile: gcc -Wall -Wextra -std=c11 v2_decisions_loops.c -o v2
 */
#include <stdio.h>

/* Pass rules and grade bands: VTU B.E./B.Tech Regulations 2025,
   clauses 25OB11.1, 25OB12.0 and 25OB22.0. Credits are sample values. */
#define COURSES       3
#define COURSE_MAX    100
#define PART_MAX      50     /* maximum for CIE and for SEE            */
#define CIE_MIN       20     /* 40% of 50                              */
#define SEE_MIN       18     /* 35% of 50, rounded up                  */
#define TOTAL_MIN     40     /* CIE + SEE                              */
#define MAX_STUDENTS  60

int main(void)
{
    int students, student, course, rollNo;
    int cie, see, total, gradePoint, credits;
    int grandTotal, creditPoints, totalCredits, failed;
    int topRoll = 0, topPoints = -1, topTotal = -1, topCount = 0;
    int status, ch, extra, valid;           /* used while checking input */
    float percentage, sgpa;

    printf("=== Student Grading and Ranking System (V2) ===\n");

    printf("How many students (1-%d)? ", MAX_STUDENTS);
    do {
        status = scanf("%4d", &students);       /* 4 digits at most */
        if (status == EOF) {
            printf("\nInput ended early.\n");
            return 1;
        }
        extra = 0;
        while ((ch = getchar()) != '\n' && ch != EOF)
            if (ch != ' ' && ch != '\r')
                extra = 1;                    /* something after the number */
        valid = (status == 1 && extra == 0 && students >= 1 && students <= MAX_STUDENTS);
        if (!valid)
            printf("  Enter a whole number from 1 to %d: ", MAX_STUDENTS);
    } while (!valid);

    for (student = 1; student <= students; student++) {
        grandTotal = 0;
        creditPoints = 0;
        totalCredits = 0;
        failed = 0;

        printf("\nStudent %d roll number (1-999): ", student);
        do {
            status = scanf("%4d", &rollNo);       /* 4 digits at most */
            if (status == EOF) {
                printf("\nInput ended early.\n");
                return 1;
            }
            extra = 0;
            while ((ch = getchar()) != '\n' && ch != EOF)
                if (ch != ' ' && ch != '\r')
                    extra = 1;                    /* something after the number */
            valid = (status == 1 && extra == 0 && rollNo >= 1 && rollNo <= 999);
            if (!valid)
                printf("  Enter a whole number from 1 to 999: ");
        } while (!valid);

        for (course = 1; course <= COURSES; course++) {
            /* selection by course number: name and credits */
            switch (course) {
                case 1:  printf("Maths\n");   credits = 4; break;
                case 2:  printf("Physics\n"); credits = 4; break;
                default: printf("C Prog\n");  credits = 3; break;
            }

            printf("  CIE (0-%d): ", PART_MAX);
            do {
                status = scanf("%4d", &cie);       /* 4 digits at most */
                if (status == EOF) {
                    printf("\nInput ended early.\n");
                    return 1;
                }
                extra = 0;
                while ((ch = getchar()) != '\n' && ch != EOF)
                    if (ch != ' ' && ch != '\r')
                        extra = 1;                    /* something after the number */
                valid = (status == 1 && extra == 0 && cie >= 0 && cie <= PART_MAX);
                if (!valid)
                    printf("  Enter a whole number from 0 to %d: ", PART_MAX);
            } while (!valid);

            if (cie < CIE_MIN) {
                see = 0;
                printf("  CIE is below %d, so not eligible for SEE (SEE taken as 0)\n", CIE_MIN);
            } else {
                printf("  SEE (0-%d): ", PART_MAX);
                do {
                    status = scanf("%4d", &see);       /* 4 digits at most */
                    if (status == EOF) {
                        printf("\nInput ended early.\n");
                        return 1;
                    }
                    extra = 0;
                    while ((ch = getchar()) != '\n' && ch != EOF)
                        if (ch != ' ' && ch != '\r')
                            extra = 1;                    /* something after the number */
                    valid = (status == 1 && extra == 0 && see >= 0 && see <= PART_MAX);
                    if (!valid)
                        printf("  Enter a whole number from 0 to %d: ", PART_MAX);
                } while (!valid);
            }

            total = cie + see;

            /* The three pass rules come first, then the grade ladder */
            printf("  Total %d/%d  Grade ", total, COURSE_MAX);
            if (cie < CIE_MIN) {
                gradePoint = 0;  printf("F  (CIE below %d)\n", CIE_MIN);
            } else if (see < SEE_MIN) {
                gradePoint = 0;  printf("F  (SEE below %d)\n", SEE_MIN);
            } else if (total < TOTAL_MIN) {
                gradePoint = 0;  printf("F  (total below %d)\n", TOTAL_MIN);
            } else if (total >= 90) {
                gradePoint = 10; printf("O\n");
            } else if (total >= 80) {
                gradePoint = 9;  printf("A+\n");
            } else if (total >= 70) {
                gradePoint = 8;  printf("A\n");
            } else if (total >= 60) {
                gradePoint = 7;  printf("B+\n");
            } else if (total >= 55) {
                gradePoint = 6;  printf("B\n");
            } else if (total >= 50) {
                gradePoint = 5;  printf("C\n");
            } else {
                gradePoint = 4;  printf("P\n");
            }

            if (gradePoint == 0)
                failed++;
            grandTotal   += total;
            creditPoints += credits * gradePoint;
            totalCredits += credits;
        }

        percentage = (float)grandTotal * 100 / (COURSES * COURSE_MAX);
        sgpa = (float)creditPoints / (float)totalCredits;
        printf("Roll %d: total %d/%d, %.2f%%, SGPA %.2f, %s\n", rollNo, grandTotal,
               COURSES * COURSE_MAX, percentage, sgpa, failed == 0 ? "PASS" : "FAIL");

        /* Topper so far: only a student who passed every course can be topper */
        if (failed == 0) {
            if (creditPoints > topPoints ||
                (creditPoints == topPoints && grandTotal > topTotal)) {
                topRoll = rollNo;
                topPoints = creditPoints;
                topTotal = grandTotal;
                topCount = 1;
            } else if (creditPoints == topPoints && grandTotal == topTotal) {
                topCount++;
            }
        }
    }

    printf("\n----- Class topper -----\n");
    if (topCount == 0)
        printf("No student passed every course.\n");
    else if (topCount == 1)
        printf("Roll %d with total %d\n", topRoll, topTotal);
    else
        printf("%d students are equal at the top; the first is roll %d\n", topCount, topRoll);

    return 0;
}
