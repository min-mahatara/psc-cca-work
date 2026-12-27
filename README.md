# Student Grading and Ranking System in C

One C program for the Programming in C continuous assessment (CCA).

It reads CIE and SEE marks, gives grades and SGPA, and makes a rank list that
**prints the reason for every rank**. The class can be saved to a file and loaded again.

```
Rank Roll  Name                      SGPA  Total  Reason
  1  2     Nila Rao                 10.00   280   top of the class
  2  3     Tara Bose                 8.64   252   lower SGPA than roll 2
  3  1     Kabir Sen                 8.64   245   same SGPA as roll 3, total lower by 7
  4  4     Meher Gill                7.36   198   lower SGPA than roll 1
  4  6     Vivek Nair                7.36   198   equal to roll 4, rank shared
  -  5     Rohan Das                 6.00   231   not ranked: Maths SEE below 18
```

All students are made up.

## Run it

```
gcc -Wall student_grading.c -o grading
./grading
```

On Windows, run `grading`. Keep `students.txt` in the same folder.
Choose `5` to load the sample class, then `3` for the rank list.

## Where each topic is

The code has `// MODULE` comments.

| Module | In `student_grading.c` |
|---|---|
| 1 Basics | constants, variables, formatted output |
| 2 Decisions and loops | menu loop, `switch`, grade ladder |
| 3 Functions | `readNumber`, `gradePoint`, `printReason`, `isValid` and others |
| 4 Arrays and strings | subject and grade tables, `readName` |
| 5 Structures and pointers | `Student`, `calculate`, `swap` |
| Extra | file handling: `saveFile`, `loadFile` |

`stages/` has the four small programs that lead to the final one, one for each of
modules 1 to 4. `earlier_versions/` keeps the first, longer version (V1 to V5, five files).

## Rules

- Pass a subject: CIE at least 20 of 50, SEE at least 18 of 50, total at least 40.
- Grades: O 90+, A+ 80+, A 70+, B+ 60+, B 55+, C 50+, P 40+, otherwise F.
- SGPA = sum of (credit x grade point) / sum of credits.
- Rank: SGPA, then total marks. Equal on both means a shared rank.
- Input: marks 0 to 50, roll numbers 1 to 999 with no repeats. Wrong typed input is asked
  again. A wrong line in `students.txt` is skipped, and the program says how many it skipped.

Where the rules come from:

- **Pass marks:** the BMSITM notification on the
  [CIE and SEE pattern](https://bmsit.ac.in/pdf/autonomous/2025-batch/2025%20Batch%20CIE%20and%20SEE%20pattern%20for%20UG%20Students.pdf)
  (24-10-2025, for the 2025 batch onwards).
- **Credits 4, 4 and 3:** the BMSITM
  [First Year Scheme 2026-27](https://bmsit.ac.in/autonomous.php).
- **Grade letters and SGPA formula:** the
  [VTU B.E./B.Tech Regulations 2025](https://vtu.ac.in/wp-content/uploads/2026/05/B.E.B.Tech2025.pdf),
  because the [BMSITM Examination Section](https://bmsit.ac.in/examinationsection.php)
  says it follows VTU regulations. The 2021 BMSITM regulations used other letters.
- **Rank order:** our own rule.

## Tests

`sh tests/run_tests.sh` compiles the program and the stages, runs 25 inputs and
compares the output with the recorded results. On Windows, use Git Bash.
