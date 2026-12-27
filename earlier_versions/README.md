# Student Grading and Ranking System in C

> This is the earlier, longer program in five files. The current program is
> [`student_grading.c`](../student_grading.c) in the main folder.

A console program for the Programming in C continuous assessment (CCA).
One application grows through five versions, one for each module of the course.

It reads CIE and SEE marks, works out grades and SGPA, and ranks the class.
**The rank list also gives the reason for every rank**: why one student is above
another, how a tie was settled, and which rule a student missed.

```
 1  S01   Nila Rao      10.00  280  highest SGPA
 2  S03   Tara Bose      8.64  252  lower SGPA than S01
 3  S02   Kabir Sen      8.64  245  same SGPA as S03, total lower by 7
 4  S05   Meher Gill     7.36  198  lower SGPA than S02
 4  S08   Vivek Nair     7.36  198  equal to S05 on every rule, rank shared
 6  S04   Ivan Pillai    7.36  198  same SGPA and total as S08, SEE lower by 5

Not ranked (a course is not passed):
    S07   Zoya Khan     Physics: total 38 is below 40
```

(Columns narrowed here. All students are made up.)

## Versions

| File | Module | What it adds |
|---|---|---|
| `src/v1_basic.c` | 1 | One student, three courses, totals and percentage |
| `src/v2_decisions_loops.c` | 2 | Many students, checked input, grades, pass rules, SGPA, topper |
| `src/v3_functions.c` | 3 | The same behaviour, split into functions |
| `src/v4_arrays_strings.c` | 4 | Class stored in arrays, names and roll numbers, menu, search, rank list, statistics |
| `earlier_versions/src/v5_structures_pointers.c` | 5 | Structures and pointers, marks correction, sample class |

## Build and run

You need only a C compiler such as GCC. There are no other dependencies.

```
gcc -Wall -Wextra -std=c11 earlier_versions/src/v5_structures_pointers.c -o v5
./v5
```

On Windows, run `v5` instead of `./v5`. For a quick demo choose `7` (load the
sample class), then `4` (rank list).

## Rules used

- Each course: CIE out of 50 and SEE out of 50.
- To pass: CIE at least 20, SEE at least 18, and total at least 40.
- Grades: O 90+, A+ 80+, A 70+, B+ 60+, B 55+, C 50+, P 40+, otherwise F.
- SGPA = sum of (credits x grade point) / sum of credits.
- Rank order: SGPA, then total marks, then SEE marks. Equal on all three means a shared rank.

The pass rules, grade bands and SGPA formula follow the
[VTU B.E./B.Tech Regulations 2025](https://vtu.ac.in/wp-content/uploads/2026/05/B.E.B.Tech2025.pdf)
(clauses 25OB11.1, 25OB12.0, 25OB22.0 and 25OB25.0). The rank order is this
project's own rule, and the course credits (4, 4, 3) are sample values.

## Tests

```
sh earlier_versions/tests/run_tests.sh
```

This compiles all five versions, runs the 27 inputs in `tests/cases` and compares
the results with `tests/expected`. On Windows, use Git Bash. Full terminal sessions
are in `sample_output`.

## Limits

- Data is kept in memory only, so it is lost when the program closes.
- Three fixed courses and at most 60 students.
- A student with low CIE gets F here; VTU's grade card uses NS for that case.
