/*
 * Student Grading and Ranking System
 * Version 1 (Module 1): algorithm, basic constructs, constants, formatted I/O
 *
 * Reads the CIE and SEE marks of ONE student in three courses,
 * then prints the course totals, the grand total and the percentage.
 *
 * Compile: gcc -Wall -Wextra -std=c11 v1_basic.c -o v1
 */
#include <stdio.h>

#define COURSES     3      /* number of courses                     */
#define COURSE_MAX  100    /* CIE (50) + SEE (50)                   */

int main(void)
{
    /* marks start at 0 so that a failed read never leaves a random value */
    int rollNo = 0;
    int mathsCie = 0, mathsSee = 0, physicsCie = 0, physicsSee = 0;
    int progCie = 0, progSee = 0;
    int mathsTotal, physicsTotal, progTotal;
    int grandTotal, maximum;
    float percentage;

    printf("=== Student Grading and Ranking System (V1) ===\n");

    /* Input */
    printf("Roll number              : ");
    scanf("%d", &rollNo);
    printf("Maths    CIE SEE (0-50)  : ");
    scanf("%d %d", &mathsCie, &mathsSee);
    printf("Physics  CIE SEE (0-50)  : ");
    scanf("%d %d", &physicsCie, &physicsSee);
    printf("C Prog   CIE SEE (0-50)  : ");
    scanf("%d %d", &progCie, &progSee);

    /* Process */
    mathsTotal   = mathsCie + mathsSee;
    physicsTotal = physicsCie + physicsSee;
    progTotal    = progCie + progSee;
    grandTotal   = mathsTotal + physicsTotal + progTotal;
    maximum      = COURSES * COURSE_MAX;
    percentage   = (float)grandTotal * 100 / (float)maximum;   /* float avoids integer division */

    /* Output */
    printf("\n----- Marks card: roll number %d -----\n", rollNo);
    printf("%-10s %5s %5s %7s\n", "Course", "CIE", "SEE", "Total");
    printf("%-10s %5d %5d %7d\n", "Maths", mathsCie, mathsSee, mathsTotal);
    printf("%-10s %5d %5d %7d\n", "Physics", physicsCie, physicsSee, physicsTotal);
    printf("%-10s %5d %5d %7d\n", "C Prog", progCie, progSee, progTotal);
    printf("Grand total : %d / %d\n", grandTotal, maximum);
    printf("Percentage  : %.2f%%\n", percentage);

    return 0;
}
