// STUDENT GRADING AND RANKING SYSTEM
// Reads marks, gives grades and SGPA, and ranks the class with a reason
// for every rank. Students can be saved to a file and loaded again.
//
// Compile: gcc -Wall student_grading.c -o grading

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ---------- MODULE 1: constants ----------
#define SUBJECTS 3
#define MAX_STUDENTS 60
#define NAME_SIZE 25              // 24 letters + end mark '\0'
#define TOTAL_CREDITS 11          // 4 + 4 + 3
#define FILE_NAME "students.txt"

// ---------- MODULE 4: arrays and strings ----------
const char subject[SUBJECTS][10] = {"Maths", "Physics", "C Prog"};
const int  credit[SUBJECTS] = {4, 4, 3};
// grade[grade point] gives the letter; 1, 2 and 3 are not used
const char grade[11][3] = {"F", "", "", "", "P", "C", "B", "B+", "A", "A+", "O"};

// ---------- MODULE 5: structure ----------
typedef struct {
    int  roll;
    char name[NAME_SIZE];
    int  cie[SUBJECTS];
    int  see[SUBJECTS];
    int  total;                   // these three are filled by calculate()
    float sgpa;
    int  passed;                  // 1 = passed every subject, 0 = failed
} Student;

// ---------- MODULE 3: function declarations ----------
int  readNumber(int min, int max);
void readName(char name[]);
int  gradePoint(int cie, int see);
void printReason(int j, int cie, int see);
void calculate(Student *s);
int  isBetter(Student a, Student b);
void swap(Student *a, Student *b);
int  rollUsed(Student s[], int n, int roll);
int  isValid(Student s);
int  addStudent(Student s[], int n);
void showResults(Student s[], int n);
void showRankList(Student s[], int n);
void saveFile(Student s[], int n);
int  loadFile(Student s[], int n);

int main(void)
{
    Student s[MAX_STUDENTS];      // MODULE 5: array of structures
    int n = 0;                    // MODULE 1: number of students stored
    int choice;

    printf("STUDENT GRADING AND RANKING SYSTEM\n");
    do {                          // MODULE 2: menu loop
        printf("\n1 Add  2 Results  3 Rank list  4 Save  5 Load  0 Exit\n");
        printf("Choice: ");
        choice = readNumber(0, 5);

        switch (choice) {         // MODULE 2: selection
            case 1: n = addStudent(s, n); break;
            case 2: showResults(s, n);    break;
            case 3: showRankList(s, n);   break;
            case 4: saveFile(s, n);       break;
            case 5: n = loadFile(s, n);   break;
        }
    } while (choice != 0);

    printf("Thank you.\n");
    return 0;
}

// ---------- MODULE 3: functions, using MODULE 2 loops and decisions ----------

// Reads one line and asks again until it holds a whole number from min to max
int readNumber(int min, int max)
{
    char line[50], extra;
    int n;

    while (1) {
        if (fgets(line, 50, stdin) == NULL)      // no more input
            exit(0);
        // sscanf returns 1 only when there is a number and nothing after it
        if (sscanf(line, "%4d %c", &n, &extra) == 1 && n >= min && n <= max)
            return n;
        printf("  Enter a whole number from %d to %d: ", min, max);
    }
}

// Returns 0 for fail, or 4 to 10
int gradePoint(int cie, int see)
{
    int marks = cie + see;

    if (cie < 20 || see < 18 || marks < 40) return 0;    // pass rules first
    if (marks >= 90) return 10;
    if (marks >= 80) return 9;
    if (marks >= 70) return 8;
    if (marks >= 60) return 7;
    if (marks >= 55) return 6;
    if (marks >= 50) return 5;
    return 4;
}

// For a failed subject, prints its name and the pass rule that was missed
void printReason(int j, int cie, int see)
{
    if (gradePoint(cie, see) != 0)
        return;                                  // passed: nothing to print
    printf(" %s ", subject[j]);
    if (cie < 20)      printf("CIE below 20");
    else if (see < 18) printf("SEE below 18");
    else               printf("total below 40");
}

// ---------- MODULE 4: string input ----------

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

// ---------- MODULE 5: structures and pointers ----------

// s is a pointer, so the real student is changed and not a copy
void calculate(Student *s)
{
    int j, gp, points = 0;        // points = sum of credit x grade point

    s->total = 0;
    s->passed = 1;
    for (j = 0; j < SUBJECTS; j++) {
        gp = gradePoint(s->cie[j], s->see[j]);
        s->total = s->total + s->cie[j] + s->see[j];
        points = points + credit[j] * gp;
        if (gp == 0)
            s->passed = 0;
    }
    s->sgpa = (float)points / TOTAL_CREDITS;
}

// Ranking rule: passed students first, then SGPA, then total marks
int isBetter(Student a, Student b)
{
    if (a.passed != b.passed) return a.passed > b.passed;
    if (a.sgpa != b.sgpa)     return a.sgpa > b.sgpa;
    return a.total > b.total;
}

// Exchanges two students
void swap(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// Returns 1 if one of the n students already has this roll number
int rollUsed(Student s[], int n, int roll)
{
    int i;

    for (i = 0; i < n; i++)
        if (s[i].roll == roll)
            return 1;
    return 0;
}

// Returns 1 if a student from the file is within the limits used for typing
int isValid(Student s)
{
    int j;

    if (s.roll < 1 || s.roll > 999 || !isalpha((unsigned char)s.name[0]))
        return 0;
    for (j = 0; j < SUBJECTS; j++)
        if (s.cie[j] < 0 || s.cie[j] > 50 || s.see[j] < 0 || s.see[j] > 50)
            return 0;
    return 1;
}

// Adds one student at position n and returns the new number of students
int addStudent(Student s[], int n)
{
    int j;

    if (n == MAX_STUDENTS) {                     // never go past the array
        printf("The class is full.\n");
        return n;
    }
    printf("Roll number: ");
    s[n].roll = readNumber(1, 999);
    if (rollUsed(s, n, s[n].roll)) {
        printf("This roll number is already there.\n");
        return n;
    }
    printf("Name: ");
    readName(s[n].name);
    for (j = 0; j < SUBJECTS; j++) {
        printf("%s CIE (0-50): ", subject[j]);
        s[n].cie[j] = readNumber(0, 50);
        printf("%s SEE (0-50): ", subject[j]);
        s[n].see[j] = readNumber(0, 50);
    }
    calculate(&s[n]);                            // & gives the address
    printf("Student added.\n");
    return n + 1;
}

void showResults(Student s[], int n)
{
    int i, j;

    printf("\n%-5s %-25s", "Roll", "Name");
    for (j = 0; j < SUBJECTS; j++)
        printf("%-9s", subject[j]);
    printf("Total  Percent  SGPA  Result\n");

    for (i = 0; i < n; i++) {
        printf("%-5d %-25s", s[i].roll, s[i].name);
        for (j = 0; j < SUBJECTS; j++)
            printf("%3d %-5s", s[i].cie[j] + s[i].see[j],
                   grade[gradePoint(s[i].cie[j], s[i].see[j])]);
        printf("%5d  %6.2f%%  %5.2f  %s\n", s[i].total,
               s[i].total * 100.0 / (SUBJECTS * 100), s[i].sgpa,
               s[i].passed ? "PASS" : "FAIL");
    }
    printf("%d student(s)\n", n);
}

// Sorts the class, then prints each student with the reason for the place
void showRankList(Student s[], int n)
{
    int i, j, rank = 1;

    for (i = 0; i < n - 1; i++)                  // bubble sort, best first
        for (j = 0; j < n - 1 - i; j++)
            if (isBetter(s[j + 1], s[j]))
                swap(&s[j], &s[j + 1]);

    printf("\nRank Roll  %-25s SGPA  Total  Reason\n", "Name");
    for (i = 0; i < n; i++) {
        if (i > 0 && isBetter(s[i - 1], s[i]))   // equal students share a rank
            rank = i + 1;
        if (s[i].passed)
            printf("%3d", rank);
        else
            printf("  -");
        printf("  %-5d %-24s %5.2f  %4d   ", s[i].roll, s[i].name, s[i].sgpa, s[i].total);

        if (s[i].passed == 0) {
            printf("not ranked:");
            for (j = 0; j < SUBJECTS; j++)
                printReason(j, s[i].cie[j], s[i].see[j]);
        }
        else if (i == 0)
            printf("top of the class");
        else if (s[i].sgpa != s[i - 1].sgpa)
            printf("lower SGPA than roll %d", s[i - 1].roll);
        else if (s[i].total != s[i - 1].total)
            printf("same SGPA as roll %d, total lower by %d",
                   s[i - 1].roll, s[i - 1].total - s[i].total);
        else
            printf("equal to roll %d, rank shared", s[i - 1].roll);
        printf("\n");
    }
}

// ---------- FILE HANDLING (extra): keeps the data after the program closes ----------

// One line per student: roll, six marks, name
void saveFile(Student s[], int n)
{
    FILE *fp;
    int i;

    if (n == 0) {
        printf("Nothing to save.\n");
        return;
    }
    fp = fopen(FILE_NAME, "w");                  // "w" = write a new file
    if (fp == NULL) {
        printf("Could not open the file.\n");
        return;
    }
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %d %d %d %d %d %d %s\n", s[i].roll, s[i].cie[0], s[i].see[0],
                s[i].cie[1], s[i].see[1], s[i].cie[2], s[i].see[2], s[i].name);
    fclose(fp);
    printf("%d student(s) saved in %s\n", n, FILE_NAME);
}

// Replaces the students in memory with the correct lines of the file
int loadFile(Student s[], int n)
{
    FILE *fp = fopen(FILE_NAME, "r");            // "r" = read
    char line[200], extra;
    int i = 0, skipped = 0;

    if (fp == NULL) {
        printf("%s was not found.\n", FILE_NAME);
        return n;
    }
    while (fgets(line, 200, fp) != NULL) {       // one line at a time
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')                     // empty line: ignore it
            continue;
        // 8 = seven numbers, a space (%*[ ] skips it) and a name of up to 24
        if (i < MAX_STUDENTS &&
            sscanf(line, "%4d %4d %4d %4d %4d %4d %4d%*[ ]%24[^\n]%c", &s[i].roll,
                   &s[i].cie[0], &s[i].see[0], &s[i].cie[1], &s[i].see[1],
                   &s[i].cie[2], &s[i].see[2], s[i].name, &extra) == 8 &&
            isValid(s[i]) && !rollUsed(s, i, s[i].roll)) {
            calculate(&s[i]);
            i++;
        }
        else
            skipped++;
    }
    fclose(fp);
    printf("%d student(s) loaded from %s\n", i, FILE_NAME);
    if (skipped > 0)
        printf("%d line(s) skipped: wrong data, repeated roll or class full.\n", skipped);
    return i;
}
