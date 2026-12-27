#include <stdio.h>

/* version 1: marks card of one student */
int main()
{
    int roll = 0, phy = 0, maths = 0, prog = 0;
    int total;
    float per, cgpa;

    printf("Enter roll number: ");
    scanf("%d", &roll);
    printf("Enter physics marks: ");
    scanf("%d", &phy);
    printf("Enter maths marks: ");
    scanf("%d", &maths);
    printf("Enter C programming marks: ");
    scanf("%d", &prog);

    total = phy + maths + prog;
    per = total / 3.0;
    cgpa = per / 10;

    printf("\nRoll number: %d\n", roll);
    printf("Total: %d out of 300\n", total);
    printf("Percentage: %.2f\n", per);
    printf("CGPA: %.2f\n", cgpa);

    return 0;
}
