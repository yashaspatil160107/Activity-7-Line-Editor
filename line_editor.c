/*
 * Simple Line Editor in C
 * Features: insert, delete, display, save/load, search, replace, statistics.
 * Build: gcc -std=c11 -Wall -Wextra -pedantic -o line_editor line_editor.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_CAPACITY 8
#define MAX_INPUT 4096
#define DEFAULT_FILE "document.txt"

typedef struct {
    char **lines;
    size_t count;
    size_t capacity;
} Document;

static void init_document(Document *doc) {
    doc->lines = NULL;
    doc->count = 0;
    doc->capacity = 0;
}

static void free_document(Document *doc) {
    for (size_t i = 0; i < doc->count; ++i) free(doc->lines[i]);
    free(doc->lines);
    init_document(doc);
}

static int reserve_lines(Document *doc, size_t needed) {
    if (needed <= doc->capacity) return 1;
    size_t new_capacity = doc->capacity ? doc->capacity : INITIAL_CAPACITY;
    while (new_capacity < needed) new_capacity *= 2;
    char **tmp = realloc(doc->lines, new_capacity * sizeof(*tmp));
    if (!tmp) return 0;
    doc->lines = tmp;
    doc->capacity = new_capacity;
    return 1;
}

static char *copy_string(const char *s) {
    size_t n = strlen(s) + 1;
    char *copy = malloc(n);
    if (copy) memcpy(copy, s, n);
    return copy;
}

/* Insert before the given 1-based line number; count+1 appends. */
static int insert_line(Document *doc, size_t line_no, const char *text) {
    if (line_no < 1 || line_no > doc->count + 1) return 0;
    if (!reserve_lines(doc, doc->count + 1)) return -1;
    char *copy = copy_string(text);
    if (!copy) return -1;
    size_t index = line_no - 1;
    for (size_t i = doc->count; i > index; --i)
        doc->lines[i] = doc->lines[i - 1];
    doc->lines[index] = copy;
    doc->count++;
    return 1;
}

static int delete_line(Document *doc, size_t line_no) {
    if (line_no < 1 || line_no > doc->count) return 0;
    size_t index = line_no - 1;
    free(doc->lines[index]);
    for (size_t i = index; i + 1 < doc->count; ++i)
        doc->lines[i] = doc->lines[i + 1];
    doc->count--;
    return 1;
}

static void display_document(const Document *doc) {
    if (doc->count == 0) {
        puts("[document is empty]");
        return;
    }
    for (size_t i = 0; i < doc->count; ++i)
        printf("%4zu | %s\n", i + 1, doc->lines[i]);
}

static int save_document(const Document *doc, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return 0;
    for (size_t i = 0; i < doc->count; ++i) {
        if (fprintf(fp, "%s\n", doc->lines[i]) < 0) {
            fclose(fp);
            return 0;
        }
    }
    return fclose(fp) == 0;
}

static int load_document(Document *doc, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    Document loaded;
    init_document(&loaded);
    char buffer[MAX_INPUT];
    while (fgets(buffer, sizeof buffer, fp)) {
        size_t len = strlen(buffer);
        if (len && buffer[len - 1] == '\n') buffer[--len] = '\0';
        if (len && buffer[len - 1] == '\r') buffer[--len] = '\0';
        if (insert_line(&loaded, loaded.count + 1, buffer) != 1) {
            free_document(&loaded);
            fclose(fp);
            return 0;
        }
    }
    if (ferror(fp)) {
        free_document(&loaded);
        fclose(fp);
        return 0;
    }
    fclose(fp);
    free_document(doc);
    *doc = loaded;
    return 1;
}

static void search_document(const Document *doc, const char *phrase) {
    int found = 0;
    if (!*phrase) {
        puts("Search phrase cannot be empty.");
        return;
    }
    for (size_t i = 0; i < doc->count; ++i) {
        if (strstr(doc->lines[i], phrase)) {
            printf("Found on line %zu: %s\n", i + 1, doc->lines[i]);
            found = 1;
        }
    }
    if (!found) puts("No matches found.");
}

/* Replace all occurrences in one line. Returns number of replacements. */
static int replace_in_line(char **line, const char *old_text, const char *new_text) {
    if (!*old_text) return -1;
    size_t old_len = strlen(old_text), new_len = strlen(new_text);
    int count = 0;
    const char *p = *line;
    
    while ((p = strstr(p, old_text)) != NULL) {
        ++count;
        p += old_len;
        /* Avoid counting the same prefix more than once. */
        if (count > 1000000) return -1;
    }
    if (!count) return 0;

    size_t source_len = strlen(*line);
    size_t result_len = source_len;
    if (new_len >= old_len) result_len += (new_len - old_len) * (size_t)count;
    else result_len -= (old_len - new_len) * (size_t)count;

    char *result = malloc(result_len + 1);
    if (!result) return -1;
    const char *src = *line;
    char *dst = result;
    const char *match;
    while ((match = strstr(src, old_text)) != NULL) {
        size_t prefix = (size_t)(match - src);
        memcpy(dst, src, prefix);
        dst += prefix;
        memcpy(dst, new_text, new_len);
        dst += new_len;
        src = match + old_len;
    }
    strcpy(dst, src);
    free(*line);
    *line = result;
    return count;
}

static void show_help(void) {
    puts("Commands:");
    puts("  insert <line> <text>   Insert text before line; use count+1 to append.");
    puts("  delete <line>          Delete the specified 1-based line.");
    puts("  display                Show all lines with line numbers.");
    puts("  save [filename]        Save document (default: document.txt).");
    puts("  load <filename>        Replace current document with file contents.");
    puts("  search <phrase>        Find phrase and report matching line numbers.");
    puts("  replace <line|all> <old>|<new>  Replace text; separate old/new with |.");
    puts("  stats                  Show line, word, and character counts.");
    puts("  help                   Show this help.");
    puts("  quit                   Exit the editor.");
}

static void show_stats(const Document *doc) {
    size_t words = 0, chars = 0;
    for (size_t i = 0; i < doc->count; ++i) {
        const unsigned char *p = (const unsigned char *)doc->lines[i];
        int in_word = 0;
        chars += strlen(doc->lines[i]);
        while (*p) {
            if (isspace(*p)) in_word = 0;
            else if (!in_word) { words++; in_word = 1; }
            ++p;
        }
    }
    printf("Lines: %zu\nWords: %zu\nCharacters (excluding line breaks): %zu\n",
           doc->count, words, chars);
}

static char *skip_spaces(char *s) {
    while (*s && isspace((unsigned char)*s)) ++s;
    return s;
}

int main(void) {
    Document doc;
    init_document(&doc);

    if (load_document(&doc, DEFAULT_FILE))
        printf("Loaded %zu line(s) from %s.\n", doc.count, DEFAULT_FILE);
    else
        printf("Starting with an empty document (no %s loaded).\n", DEFAULT_FILE);

    puts("Simple Line Editor. Type 'help' for commands.");
    char input[MAX_INPUT];

    for (;;) {
        printf(" editor> ");
        if (!fgets(input, sizeof input, stdin)) break;
        input[strcspn(input, "\r\n")] = '\0';
        char *command = skip_spaces(input);
        if (!*command) continue;

        char *arg = command;
        while (*arg && !isspace((unsigned char)*arg)) ++arg;
        if (*arg) *arg++ = '\0';
        arg = skip_spaces(arg);

        if (strcmp(command, "insert") == 0) {
            char *end;
            unsigned long n = strtoul(arg, &end, 10);
            if (end == arg || (*end && !isspace((unsigned char)*end))) {
                puts("Usage: insert <line> <text>");
                continue;
            }
            char *text = skip_spaces(end);
            if (!*text) { puts("Text cannot be empty."); continue; }
            int result = insert_line(&doc, (size_t)n, text);
            if (result == 1) puts("Line inserted.");
            else if (result == 0) printf("Invalid line. Use 1 to %zu.\n", doc.count + 1);
            else puts("Not enough memory to insert the line.");
        } else if (strcmp(command, "delete") == 0) {
            char *end;
            unsigned long n = strtoul(arg, &end, 10);
            if (end == arg || *skip_spaces(end)) { puts("Usage: delete <line>"); continue; }
            if (delete_line(&doc, (size_t)n)) puts("Line deleted.");
            else printf("Invalid line. Current line range: 1 to %zu.\n", doc.count);
        } else if (strcmp(command, "display") == 0) {
            display_document(&doc);
        } else if (strcmp(command, "save") == 0) {
            const char *filename = *arg ? arg : DEFAULT_FILE;
            if (save_document(&doc, filename)) printf("Saved to %s.\n", filename);
            else printf("Could not save '%s'. Check the path and permissions.\n", filename);
        } else if (strcmp(command, "load") == 0) {
            if (!*arg) { puts("Usage: load <filename>"); continue; }
            if (load_document(&doc, arg)) printf("Loaded %zu line(s) from %s.\n", doc.count, arg);
            else printf("Could not load '%s'; current document was not changed.\n", arg);
        } else if (strcmp(command, "search") == 0) {
            search_document(&doc, arg);
        } else if (strcmp(command, "replace") == 0) {
            char *target_end = arg;
            while (*target_end && !isspace((unsigned char)*target_end)) ++target_end;
            if (!*target_end) { puts("Usage: replace <line|all> <old>|<new>"); continue; }
            *target_end++ = '\0';
            char *spec = skip_spaces(target_end);
            char *separator = strchr(spec, '|');
            if (!separator) { puts("Separate old and new text with |."); continue; }
            *separator++ = '\0';
            char *old_text = spec;
            char *new_text = separator;
            while (*old_text && isspace((unsigned char)*old_text)) ++old_text;
            while (*new_text && isspace((unsigned char)*new_text)) ++new_text;
            if (!*old_text) { puts("Old text cannot be empty."); continue; }
            int total = 0, failed = 0;
            if (strcmp(arg, "all") == 0) {
                for (size_t i = 0; i < doc.count; ++i) {
                    int r = replace_in_line(&doc.lines[i], old_text, new_text);
                    if (r < 0) failed = 1; else total += r;
                }
            } else {
                char *end;
                unsigned long n = strtoul(arg, &end, 10);
                if (end == arg || *end || n < 1 || n > doc.count) {
                    puts("Target must be 'all' or a valid line number.");
                    continue;
                }
                int r = replace_in_line(&doc.lines[n - 1], old_text, new_text);
                if (r < 0) failed = 1; else total = r;
            }
            if (failed) puts("Replacement could not be completed (memory or input error).");
            else printf("Replacements made: %d\n", total);
        } else if (strcmp(command, "stats") == 0) {
            show_stats(&doc);
        } else if (strcmp(command, "help") == 0) {
            show_help();
        } else if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s. Type 'help'.\n", command);
        }
    }

    free_document(&doc);
    puts("Editor closed.");
    return 0;
}
