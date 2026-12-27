// Student Grading and Ranking System - Stage 2 (Module 2: decisions and loops)
// New: many students, marks checked, pass rules, grades, SGPA.
#include <stdio.h>

#define SUBJECTS 3
#define MAX_MARKS 100        // CIE 50 + SEE 50

int main(void)
{
    int n, i, j, roll, cie, see, marks, gp, credit;
    int total, points, passed;

    printf("How many students? ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) {               // loop: one round per student
        total = 0;
        points = 0;
        passed = 1;
        printf("\nRoll number: ");
        scanf("%d", &roll);

        for (j = 1; j <= SUBJECTS; j++) {    // loop: one round per subject
            switch (j) {                     // choose name and credits
                case 1:  printf("Maths\n");   credit = 4; break;
                case 2:  printf("Physics\n"); credit = 4; break;
                default: printf("C Prog\n");  credit = 3; break;
            }
            printf("  CIE (0-50): ");
            scanf("%d", &cie);
            while (cie < 0 || cie > 50) {    // ask again until valid
                printf("  Enter 0 to 50: ");
                scanf("%d", &cie);
            }
            printf("  SEE (0-50): ");
            scanf("%d", &see);
            while (see < 0 || see > 50) {
                printf("  Enter 0 to 50: ");
                scanf("%d", &see);
            }

            marks = cie + see;
            printf("  %d ", marks);
            if (cie < 20)         { gp = 0;  printf("F (CIE below 20)\n"); }
            else if (see < 18)    { gp = 0;  printf("F (SEE below 18)\n"); }
            else if (marks < 40)  { gp = 0;  printf("F (total below 40)\n"); }
            else if (marks >= 90) { gp = 10; printf("O\n"); }
            else if (marks >= 80) { gp = 9;  printf("A+\n"); }
            else if (marks >= 70) { gp = 8;  printf("A\n"); }
            else if (marks >= 60) { gp = 7;  printf("B+\n"); }
            else if (marks >= 55) { gp = 6;  printf("B\n"); }
            else if (marks >= 50) { gp = 5;  printf("C\n"); }
            else                  { gp = 4;  printf("P\n"); }

            if (gp == 0)
                passed = 0;
            total = total + marks;
            points = points + credit * gp;
        }
        printf("Roll %d: total %d, %.2f%%, SGPA %.2f, %s\n", roll, total,
               total * 100.0f / (SUBJECTS * MAX_MARKS), points / 11.0f,
               passed ? "PASS" : "FAIL");
    }
    return 0;
}
