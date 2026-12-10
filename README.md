# Simple Line Editor in C

**Activity 7 — Build a Simple Line Editor in C**  
**Course:** Portfolio Building — Studio Course | 3rd Semester  

## Overview
A terminal-based line editor that stores a document as a dynamically allocated array of strings. It supports all four core features in the activity and three bonus features.

## Implemented features
- Insert a line at a 1-based line number (including append at `count + 1`).
- Delete a line by 1-based line number.
- Display the document with line numbers.
- Save to and load from a text file.
- **Bonus:** search, find-and-replace, and line/word/character statistics.

Undo is not implemented.

## Data structure and design justification
The editor uses a **dynamic array of strings** (`char **lines`) with a line count and capacity. It gives constant-time indexed access and straightforward display/search. Insertion and deletion require shifting pointers, which is acceptable for the small documents expected in this activity. Capacity doubles when more space is needed, reducing repeated allocations.

## Requirements
- GCC compiler
- C standard library
- Terminal / command prompt

## Compile
```bash
gcc -std=c11 -Wall -Wextra -pedantic -o line_editor line_editor.c
```

## Run
```bash
./line_editor
```
On Windows with MinGW:
```powershell
gcc -std=c11 -Wall -Wextra -pedantic -o line_editor.exe line_editor.c
.\line_editor.exe
```
If `document.txt` exists in the current directory, it is loaded automatically. Otherwise, the editor starts empty.

## Example session
```text
editor> insert 1 Hello from the line editor
Line inserted.
editor> insert 2 This is line two
Line inserted.
editor> display
   1 | Hello from the line editor
   2 | This is line two
editor> search line
Found on line 2: This is line two
editor> replace all line|sentence
Replacements made: 1
editor> stats
Lines: 2
Words: 10
Characters (excluding line breaks): 48
editor> save notes.txt
Saved to notes.txt.
editor> quit
Editor closed.
```

## Project files
- `line_editor.c` — implementation
- `HELP.md` — command reference and usage examples
- `DESIGN.md` — design, algorithms, and pseudocode
- `TESTING.md` — suggested test cases and expected behavior

## Submission checklist
- [ ] Replace the team-member placeholders.
- [ ] Compile and run the program on your own machine.
- [ ] Execute the test cases and record actual results.
- [ ] Add a photo/scan of the team's **handwritten** paper design if required by the instructor. `DESIGN.md` is a typed design aid, not a substitute for the handwritten deliverable.
- [ ] Create a GitHub repository, add these files, and push your commits. This package does not itself create or push a GitHub repository.
