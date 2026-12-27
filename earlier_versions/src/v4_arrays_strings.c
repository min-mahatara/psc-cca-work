/*
 * Student Grading and Ranking System
 * Version 4 (Module 4): arrays and strings
 *
 * New in V4: the whole class is stored in arrays, roll numbers and names are
 * strings, and a menu gives search, result sheet, rank list and statistics.
 * The rank list says WHY each student stands where they do.
 *
 * Compile: gcc -Wall -Wextra -std=c11 v4_arrays_strings.c -o v4
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Pass rules and grade bands: VTU B.E./B.Tech Regulations 2025,
   clauses 25OB11.1, 25OB12.0 and 25OB22.0. Credits are sample values. */
#define COURSES       3
#define COURSE_MAX    100
#define PART_MAX      50     /* maximum for CIE and for SEE            */
#define CIE_MIN       20     /* 40% of 50                              */
#define SEE_MIN       18     /* 35% of 50, rounded up                  */
#define TOTAL_MIN     40     /* CIE + SEE                              */
#define MAX_STUDENTS  60
#define ROLL_SIZE     17     /* 15 characters + '\n' + '\0'            */
#define NAME_SIZE     27     /* 25 characters + '\n' + '\0'            */

/* Fixed tables: the index is the course number (0, 1, 2) */
const char COURSE_NAME[COURSES][10] = { "Maths", "Physics", "C Prog" };
const int  CREDITS[COURSES]         = { 4, 4, 3 };

/* Fixed table: the index is the grade point (0 to 10); 1, 2, 3 are not used */
const char GRADE_NAME[11][3] = { "F", "", "", "", "P", "C", "B", "B+", "A", "A+", "O" };

/* Input */
int   readNumber(int min, int max);
int   readSee(int cie);
void  readLine(char text[], int size);
void  readRoll(char roll[]);
void  readName(char name[]);

/* Grading */
int   findGradePoint(int cie, int see);
float findSgpa(int creditPoints);
void  printFailReason(int cie, int see);

/* Class arrays */
int   findStudent(char rolls[][ROLL_SIZE], int count, const char roll[]);
int   addStudent(char rolls[][ROLL_SIZE], char names[][NAME_SIZE],
                 int cie[][COURSES], int see[][COURSES], int count);
int   sumRow(const int row[]);
int   creditPointsOf(const int cie[], const int see[]);
int   failedCount(const int cie[], const int see[]);
void  printStudent(const char roll[], const char name[], const int cie[], const int see[]);
void  printResultSheet(char rolls[][ROLL_SIZE], char names[][NAME_SIZE],
                       int cie[][COURSES], int see[][COURSES], int count);
void  printRankList(char rolls[][ROLL_SIZE], char names[][NAME_SIZE],
                    int cie[][COURSES], int see[][COURSES], int count);
void  printStatistics(int cie[][COURSES], int see[][COURSES], int count);

int main(void)
{
    /* Parallel arrays: row i of every array belongs to the same student */
    char rolls[MAX_STUDENTS][ROLL_SIZE];
    char names[MAX_STUDENTS][NAME_SIZE];
    int  cie[MAX_STUDENTS][COURSES];
    int  see[MAX_STUDENTS][COURSES];
    int  count = 0;              /* rows in use: 0 to count - 1 */
    int  choice, index;
    char roll[ROLL_SIZE];

    printf("=== Student Grading and Ranking System (V4) ===\n");

    do {
        printf("\n1 Add student   2 Find student   3 Result sheet\n");
        printf("4 Rank list     5 Statistics     0 Exit\n");
        printf("Choice: ");
        choice = readNumber(0, 5);

        switch (choice) {
            case 1:
                count = addStudent(rolls, names, cie, see, count);
                break;
            case 2:
                printf("Roll number: ");
                readRoll(roll);
                index = findStudent(rolls, count, roll);
                if (index == -1)
                    printf("No student with roll number %s.\n", roll);
                else
                    printStudent(rolls[index], names[index], cie[index], see[index]);
                break;
            case 3:
                printResultSheet(rolls, names, cie, see, count);
                break;
            case 4:
                printRankList(rolls, names, cie, see, count);
                break;
            case 5:
                printStatistics(cie, see, count);
                break;
            default:
                printf("Program closed.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

/* ---------- Input ---------- */

/* Keeps asking until the line holds one whole number from min to max. */
int readNumber(int min, int max)
{
    int value = 0, status, ch, extra;

    while (1) {
        status = scanf("%4d", &value);          /* 4 digits at most */
        if (status == EOF) {
            printf("\nInput ended early.\n");
            exit(1);
        }
        extra = 0;
        while ((ch = getchar()) != '\n' && ch != EOF)
            if (ch != ' ' && ch != '\r')
                extra = 1;                      /* something after the number */
        if (status == 1 && extra == 0 && value >= min && value <= max)
            return value;
        printf("  Enter a whole number from %d to %d: ", min, max);
    }
}

/* Reads SEE marks, or returns 0 when the CIE is too low to write the SEE. */
int readSee(int cie)
{
    if (cie < CIE_MIN) {
        printf("  CIE is below %d, so not eligible for SEE (SEE taken as 0)\n", CIE_MIN);
        return 0;
    }
    printf("  SEE (0-%d): ", PART_MAX);
    return readNumber(0, PART_MAX);
}

/* Reads one line without overflowing text[]. A line that does not fit is refused. */
void readLine(char text[], int size)
{
    int ch;

    while (1) {
        if (fgets(text, size, stdin) == NULL) {
            printf("\nInput ended early.\n");
            exit(1);
        }
        if (strchr(text, '\n') != NULL) {
            text[strcspn(text, "\r\n")] = '\0';     /* cut the newline off */
            return;
        }
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;                                       /* clear the rest of the line */
        printf("  Too long, use at most %d characters: ", size - 2);
    }
}

/* Roll number: letters, digits and '-' only; stored in capitals. */
void readRoll(char roll[])
{
    int i, valid;

    do {
        readLine(roll, ROLL_SIZE);
        valid = (roll[0] != '\0');
        for (i = 0; roll[i] != '\0'; i++) {
            if (!isalnum((unsigned char)roll[i]) && roll[i] != '-')
                valid = 0;
            roll[i] = (char)toupper((unsigned char)roll[i]);
        }
        if (!valid)
            printf("  Use letters, digits and '-' only: ");
    } while (!valid);
}

/* Name: must start with a letter, so an empty line is refused too. */
void readName(char name[])
{
    readLine(name, NAME_SIZE);
    while (!isalpha((unsigned char)name[0])) {
        printf("  The name must start with a letter: ");
        readLine(name, NAME_SIZE);
    }
}

/* ---------- Grading ---------- */

/* Returns 0 for a failed course, otherwise a grade point from 4 to 10. */
int findGradePoint(int cie, int see)
{
    int total = cie + see;

    if (cie < CIE_MIN || see < SEE_MIN || total < TOTAL_MIN)
        return 0;
    if (total >= 90) return 10;
    if (total >= 80) return 9;
    if (total >= 70) return 8;
    if (total >= 60) return 7;
    if (total >= 55) return 6;
    if (total >= 50) return 5;
    return 4;
}

float findSgpa(int creditPoints)
{
    return (float)creditPoints / (float)sumRow(CREDITS);
}

/* Says which pass rule was broken. Call it only for a failed course. */
void printFailReason(int cie, int see)
{
    if (cie < CIE_MIN)
        printf("CIE %d is below %d", cie, CIE_MIN);
    else if (see < SEE_MIN)
        printf("SEE %d is below %d", see, SEE_MIN);
    else
        printf("total %d is below %d", cie + see, TOTAL_MIN);
}

/* ---------- Class arrays ---------- */

/* Linear search. Returns the row index, or -1 when the roll is not found. */
int findStudent(char rolls[][ROLL_SIZE], int count, const char roll[])
{
    int i;

    for (i = 0; i < count; i++)
        if (strcmp(rolls[i], roll) == 0)
            return i;
    return -1;
}

/* Fills row number count and returns the new count. */
int addStudent(char rolls[][ROLL_SIZE], char names[][NAME_SIZE],
               int cie[][COURSES], int see[][COURSES], int count)
{
    char roll[ROLL_SIZE];
    int c;

    if (count == MAX_STUDENTS) {
        printf("The class is full (%d students).\n", MAX_STUDENTS);
        return count;
    }
    printf("Roll number: ");
    readRoll(roll);
    if (findStudent(rolls, count, roll) != -1) {
        printf("Roll number %s is already in the class.\n", roll);
        return count;
    }
    strcpy(rolls[count], roll);
    printf("Name: ");
    readName(names[count]);
    for (c = 0; c < COURSES; c++) {
        printf("%s\n  CIE (0-%d): ", COURSE_NAME[c], PART_MAX);
        cie[count][c] = readNumber(0, PART_MAX);
        see[count][c] = readSee(cie[count][c]);
    }
    printStudent(rolls[count], names[count], cie[count], see[count]);
    return count + 1;
}

/* Adds up one row of COURSES numbers. */
int sumRow(const int row[])
{
    int c, sum = 0;

    for (c = 0; c < COURSES; c++)
        sum += row[c];
    return sum;
}

int creditPointsOf(const int cie[], const int see[])
{
    int c, points = 0;

    for (c = 0; c < COURSES; c++)
        points += CREDITS[c] * findGradePoint(cie[c], see[c]);
    return points;
}

int failedCount(const int cie[], const int see[])
{
    int c, failed = 0;

    for (c = 0; c < COURSES; c++)
        if (findGradePoint(cie[c], see[c]) == 0)
            failed++;
    return failed;
}

void printStudent(const char roll[], const char name[], const int cie[], const int see[])
{
    int c, gradePoint;
    int total = sumRow(cie) + sumRow(see);

    printf("\n%s  %s\n", roll, name);
    printf("  %-8s %4s %4s %6s  %s\n", "Course", "CIE", "SEE", "Total", "Grade");
    for (c = 0; c < COURSES; c++) {
        gradePoint = findGradePoint(cie[c], see[c]);
        printf("  %-8s %4d %4d %6d  %-2s", COURSE_NAME[c], cie[c], see[c],
               cie[c] + see[c], GRADE_NAME[gradePoint]);
        if (gradePoint == 0) {
            printf("  ");
            printFailReason(cie[c], see[c]);
        }
        printf("\n");
    }
    printf("  Total %d/%d, %.2f%%, SGPA %.2f, %s\n", total, COURSES * COURSE_MAX,
           (float)total * 100 / (COURSES * COURSE_MAX), findSgpa(creditPointsOf(cie, see)),
           failedCount(cie, see) == 0 ? "PASS" : "FAIL");
}

void printResultSheet(char rolls[][ROLL_SIZE], char names[][NAME_SIZE],
                      int cie[][COURSES], int see[][COURSES], int count)
{
    int i, c;

    if (count == 0) {
        printf("The class is empty.\n");
        return;
    }
    printf("\n%-15s %-25s", "Roll", "Name");
    for (c = 0; c < COURSES; c++)
        printf(" %-7s", COURSE_NAME[c]);
    printf(" %5s %5s Result\n", "Total", "SGPA");
    for (i = 0; i < count; i++) {
        printf("%-15s %-25s", rolls[i], names[i]);
        for (c = 0; c < COURSES; c++)
            printf(" %3d %-3s", cie[i][c] + see[i][c],
                   GRADE_NAME[findGradePoint(cie[i][c], see[i][c])]);
        printf(" %5d %5.2f %s\n", sumRow(cie[i]) + sumRow(see[i]),
               findSgpa(creditPointsOf(cie[i], see[i])),
               failedCount(cie[i], see[i]) == 0 ? "PASS" : "FAIL");
    }
}

/* Ranks the students who passed every course.
   Order: SGPA, then total marks, then SEE marks. Equal on all three = same rank. */
void printRankList(char rolls[][ROLL_SIZE], char names[][NAME_SIZE],
                   int cie[][COURSES], int see[][COURSES], int count)
{
    int order[MAX_STUDENTS];             /* row numbers in rank order */
    int points[MAX_STUDENTS], total[MAX_STUDENTS], seeTotal[MAX_STUDENTS];
    int ranked = 0, rank = 0;
    int i, j, c, a, b, temp;

    for (i = 0; i < count; i++) {
        points[i]   = creditPointsOf(cie[i], see[i]);
        seeTotal[i] = sumRow(see[i]);
        total[i]    = sumRow(cie[i]) + seeTotal[i];
        if (failedCount(cie[i], see[i]) == 0)
            order[ranked++] = i;
    }

    /* Bubble sort of the row numbers; the class arrays are not moved */
    for (i = 0; i < ranked - 1; i++) {
        for (j = 0; j < ranked - 1 - i; j++) {
            a = order[j];
            b = order[j + 1];
            if (points[b] > points[a] ||
                (points[b] == points[a] && total[b] > total[a]) ||
                (points[b] == points[a] && total[b] == total[a] && seeTotal[b] > seeTotal[a])) {
                temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    printf("\n----- Rank list -----\n");
    if (ranked == 0)
        printf("Nobody to rank yet.\n");
    for (i = 0; i < ranked; i++) {
        b = order[i];
        if (i == 0) {
            rank = 1;
            printf("%2d  %-15s %-25s %5.2f %4d  highest SGPA\n", rank, rolls[b], names[b],
                   findSgpa(points[b]), total[b]);
            continue;
        }
        a = order[i - 1];                /* the student one place above */
        if (points[a] != points[b] || total[a] != total[b] || seeTotal[a] != seeTotal[b])
            rank = i + 1;                /* otherwise the rank is shared */
        printf("%2d  %-15s %-25s %5.2f %4d  ", rank, rolls[b], names[b],
               findSgpa(points[b]), total[b]);
        if (points[a] != points[b])
            printf("lower SGPA than %s\n", rolls[a]);
        else if (total[a] != total[b])
            printf("same SGPA as %s, total lower by %d\n", rolls[a], total[a] - total[b]);
        else if (seeTotal[a] != seeTotal[b])
            printf("same SGPA and total as %s, SEE lower by %d\n", rolls[a],
                   seeTotal[a] - seeTotal[b]);
        else
            printf("equal to %s on every rule, rank shared\n", rolls[a]);
    }

    if (ranked < count)
        printf("\nNot ranked (a course is not passed):\n");
    for (i = 0; i < count; i++) {
        for (c = 0; c < COURSES; c++) {
            if (findGradePoint(cie[i][c], see[i][c]) == 0) {
                printf("    %-15s %-25s %s: ", rolls[i], names[i], COURSE_NAME[c]);
                printFailReason(cie[i][c], see[i][c]);
                printf("\n");
            }
        }
    }
}

void printStatistics(int cie[][COURSES], int see[][COURSES], int count)
{
    int i, c, marks, sum, highest, passed = 0;

    if (count == 0) {                    /* also prevents division by zero */
        printf("The class is empty.\n");
        return;
    }
    for (i = 0; i < count; i++)
        if (failedCount(cie[i], see[i]) == 0)
            passed++;
    printf("\nStudents %d, passed %d, pass percentage %.2f%%\n", count, passed,
           (float)passed * 100 / (float)count);

    for (c = 0; c < COURSES; c++) {      /* one column at a time */
        sum = 0;
        highest = 0;
        for (i = 0; i < count; i++) {
            marks = cie[i][c] + see[i][c];
            sum += marks;
            if (marks > highest)
                highest = marks;
        }
        printf("  %-8s average %6.2f, highest %3d\n", COURSE_NAME[c],
               (float)sum / (float)count, highest);
    }
}
