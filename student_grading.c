#include <stdio.h>
#include <stdlib.h>

struct student
{
    int roll;
    char name[25];
    int phy, maths, prog;
    int total, pass, rank;
    float per, cgpa;
    char grade;
};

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

/* finds total, percentage, cgpa and grade of one student */
void calculate(struct student *p)
{
    p->total = p->phy + p->maths + p->prog;
    p->per = p->total / 3.0;
    p->cgpa = p->per / 10;

    if (p->phy < 40 || p->maths < 40 || p->prog < 40)
    {
        p->pass = 0;
        p->grade = 'F';
    }
    else
    {
        p->pass = 1;

        if (p->per >= 80)
        {
            p->grade = 'A';
        }
        else if (p->per >= 60)
        {
            p->grade = 'B';
        }
        else
        {
            p->grade = 'C';
        }
    }
}

/* bubble sort: passed students first, then highest total */
void sortStudents(struct student s[], int n)
{
    int i, j, swap;
    struct student temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            swap = 0;

            if (s[j].pass < s[j + 1].pass)
            {
                swap = 1;
            }
            if (s[j].pass == s[j + 1].pass && s[j].total < s[j + 1].total)
            {
                swap = 1;
            }

            if (swap == 1)
            {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    /* giving ranks, same total gets same rank */
    for (i = 0; i < n; i++)
    {
        if (i > 0 && s[i].total == s[i - 1].total)
        {
            s[i].rank = s[i - 1].rank;
        }
        else
        {
            s[i].rank = i + 1;
        }
    }
}

/* prints the rank list on the screen or in a file */
void printList(FILE *fp, struct student s[], int n)
{
    int i;

    fprintf(fp, "\n%-5s %-5s %-25s %4s %6s %4s %6s %7s %5s %6s\n",
            "Rank", "Roll", "Name", "Phy", "Maths", "C", "Total", "Per", "CGPA", "Grade");

    for (i = 0; i < n; i++)
    {
        if (s[i].pass == 1)
        {
            fprintf(fp, "%-5d ", s[i].rank);
        }
        else
        {
            fprintf(fp, "%-5s ", "-");
        }

        fprintf(fp, "%-5d %-25s %4d %6d %4d %6d %7.2f %5.2f %6c\n",
                s[i].roll, s[i].name, s[i].phy, s[i].maths, s[i].prog,
                s[i].total, s[i].per, s[i].cgpa, s[i].grade);
    }
}

int main()
{
    struct student s[50];
    int n, i, r, found;
    FILE *fp;

    printf("Enter number of students: ");
    n = readNumber(1, 50);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter roll number: ");
        s[i].roll = readNumber(1, 999);
        printf("Enter name (example: Min Mahatara): ");
        scanf(" %24[^\n]", s[i].name);
        scanf("%*[^\n]");
        printf("Enter physics marks: ");
        s[i].phy = readNumber(0, 100);
        printf("Enter maths marks: ");
        s[i].maths = readNumber(0, 100);
        printf("Enter C programming marks: ");
        s[i].prog = readNumber(0, 100);

        calculate(&s[i]);
    }

    sortStudents(s, n);
    printList(stdout, s, n);

    /* saving the same list in a file */
    fp = fopen("students.txt", "w");
    if (fp == NULL)
    {
        printf("File not opened\n");
        return 1;
    }
    printList(fp, s, n);
    fclose(fp);
    printf("\nData saved in students.txt\n");

    /* searching by roll number */
    do
    {
        printf("\nEnter roll number to search (0 to stop): ");
        r = readNumber(0, 999);

        if (r != 0)
        {
            found = 0;

            for (i = 0; i < n; i++)
            {
                if (s[i].roll == r)
                {
                    found = 1;
                    printf("Name: %s\n", s[i].name);
                    printf("Total: %d\n", s[i].total);
                    printf("Percentage: %.2f\n", s[i].per);
                    printf("CGPA: %.2f\n", s[i].cgpa);
                    printf("Grade: %c\n", s[i].grade);

                    if (s[i].pass == 1)
                    {
                        printf("Result: PASS\n");
                        printf("Rank: %d\n", s[i].rank);
                        if (i > 0 && s[i].total == s[i - 1].total)
                        {
                            printf("Reason: same total as %s\n", s[i - 1].name);
                        }
                        else if (i > 0)
                        {
                            printf("Reason: %d marks behind %s\n",
                                   s[i - 1].total - s[i].total, s[i - 1].name);
                        }
                    }
                    else
                    {
                        printf("Result: FAIL\n");
                        printf("Reason: less than 40 in");
                        if (s[i].phy < 40)
                        {
                            printf(" Physics");
                        }
                        if (s[i].maths < 40)
                        {
                            printf(" Maths");
                        }
                        if (s[i].prog < 40)
                        {
                            printf(" C");
                        }
                        printf("\n");
                    }
                }
            }

            if (found == 0)
            {
                printf("Student not found\n");
            }
        }
    } while (r != 0);

    return 0;
}
