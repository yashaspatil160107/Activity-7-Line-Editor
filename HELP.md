# HELP — Simple Line Editor

Start the program and type `help` to display the command list. Commands are case-sensitive.

| Command | Purpose |
|---|---|
| `insert <line> <text>` | Insert text before the specified 1-based line number. Use `count + 1` to append. |
| `delete <line>` | Delete the specified 1-based line. |
| `display` | Display every line with its line number. |
| `save [filename]` | Save the document. If omitted, uses `document.txt`. |
| `load <filename>` | Load a text file, replacing the current in-memory document only if loading succeeds. |
| `search <phrase>` | Find the phrase and report each matching line. |
| `replace <line|all> <old>|<new>` | Replace all occurrences of `old` on one line or throughout the document. |
| `stats` | Show line, word, and character counts. |
| `help` | Display command help. |
| `quit` | Exit the editor. |

## Examples

```text
insert 1 First line
insert 2 A second line
insert 2 Inserted between the first and second
display
delete 2
search second
replace all second|2nd
stats
save my_notes.txt
load my_notes.txt
quit
```

### Important notes
- Line numbers start at 1.
- `insert 1 ...` inserts at the beginning; `insert <current line count + 1> ...` appends.
- `delete` rejects line numbers outside the current document.
- `replace` uses the first `|` as the separator between old and new text. Do not include `|` in the old text.
- Empty search phrases and empty old replacement text are rejected.
- Saving writes one document line per file line. Use a `.txt` filename for ordinary text files.
