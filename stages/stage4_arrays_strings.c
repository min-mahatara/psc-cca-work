#include <stdio.h>
#include <stdlib.h>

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

/* version 4: names and a rank for every student, kept in arrays */
int main()
{
    int roll[50], marks[50][3], total[50], pass[50];
    char name[50][25];
    char subject[3][10] = {"physics", "maths", "C"};
    int n, i, j, rank;

    printf("Enter number of students: ");
    n = readNumber(1, 50);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter roll number: ");
        roll[i] = readNumber(1, 999);
        printf("Enter name: ");
        scanf(" %24[^\n]", name[i]);
        scanf("%*[^\n]");

        total[i] = 0;
        pass[i] = 1;
        for (j = 0; j < 3; j++)
        {
            printf("Enter %s marks: ", subject[j]);
            marks[i][j] = readNumber(0, 100);
            total[i] = total[i] + marks[i][j];
            if (marks[i][j] < 40)
            {
                pass[i] = 0;
            }
        }
    }

    printf("\n%-5s %-25s %5s %6s\n", "Roll", "Name", "Total", "Rank");
    for (i = 0; i < n; i++)
    {
        /* rank = 1 + number of passed students with a higher total */
        rank = 1;
        for (j = 0; j < n; j++)
        {
            if (pass[j] == 1 && total[j] > total[i])
            {
                rank++;
            }
        }

        printf("%-5d %-25s %5d ", roll[i], name[i], total[i]);
        if (pass[i] == 1)
        {
            printf("%6d\n", rank);
        }
        else
        {
            printf("%6s\n", "FAIL");
        }
    }

    return 0;
}
