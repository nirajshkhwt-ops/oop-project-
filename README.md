# oop-project-
# Clinical Trial Dose Logger

A simple C++ console program that records every dose given to a trial participant in a file. A report then adds up the doses per participant and flags anyone over the safe limit.

## Features

- Add a dose (participant ID, drug code, quantity in mg, time slot)
- Doses are saved at the end of `trial.txt` (nothing is overwritten)
- Report shows the total dose for each participant
- Participants above the limit are marked `OVER LIMIT` (default limit: 500 mg)
- Bad lines in the file are skipped and listed, so the program never crashes

## How to run

```
g++ -o dose_log dose_log.cpp
./dose_log
```

## Menu

```
1. Add dose
2. Show report
3. Change limit
4. Exit
```

## File format

Each line of `trial.txt` has 4 values separated by commas:

```
P001,DRG-A,200,Morning
P002,DRG-A,300,Evening
```

## Code structure

| Name | Type | Purpose |
|------|------|---------|
| `Dose` | struct | Stores one dose |
| `Participant` | struct | Stores a participant's ID, total dose and dose count |
| `TrialLog` | class | `addDose()` writes to the file, `report()` reads it and totals the doses |

Concepts used: structures, classes and objects, array (vector) of objects, file append and read, exception handling (`try`/`catch`).

## Sample output

```
--- DOSE SUMMARY (limit 500 mg) ---
Participant Doses   Total(mg)   Status
P001        3       550         OVER LIMIT
P002        2       450         OK

Skipped 2 bad line(s):
  Line 4: missing field -> bad line here
  Line 5: quantity is not a number -> P003,DRG-B,abc,Morning

## Author
Niraj Kanwar Shekhawat
RTU Roll No: 25EACCS208
B.Tech CSE , II Year - III Semester


**## Sample output**
