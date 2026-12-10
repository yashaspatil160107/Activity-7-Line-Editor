# Testing Plan

Run the following tests after compiling. Record the actual outcome observed on your machine before submission.

| Test | Commands / action | Expected result |
|---|---|---|
| Empty display | `display` | Reports that the document is empty. |
| Insert first line | `insert 1 Hello` then `display` | One line appears as line 1. |
| Append | `insert 2 World` | New line appears as line 2. |
| Insert in middle | `insert 2 Middle` | Existing line 2 shifts to line 3. |
| Invalid insert | `insert 0 Bad` | Rejects invalid line number without crashing. |
| Delete middle | `delete 2` | Line 2 is removed; later lines shift up. |
| Invalid delete | `delete 99` | Reports invalid line number. |
| Delete only line | Create one line, then `delete 1`, then `display` | Document becomes empty. |
| Search | `search Hello` | Reports each matching line number. |
| Replace | `replace all Hello|Hi` | Replaces all occurrences. |
| Statistics | `stats` | Reports line, word, and character counts. |
| Save/load | `save test.txt`, then `load test.txt`, then `display` | Saved text is restored. |
| Missing file | `load missing.txt` | Reports failure; current document remains unchanged. |

**Record actual test results:** [Fill in pass/fail and any notes after running locally.]
