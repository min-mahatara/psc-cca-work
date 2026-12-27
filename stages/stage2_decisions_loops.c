#include <stdio.h>

/* version 2: many students, marks checked, pass or fail and grade */
int main()
{
    int n = 0, i, roll, phy, maths, prog, total;
    float per;
    char grade;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++)
    {
        roll = 0;
        phy = maths = prog = -1;

        printf("\nEnter roll number: ");
        scanf("%d", &roll);

        printf("Enter physics marks: ");
        scanf("%d", &phy);
        while (phy < 0 || phy > 100)
        {
            printf("Wrong input, enter 0 to 100: ");
            scanf("%d", &phy);
        }
        printf("Enter maths marks: ");
        scanf("%d", &maths);
        while (maths < 0 || maths > 100)
        {
            printf("Wrong input, enter 0 to 100: ");
            scanf("%d", &maths);
        }
        printf("Enter C programming marks: ");
        scanf("%d", &prog);
        while (prog < 0 || prog > 100)
        {
            printf("Wrong input, enter 0 to 100: ");
            scanf("%d", &prog);
        }

        total = phy + maths + prog;
        per = total / 3.0;

        if (phy < 40 || maths < 40 || prog < 40)
        {
            grade = 'F';
        }
        else if (per >= 80)
        {
            grade = 'A';
        }
        else if (per >= 60)
        {
            grade = 'B';
        }
        else
        {
            grade = 'C';
        }

        printf("Roll %d: total %d, percentage %.2f, grade %c, ", roll, total, per, grade);
        if (grade == 'F')
        {
            printf("FAIL\n");
        }
        else
        {
            printf("PASS\n");
        }
    }

    return 0;
}
