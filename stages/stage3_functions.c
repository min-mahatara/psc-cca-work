#include <stdio.h>
#include <stdlib.h>

int readNumber(int min, int max);
int isPass(int phy, int maths, int prog);
char findGrade(int pass, float per);
void printResult(int roll, int total, float per, int pass);

/* version 3: same work as version 2, divided into functions */
int main()
{
    int n, i, roll, phy, maths, prog, total;

    printf("Enter number of students: ");
    n = readNumber(1, 50);

    for (i = 1; i <= n; i++)
    {
        printf("\nEnter roll number: ");
        roll = readNumber(1, 999);
        printf("Enter physics marks: ");
        phy = readNumber(0, 100);
        printf("Enter maths marks: ");
        maths = readNumber(0, 100);
        printf("Enter C programming marks: ");
        prog = readNumber(0, 100);

        total = phy + maths + prog;
        printResult(roll, total, total / 3.0, isPass(phy, maths, prog));
    }

    return 0;
}

/* reads a number from min to max, asks again if it is wrong */
int readNumber(int min, int max)
{
    int x;

    while (scanf("%9d", &x) != 1 || x < min || x > max)
    {
        if (feof(stdin))
        {
            exit(0);
        }
        scanf("%*[^\n]");
        printf("Wrong input, enter %d to %d: ", min, max);
    }
    scanf("%*[^\n]");
    return x;
}

/* 1 = passed all three subjects, 0 = failed */
int isPass(int phy, int maths, int prog)
{
    if (phy < 40 || maths < 40 || prog < 40)
    {
        return 0;
    }
    return 1;
}

char findGrade(int pass, float per)
{
    if (pass == 0)
    {
        return 'F';
    }
    if (per >= 80)
    {
        return 'A';
    }
    if (per >= 60)
    {
        return 'B';
    }
    return 'C';
}

void printResult(int roll, int total, float per, int pass)
{
    printf("Roll %d: total %d, percentage %.2f, grade %c, ",
           roll, total, per, findGrade(pass, per));
    if (pass == 0)
    {
        printf("FAIL\n");
    }
    else
    {
        printf("PASS\n");
    }
}
