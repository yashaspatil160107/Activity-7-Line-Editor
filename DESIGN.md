# Paper Design Plan — Simple Line Editor

> Use this as the basis for the required team paper design. The activity specifically asks for the design and core logic to be hand-written before coding. Copy the key points and pseudocode onto paper as a team, add the team members' initials, and submit a photo/scan of that page. This typed file is supporting documentation only.

## 1. Problem understanding
Build a command-line editor that stores text one line at a time. The user enters commands that operate on 1-based line numbers. The program must allow creating, viewing, modifying, and saving/loading a small text document.

## 2. Data structure
Use a dynamic array of strings:
- `char **lines`: array of pointers; each pointer stores one line.
- `count`: number of active lines.
- `capacity`: allocated pointer slots.

**Justification:** It supports direct access by line number and simple traversal for display, search, save, and statistics. Insert/delete shift pointers, which is acceptable for small documents. Capacity grows geometrically (doubling), so the array does not need to be reallocated for every insertion.

## 3. Command set
`insert <line> <text>`, `delete <line>`, `display`, `save [filename]`, `load <filename>`, `search <phrase>`, `replace <line|all> <old>|<new>`, `stats`, `help`, `quit`.

## 4. Core logic pseudocode

### Insert
```text
INSERT(document, line_number, text):
    if line_number < 1 or line_number > count + 1:
        report invalid line
        return
    ensure array capacity for count + 1
    allocate a copy of text
    for i from count down to line_number:
        lines[i] = lines[i - 1]
    lines[line_number - 1] = copied text
    count = count + 1
```

### Delete
```text
DELETE(document, line_number):
    if line_number < 1 or line_number > count:
        report invalid line
        return
    free lines[line_number - 1]
    for i from line_number - 1 to count - 2:
        lines[i] = lines[i + 1]
    count = count - 1
```

### Display
```text
DISPLAY(document):
    if count is zero:
        print "document is empty"
    otherwise:
        for i from 0 to count - 1:
            print i + 1 and lines[i]
```

## 5. Function plan
- `init_document`, `free_document`
- `reserve_lines`, `copy_string`
- `insert_line`, `delete_line`, `display_document`
- `save_document`, `load_document`
- `search_document`, `replace_in_line`, `show_stats`
- `show_help`, `main`

## 6. Edge cases considered
- Insert into an empty document at line 1.
- Append at `count + 1`.
- Reject line number 0 and numbers greater than allowed range.
- Delete the only line and display an empty document.
- Load/save failures do not crash the editor.
- Search with no match and empty search phrase.
- Replace with no match, empty old text, and replacement text containing spaces.
