/*
 * Student Grading and Ranking System
 * Version 5 (Module 5): pointers, structures and typedef (final version)
 *
 * The parallel arrays of V4 become ONE array of Student structures.
 * New in V5: marks correction after revaluation, a sample class for the demo,
 * and a rank list that sorts pointers instead of moving student records.
 *
 * Compile: gcc -Wall -Wextra -std=c11 v5_structures_pointers.c -o v5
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

/* Marks of one student in one course */
typedef struct {
    int cie;
    int see;
    int gradePoint;          /* 0 = failed, 4 to 10 = passed           */
} CourseMark;

/* Everything about one student */
typedef struct {
    char roll[ROLL_SIZE];
    char name[NAME_SIZE];
    CourseMark course[COURSES];
    int total;               /* the last four are filled by calculateResult() */
    int seeTotal;
    int creditPoints;
    int failed;              /* number of failed courses               */
} Student;

/* Fixed tables: the index is the course number (0, 1, 2) */
const char COURSE_NAME[COURSES][10] = { "Maths", "Physics", "C Prog" };
const int  CREDITS[COURSES]         = { 4, 4, 3 };

/* Fixed table: the index is the grade point (0 to 10); 1, 2, 3 are not used */
const char GRADE_NAME[11][3] = { "F", "", "", "", "P", "C", "B", "B+", "A", "A+", "O" };

/* Input */
int      readNumber(int min, int max);
int      readSee(int cie);
void     readLine(char text[], int size);
void     readRoll(char roll[]);
void     readName(char name[]);
void     readCourseMark(CourseMark *mark, int courseIndex);

/* Grading */
int      findGradePoint(int cie, int see);
float    findSgpa(int creditPoints);
void     calculateResult(Student *s);
int      compareStudents(const Student *a, const Student *b);
int      buildRankList(Student *students, int count, Student *list[]);

/* Menu actions */
Student *findStudent(Student *students, int count, const char *roll);
Student *askForStudent(Student *students, int count);
void     addStudent(Student *students, int *count);
void     correctMarks(Student *students, int count);
void     loadSampleClass(Student *students, int *count);

/* Output */
void     printFailReason(const CourseMark *mark);
void     printStudent(const Student *s);
void     printResultSheet(const Student *students, int count);
void     printRankReason(const Student *above, const Student *s);
void     printRankList(Student *students, int count);
void     printStatistics(const Student *students, int count);

int main(void)
{
    Student students[MAX_STUDENTS];
    Student *found;
    int count = 0;           /* students stored: students[0] to students[count - 1] */
    int choice;

    printf("=== Student Grading and Ranking System (V5) ===\n");

    do {
        printf("\n1 Add student   2 Find student   3 Result sheet   4 Rank list\n");
        printf("5 Statistics    6 Correct marks  7 Load sample    0 Exit\n");
        printf("Choice: ");
        choice = readNumber(0, 7);

        switch (choice) {
            case 1:  addStudent(students, &count);       break;
            case 2:
                found = askForStudent(students, count);
                if (found != NULL)
                    printStudent(found);
                break;
            case 3:  printResultSheet(students, count);  break;
            case 4:  printRankList(students, count);     break;
            case 5:  printStatistics(students, count);   break;
            case 6:  correctMarks(students, count);      break;
            case 7:  loadSampleClass(students, &count);  break;
            default: printf("Program closed.\n");     break;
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

/* Fills the CourseMark that mark points to. */
void readCourseMark(CourseMark *mark, int courseIndex)
{
    printf("%s\n  CIE (0-%d): ", COURSE_NAME[courseIndex], PART_MAX);
    mark->cie = readNumber(0, PART_MAX);
    mark->see = readSee(mark->cie);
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
    int c, totalCredits = 0;

    for (c = 0; c < COURSES; c++)
        totalCredits += CREDITS[c];
    return (float)creditPoints / (float)totalCredits;
}

/* Works out every calculated member of one student from the CIE and SEE marks. */
void calculateResult(Student *s)
{
    CourseMark *mark;
    int c;

    s->total = 0;
    s->seeTotal = 0;
    s->creditPoints = 0;
    s->failed = 0;
    for (c = 0; c < COURSES; c++) {
        mark = &s->course[c];                /* mark points to one course */
        mark->gradePoint = findGradePoint(mark->cie, mark->see);
        s->total        += mark->cie + mark->see;
        s->seeTotal     += mark->see;
        s->creditPoints += CREDITS[c] * mark->gradePoint;
        if (mark->gradePoint == 0)
            s->failed++;
    }
}

/* Ranking rule: SGPA, then total marks, then SEE marks.
   Returns > 0 if a is better, < 0 if b is better, 0 if they are equal.
   Credit points are compared instead of SGPA because whole numbers are exact. */
int compareStudents(const Student *a, const Student *b)
{
    if (a->creditPoints != b->creditPoints)
        return a->creditPoints - b->creditPoints;
    if (a->total != b->total)
        return a->total - b->total;
    return a->seeTotal - b->seeTotal;
}

/* Puts pointers to the students who passed everything into list[], best first.
   Returns how many there are. The records in students[] stay where they are. */
int buildRankList(Student *students, int count, Student *list[])
{
    Student *temp;
    int i, j, ranked = 0;

    for (i = 0; i < count; i++)
        if (students[i].failed == 0)
            list[ranked++] = &students[i];

    for (i = 0; i < ranked - 1; i++) {       /* bubble sort */
        for (j = 0; j < ranked - 1 - i; j++) {
            if (compareStudents(list[j], list[j + 1]) < 0) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    return ranked;
}

/* ---------- Menu actions ---------- */

/* Linear search. Returns the address of the student, or NULL if not found. */
Student *findStudent(Student *students, int count, const char *roll)
{
    Student *p;

    for (p = students; p < students + count; p++)
        if (strcmp(p->roll, roll) == 0)
            return p;
    return NULL;
}

/* Asks for a roll number and returns that student, or NULL with a message. */
Student *askForStudent(Student *students, int count)
{
    char roll[ROLL_SIZE];
    Student *found;

    printf("Roll number: ");
    readRoll(roll);
    found = findStudent(students, count, roll);
    if (found == NULL)
        printf("No student with roll number %s.\n", roll);
    return found;
}

/* count is a pointer so that this function can change main's variable. */
void addStudent(Student *students, int *count)
{
    char roll[ROLL_SIZE];
    Student *s;
    int c;

    if (*count == MAX_STUDENTS) {
        printf("The class is full (%d students).\n", MAX_STUDENTS);
        return;
    }
    printf("Roll number: ");
    readRoll(roll);
    if (findStudent(students, *count, roll) != NULL) {
        printf("Roll number %s is already in the class.\n", roll);
        return;
    }
    s = &students[*count];                      /* first free place */
    strcpy(s->roll, roll);
    printf("Name: ");
    readName(s->name);
    for (c = 0; c < COURSES; c++)
        readCourseMark(&s->course[c], c);
    calculateResult(s);
    (*count)++;
    printStudent(s);
}

/* Changes one course after revaluation; the result is worked out again. */
void correctMarks(Student *students, int count)
{
    Student *s = askForStudent(students, count);
    int c;

    if (s == NULL)
        return;
    for (c = 0; c < COURSES; c++)
        printf("%d %s   ", c + 1, COURSE_NAME[c]);
    printf("\nWhich course? ");
    c = readNumber(1, COURSES) - 1;          /* menu 1..3 becomes index 0..2 */
    readCourseMark(&s->course[c], c);
    calculateResult(s);
    printStudent(s);
}

/* Ten made-up students, chosen so that every ranking and pass rule is used. */
void loadSampleClass(Student *students, int *count)
{
    const Student sample[] = {
        /* roll    name            Maths        Physics      C Prog      */
        { "S01", "Nila Rao",     { {46,47,0}, {44,46,0}, {48,49,0} }, 0, 0, 0, 0 },
        { "S02", "Kabir Sen",    { {40,42,0}, {38,40,0}, {42,43,0} }, 0, 0, 0, 0 },
        { "S03", "Tara Bose",    { {41,44,0}, {39,40,0}, {43,45,0} }, 0, 0, 0, 0 },
        { "S04", "Ivan Pillai",  { {35,30,0}, {33,38,0}, {30,32,0} }, 0, 0, 0, 0 },
        { "S05", "Meher Gill",   { {30,35,0}, {33,38,0}, {30,32,0} }, 0, 0, 0, 0 },
        { "S06", "Rohan Das",    { {45,15,0}, {40,41,0}, {44,46,0} }, 0, 0, 0, 0 },
        { "S07", "Zoya Khan",    { {25,27,0}, {20,18,0}, {30,31,0} }, 0, 0, 0, 0 },
        { "S08", "Vivek Nair",   { {30,35,0}, {33,38,0}, {30,32,0} }, 0, 0, 0, 0 },
        { "S09", "Leela Shah",   { {22,18,0}, {25,26,0}, {28,28,0} }, 0, 0, 0, 0 },
        { "S10", "Omar Joshi",   { {30,30,0}, {15, 0,0}, {35,33,0} }, 0, 0, 0, 0 }
    };
    int size = (int)(sizeof(sample) / sizeof(sample[0]));
    int i;

    if (*count != 0) {
        printf("The sample can be loaded only into an empty class.\n");
        return;
    }
    if (size > MAX_STUDENTS)                 /* never write past the array */
        size = MAX_STUDENTS;
    for (i = 0; i < size; i++) {
        students[i] = sample[i];                /* copies the whole structure */
        calculateResult(&students[i]);
    }
    *count = size;
    printf("%d sample students loaded.\n", size);
}

/* ---------- Output ---------- */

/* Says which pass rule was broken. Call it only for a failed course. */
void printFailReason(const CourseMark *mark)
{
    if (mark->cie < CIE_MIN)
        printf("CIE %d is below %d", mark->cie, CIE_MIN);
    else if (mark->see < SEE_MIN)
        printf("SEE %d is below %d", mark->see, SEE_MIN);
    else
        printf("total %d is below %d", mark->cie + mark->see, TOTAL_MIN);
}

void printStudent(const Student *s)
{
    const CourseMark *mark;
    int c;

    printf("\n%s  %s\n", s->roll, s->name);
    printf("  %-8s %4s %4s %6s  %s\n", "Course", "CIE", "SEE", "Total", "Grade");
    for (c = 0; c < COURSES; c++) {
        mark = &s->course[c];
        printf("  %-8s %4d %4d %6d  %-2s", COURSE_NAME[c], mark->cie, mark->see,
               mark->cie + mark->see, GRADE_NAME[mark->gradePoint]);
        if (mark->gradePoint == 0) {
            printf("  ");
            printFailReason(mark);
        }
        printf("\n");
    }
    printf("  Total %d/%d, %.2f%%, SGPA %.2f, %s\n", s->total, COURSES * COURSE_MAX,
           (float)s->total * 100 / (COURSES * COURSE_MAX), findSgpa(s->creditPoints),
           s->failed == 0 ? "PASS" : "FAIL");
}

void printResultSheet(const Student *students, int count)
{
    const Student *s;
    int c;

    if (count == 0) {
        printf("The class is empty.\n");
        return;
    }
    printf("\n%-15s %-25s", "Roll", "Name");
    for (c = 0; c < COURSES; c++)
        printf(" %-7s", COURSE_NAME[c]);
    printf(" %5s %5s Result\n", "Total", "SGPA");
    for (s = students; s < students + count; s++) {
        printf("%-15s %-25s", s->roll, s->name);
        for (c = 0; c < COURSES; c++)
            printf(" %3d %-3s", s->course[c].cie + s->course[c].see,
                   GRADE_NAME[s->course[c].gradePoint]);
        printf(" %5d %5.2f %s\n", s->total, findSgpa(s->creditPoints),
               s->failed == 0 ? "PASS" : "FAIL");
    }
}

/* Explains why s stands just below the student above. */
void printRankReason(const Student *above, const Student *s)
{
    if (above == NULL)
        printf("highest SGPA");
    else if (above->creditPoints != s->creditPoints)
        printf("lower SGPA than %s", above->roll);
    else if (above->total != s->total)
        printf("same SGPA as %s, total lower by %d", above->roll, above->total - s->total);
    else if (above->seeTotal != s->seeTotal)
        printf("same SGPA and total as %s, SEE lower by %d", above->roll,
               above->seeTotal - s->seeTotal);
    else
        printf("equal to %s on every rule, rank shared", above->roll);
}

void printRankList(Student *students, int count)
{
    Student *list[MAX_STUDENTS];             /* pointers into students[] */
    Student *above = NULL;                   /* nobody is above the first */
    int ranked = buildRankList(students, count, list);
    int i, c, rank = 1;

    printf("\n----- Rank list -----\n");
    if (ranked == 0)
        printf("Nobody to rank yet.\n");
    for (i = 0; i < ranked; i++) {
        if (above != NULL && compareStudents(above, list[i]) != 0)
            rank = i + 1;                    /* otherwise the rank is shared */
        printf("%2d  %-15s %-25s %5.2f %4d  ", rank, list[i]->roll, list[i]->name,
               findSgpa(list[i]->creditPoints), list[i]->total);
        printRankReason(above, list[i]);
        printf("\n");
        above = list[i];
    }

    if (ranked < count)
        printf("\nNot ranked (a course is not passed):\n");
    for (i = 0; i < count; i++) {
        for (c = 0; c < COURSES; c++) {
            if (students[i].course[c].gradePoint == 0) {
                printf("    %-15s %-25s %s: ", students[i].roll, students[i].name, COURSE_NAME[c]);
                printFailReason(&students[i].course[c]);
                printf("\n");
            }
        }
    }
}

void printStatistics(const Student *students, int count)
{
    int i, c, marks, sum, highest, passed = 0;

    if (count == 0) {                        /* also prevents division by zero */
        printf("The class is empty.\n");
        return;
    }
    for (i = 0; i < count; i++)
        if (students[i].failed == 0)
            passed++;
    printf("\nStudents %d, passed %d, pass percentage %.2f%%\n", count, passed,
           (float)passed * 100 / (float)count);

    for (c = 0; c < COURSES; c++) {
        sum = 0;
        highest = 0;
        for (i = 0; i < count; i++) {
            marks = students[i].course[c].cie + students[i].course[c].see;
            sum += marks;
            if (marks > highest)
                highest = marks;
        }
        printf("  %-8s average %6.2f, highest %3d\n", COURSE_NAME[c],
               (float)sum / (float)count, highest);
    }
}
