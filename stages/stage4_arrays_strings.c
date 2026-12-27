// Student Grading and Ranking System - Stage 4 (Module 4: arrays and strings)
// New: the class is kept in arrays, students have names, and each gets a rank.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUBJECTS 3
#define MAX_MARKS 100        // CIE 50 + SEE 50
#define MAX_STUDENTS 60
#define NAME_SIZE 25         // 24 letters + end mark '\0'

// Fixed tables (arrays)
const char subject[SUBJECTS][10] = {"Maths", "Physics", "C Prog"};
const int  credit[SUBJECTS] = {4, 4, 3};
const char grade[11][3] = {"F", "", "", "", "P", "C", "B", "B+", "A", "A+", "O"};

int  readNumber(int min, int max);
void readName(char name[]);
int  gradePoint(int cie, int see);

int main(void)
{
    int  roll[MAX_STUDENTS];                 // position i in every array
    char name[MAX_STUDENTS][NAME_SIZE];      // belongs to the same student
    int  marks[MAX_STUDENTS][SUBJECTS];      // rows = students, columns = subjects
    int  total[MAX_STUDENTS], points[MAX_STUDENTS], passed[MAX_STUDENTS];
    int  n, i, j, cie, see, gp, rank;

    printf("How many students? ");
    n = readNumber(1, MAX_STUDENTS);

    for (i = 0; i < n; i++) {
        total[i] = 0;
        points[i] = 0;
        passed[i] = 1;
        printf("\nRoll number: ");
        roll[i] = readNumber(1, 999);
        printf("Name: ");
        readName(name[i]);
        for (j = 0; j < SUBJECTS; j++) {
            printf("%s CIE (0-50): ", subject[j]);
            cie = readNumber(0, 50);
            printf("%s SEE (0-50): ", subject[j]);
            see = readNumber(0, 50);
            gp = gradePoint(cie, see);
            marks[i][j] = cie + see;
            total[i] = total[i] + marks[i][j];
            points[i] = points[i] + credit[j] * gp;
            if (gp == 0)
                passed[i] = 0;
            printf("  %d %s\n", marks[i][j], grade[gp]);
        }
    }

    printf("\n%-5s %-24s %5s %5s  Rank\n", "Roll", "Name", "Total", "SGPA");
    for (i = 0; i < n; i++) {
        printf("%-5d %-24s %5d %5.2f  ", roll[i], name[i], total[i], points[i] / 11.0f);
        if (passed[i] == 0) {
            printf("not ranked (failed)\n");
            continue;
        }
        rank = 1;                            // rank = 1 + number of better students
        for (j = 0; j < n; j++)
            if (passed[j] && (points[j] > points[i] ||
                              (points[j] == points[i] && total[j] > total[i])))
                rank++;
        printf("%d\n", rank);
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

// Reads a name: it must start with a letter and fit in NAME_SIZE
void readName(char name[])
{
    char line[100];

    while (1) {
        if (fgets(line, 100, stdin) == NULL)
            exit(0);
        line[strcspn(line, "\n")] = '\0';        // remove the Enter key
        if (isalpha((unsigned char)line[0]) && strlen(line) < NAME_SIZE)
            break;
        printf("  Start with a letter, at most %d characters: ", NAME_SIZE - 1);
    }
    strcpy(name, line);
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
