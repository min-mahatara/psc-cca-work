// Student Grading and Ranking System - Stage 1 (Module 1: basics)
// One student: read marks, add them, print total and percentage.
#include <stdio.h>

#define SUBJECTS 3
#define MAX_MARKS 100        // CIE 50 + SEE 50

int main(void)
{
    int roll = 0;
    int cie1 = 0, see1 = 0, cie2 = 0, see2 = 0, cie3 = 0, see3 = 0;
    int total;
    float percent;

    // Input
    printf("Roll number: ");
    scanf("%d", &roll);
    printf("Maths   CIE SEE: ");
    scanf("%d %d", &cie1, &see1);
    printf("Physics CIE SEE: ");
    scanf("%d %d", &cie2, &see2);
    printf("C Prog  CIE SEE: ");
    scanf("%d %d", &cie3, &see3);

    // Process
    total = cie1 + see1 + cie2 + see2 + cie3 + see3;
    percent = total * 100.0f / (SUBJECTS * MAX_MARKS);

    // Output
    printf("\nRoll %d\n", roll);
    printf("Maths   %3d\n", cie1 + see1);
    printf("Physics %3d\n", cie2 + see2);
    printf("C Prog  %3d\n", cie3 + see3);
    printf("Total   %3d / %d\n", total, SUBJECTS * MAX_MARKS);
    printf("Percent %.2f%%\n", percent);
    return 0;
}
