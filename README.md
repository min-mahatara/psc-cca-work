# Student Grading and Ranking System in C

One C program for the Programming in C continuous assessment (CCA). It reads the marks
of a class, gives grades, makes a rank list, saves it in a file and answers searches.

## Run it

```
gcc -Wall student_grading.c -o grading
./grading
```

On Windows, type `.\grading` for the second line. Enter the number of students and
their marks. The program prints the rank list, saves it in `students.txt` in the same
folder, and then answers searches by roll number until you enter 0.

```
Rank  Roll  Name                       Phy  Maths    C  Total     Per  CGPA  Grade
1     4     Nila Rao                    92     95   98    285   95.00  9.50      A
2     5     Meher Gill                  72     68   70    210   70.00  7.00      B
2     6     Vivek Nair                  70     65   75    210   70.00  7.00      B
-     2     Rohan Das                   35     90   95    220   73.33  7.33      F
```

Searching for roll 5 ends with `Reason: 75 marks behind Nila Rao`. All students are made up.

## Where each topic is

| Module | In `student_grading.c` |
|---|---|
| 1 Basics | variables, arithmetic, `printf` with widths |
| 2 Decisions and loops | grade rules, input check with `while`, search with `do while` |
| 3 Functions | `readNumber`, `calculate`, `sortStudents`, `printList` |
| 4 Arrays and strings | array of 50 students, names with spaces |
| 5 Structures and pointers | `struct student`, `calculate(struct student *p)` |
| Extra | file handling: `fopen`, `fprintf`, `fclose` |

## Folders

- `stages/`: four small programs that lead to the final one, for modules 1 to 4.
- `sample_output/`: real runs of the program and the stages.
- `tests/`: `sh tests/run_tests.sh` runs 18 inputs and compares the output with the
  recorded results. On Windows, use Git Bash.
- `earlier_versions/`: older programs. `menu_version/` is a longer menu program with CIE,
  SEE and SGPA. The rest is the first version in five files.

## Rules

- **Pass:** at least 40 out of 100 in every subject.
- **Percentage:** total / 3. **CGPA:** percentage / 10.
- **Grade:** A from 80, B from 60, otherwise C. F if any subject is below 40.
  This is the program's own simple scale, not BMSIT's official grades.
- **Rank:** passed students first, then the highest total. The same total shares a rank.
- **Wrong input:** letters and numbers out of range are asked again.

## Known limits

- The same roll number can be entered twice.
- A decimal such as 45.5 is read as 45.
- Each subject has one mark out of 100, so CIE and SEE are not checked separately.
- A name longer than 24 characters is cut.
- `students.txt` is written again in every run. The program does not read it back.

## Sources

- **Pass mark of 40:** the total that BMSITM needs in a subject, from its notification on the
  [CIE and SEE pattern](https://bmsit.ac.in/pdf/autonomous/2025-batch/2025%20Batch%20CIE%20and%20SEE%20pattern%20for%20UG%20Students.pdf)
  (24-10-2025, for the 2025 batch onwards).
- **CGPA:** BMSITM gives percentage = CGPA x 10
  ([Examination Section](https://bmsit.ac.in/examinationsection.php)). The program uses the
  reverse, so its CGPA is an estimate.
