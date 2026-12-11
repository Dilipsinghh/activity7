#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct LineNode {
    char *text;
    struct LineNode *next;
} LineNode;

typedef struct {
    LineNode *head;
    size_t line_count;
} Document;

static void clear_document(Document *document);
static char *read_input(const char *prompt);
static int parse_number(const char *input, long *number);
static int insert_line(Document *document, size_t position, const char *text);
static int delete_line(Document *document, size_t position);
static void display_document(const Document *document);
static int save_document(const Document *document, const char *filename);
static int load_document(Document *document, const char *filename);
static void search_document(const Document *document, const char *query);
static int replace_text(char **text, const char *search, const char *replacement,
                        size_t *replacements);
static void replace_document_text(Document *document);
static void show_statistics(const Document *document);
static void show_help(void);
static void show_menu(void);

static void clear_document(Document *document)
{
    LineNode *current = document->head;

    while (current != NULL) {
        LineNode *next = current->next;
        free(current->text);
        free(current);
        current = next;
    }

    document->head = NULL;
    document->line_count = 0;
}

static char *read_input(const char *prompt)
{
    size_t capacity = 64;
    size_t length = 0;
    char *buffer = malloc(capacity);
    int character;

    if (buffer == NULL) {
        fprintf(stderr, "Error: unable to allocate memory for input.\n");
        return NULL;
    }

    if (prompt != NULL) {
        fputs(prompt, stdout);
        fflush(stdout);
    }

    while ((character = getchar()) != '\n' && character != EOF) {
        if (length + 1 >= capacity) {
            size_t new_capacity;
            char *new_buffer;

            if (capacity > (size_t)-1 / 2) {
                free(buffer);
                fprintf(stderr, "Error: input is too long.\n");
                return NULL;
            }
            new_capacity = capacity * 2;
            new_buffer = realloc(buffer, new_capacity);
            if (new_buffer == NULL) {
                free(buffer);
                fprintf(stderr, "Error: unable to allocate memory for input.\n");
                return NULL;
            }
            buffer = new_buffer;
            capacity = new_capacity;
        }
        buffer[length++] = (char)character;
    }

    if (character == EOF && length == 0) {
        free(buffer);
        return NULL;
    }

    buffer[length] = '\0';
    return buffer;
}

static int parse_number(const char *input, long *number)
{
    char *end;
    long parsed;

    while (isspace((unsigned char)*input)) {
        input++;
    }
    if (*input == '\0') {
        return 0;
    }

    errno = 0;
    parsed = strtol(input, &end, 10);
    if (errno == ERANGE || end == input) {
        return 0;
    }
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }

    *number = parsed;
    return 1;
}

static int insert_line(Document *document, size_t position, const char *text)
{
    LineNode *node = malloc(sizeof(*node));
    LineNode **link;
    size_t text_length = strlen(text);

    if (node == NULL) {
        return 0;
    }
    node->text = malloc(text_length + 1);
    if (node->text == NULL) {
        free(node);
        return 0;
    }
    memcpy(node->text, text, text_length + 1);
    node->next = NULL;

    link = &document->head;
    while (position > 1) {
        link = &(*link)->next;
        position--;
    }
    node->next = *link;
    *link = node;
    document->line_count++;
    return 1;
}

static int delete_line(Document *document, size_t position)
{
    LineNode **link = &document->head;
    LineNode *removed;

    while (position > 1) {
        link = &(*link)->next;
        position--;
    }
    removed = *link;
    *link = removed->next;
    free(removed->text);
    free(removed);
    document->line_count--;
    return 1;
}

static void display_document(const Document *document)
{
    const LineNode *current = document->head;
    size_t line_number = 1;

    if (current == NULL) {
        puts("The document is empty.");
        return;
    }

    while (current != NULL) {
        printf("%zu: %s\n", line_number, current->text);
        current = current->next;
        line_number++;
    }
}

static int save_document(const Document *document, const char *filename)
{
    const LineNode *current = document->head;
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        perror("Error opening file for writing");
        return 0;
    }

    while (current != NULL) {
        if (fputs(current->text, file) == EOF || fputc('\n', file) == EOF) {
            perror("Error writing file");
            fclose(file);
            return 0;
        }
        current = current->next;
    }

    if (fclose(file) != 0) {
        perror("Error closing file");
        return 0;
    }
    printf("Document saved to \"%s\".\n", filename);
    return 1;
}

static int load_document(Document *document, const char *filename)
{
    Document loaded = {NULL, 0};
    FILE *file = fopen(filename, "r");
    size_t capacity = 64;
    size_t length = 0;
    char *line;
    int character;

    if (file == NULL) {
        perror("Error opening file for reading");
        return 0;
    }

    line = malloc(capacity);
    if (line == NULL) {
        fprintf(stderr, "Error: unable to allocate memory while loading.\n");
        fclose(file);
        return 0;
    }

    while ((character = fgetc(file)) != EOF) {
        if (character == '\n') {
            if (length > 0 && line[length - 1] == '\r') {
                length--;
            }
            line[length] = '\0';
            if (!insert_line(&loaded, loaded.line_count + 1, line)) {
                fprintf(stderr, "Error: unable to allocate memory while loading.\n");
                free(line);
                fclose(file);
                clear_document(&loaded);
                return 0;
            }
            length = 0;
            continue;
        }

        if (length + 1 >= capacity) {
            size_t new_capacity;
            char *new_line;

            if (capacity > (size_t)-1 / 2) {
                fprintf(stderr, "Error: a file line is too long.\n");
                free(line);
                fclose(file);
                clear_document(&loaded);
                return 0;
            }
            new_capacity = capacity * 2;
            new_line = realloc(line, new_capacity);
            if (new_line == NULL) {
                fprintf(stderr, "Error: unable to allocate memory while loading.\n");
                free(line);
                fclose(file);
                clear_document(&loaded);
                return 0;
            }
            line = new_line;
            capacity = new_capacity;
        }
        line[length++] = (char)character;
    }

    if (ferror(file)) {
        perror("Error reading file");
        free(line);
        fclose(file);
        clear_document(&loaded);
        return 0;
    }
    if (length > 0) {
        if (line[length - 1] == '\r') {
            length--;
        }
        line[length] = '\0';
        if (!insert_line(&loaded, loaded.line_count + 1, line)) {
            fprintf(stderr, "Error: unable to allocate memory while loading.\n");
            free(line);
            fclose(file);
            clear_document(&loaded);
            return 0;
        }
    }
    free(line);

    if (fclose(file) != 0) {
        perror("Error closing file after reading");
        clear_document(&loaded);
        return 0;
    }

    clear_document(document);
    *document = loaded;
    printf("Loaded %zu line(s) from \"%s\".\n", document->line_count, filename);
    return 1;
}

static void search_document(const Document *document, const char *query)
{
    const LineNode *current = document->head;
    size_t line_number = 1;
    size_t matches = 0;

    if (*query == '\0') {
        puts("Search text cannot be empty.");
        return;
    }
    while (current != NULL) {
        if (strstr(current->text, query) != NULL) {
            printf("Match on line %zu: %s\n", line_number, current->text);
            matches++;
        }
        current = current->next;
        line_number++;
    }
    if (matches == 0) {
        printf("No matches found for \"%s\".\n", query);
    }
}

static int replace_text(char **text, const char *search, const char *replacement,
                        size_t *replacements)
{
    const size_t search_length = strlen(search);
    const size_t replacement_length = strlen(replacement);
    const char *cursor = *text;
    size_t count = 0;
    size_t output_length;
    size_t old_length = strlen(*text);
    char *output;
    char *write_cursor;

    while ((cursor = strstr(cursor, search)) != NULL) {
        count++;
        cursor += search_length;
    }
    *replacements = count;
    if (count == 0) {
        return 1;
    }

    if (replacement_length >= search_length) {
        size_t growth = replacement_length - search_length;
        if (growth != 0 && count > ((size_t)-1 - old_length) / growth) {
            return 0;
        }
        output_length = old_length + count * growth;
    } else {
        output_length = old_length - count * (search_length - replacement_length);
    }
    if (output_length == (size_t)-1) {
        return 0;
    }

    output = malloc(output_length + 1);
    if (output == NULL) {
        return 0;
    }

    cursor = *text;
    write_cursor = output;
    while (*cursor != '\0') {
        const char *match = strstr(cursor, search);
        if (match == NULL) {
            size_t remaining = strlen(cursor);
            memcpy(write_cursor, cursor, remaining);
            write_cursor += remaining;
            break;
        }
        {
            size_t prefix_length = (size_t)(match - cursor);
            memcpy(write_cursor, cursor, prefix_length);
            write_cursor += prefix_length;
            memcpy(write_cursor, replacement, replacement_length);
            write_cursor += replacement_length;
            cursor = match + search_length;
        }
    }
    *write_cursor = '\0';
    free(*text);
    *text = output;
    return 1;
}

static void replace_document_text(Document *document)
{
    char *search = read_input("Text to find: ");
    char *replacement;
    char *scope_input;
    long scope;
    long requested_line = 0;
    size_t total_replacements = 0;
    size_t line_number = 1;
    LineNode *current;

    if (search == NULL) {
        return;
    }
    if (*search == '\0') {
        puts("Search text cannot be empty.");
        free(search);
        return;
    }
    replacement = read_input("Replace with: ");
    if (replacement == NULL) {
        free(search);
        return;
    }
    scope_input = read_input("Replace in (1) one line or (2) whole document: ");
    if (scope_input == NULL) {
        free(search);
        free(replacement);
        return;
    }
    if (!parse_number(scope_input, &scope) || (scope != 1 && scope != 2)) {
        puts("Invalid choice. Enter 1 or 2.");
        free(search);
        free(replacement);
        free(scope_input);
        return;
    }
    free(scope_input);

    if (scope == 1) {
        char *line_input = read_input("Line number: ");
        if (line_input == NULL) {
            free(search);
            free(replacement);
            return;
        }
        if (!parse_number(line_input, &requested_line) || requested_line < 1 ||
            (unsigned long)requested_line > document->line_count) {
            puts("Invalid line number.");
            free(search);
            free(replacement);
            free(line_input);
            return;
        }
        free(line_input);
    }

    current = document->head;
    while (current != NULL) {
        if (scope == 2 || (long)line_number == requested_line) {
            size_t replaced_on_line = 0;
            if (!replace_text(&current->text, search, replacement, &replaced_on_line)) {
                fprintf(stderr, "Error: unable to allocate memory for replacement.\n");
                free(search);
                free(replacement);
                return;
            }
            total_replacements += replaced_on_line;
        }
        current = current->next;
        line_number++;
    }

    printf("Replaced %zu occurrence(s).\n", total_replacements);
    free(search);
    free(replacement);
}

static void show_statistics(const Document *document)
{
    const LineNode *current = document->head;
    size_t words = 0;

    while (current != NULL) {
        const unsigned char *character = (const unsigned char *)current->text;
        int in_word = 0;
        while (*character != '\0') {
            if (isspace(*character)) {
                in_word = 0;
            } else if (!in_word) {
                words++;
                in_word = 1;
            }
            character++;
        }
        current = current->next;
    }
    printf("Lines: %zu\nWords: %zu\n", document->line_count, words);
}

static void show_help(void)
{
    puts("\nMenu guide:");
    puts("1. Insert Line - choose a position from 1 through line count + 1 and enter text.");
    puts("2. Delete Line - enter the 1-based line number to remove.");
    puts("3. Display Document - show every line with its 1-based line number.");
    puts("4. Save Document - enter a filename such as notes.txt to save the document.");
    puts("5. Load Document - enter an existing text filename; it replaces the current document.");
    puts("6. Search Text - enter a word or phrase; every matching line is shown.");
    puts("7. Find and Replace - choose one line or the entire document, then provide the old and new text.");
    puts("8. Document Statistics - show total lines and whitespace-separated words.");
    puts("9. Help - show this guide.");
    puts("10. Exit - free document memory and quit.");
}

static void show_menu(void)
{
    puts("\n===== SIMPLE LINE EDITOR =====");
    puts("1. Insert Line");
    puts("2. Delete Line");
    puts("3. Display Document");
    puts("4. Save Document");
    puts("5. Load Document");
    puts("6. Search Text");
    puts("7. Find and Replace");
    puts("8. Document Statistics");
    puts("9. Help");
    puts("10. Exit");
}

int main(void)
{
    Document document = {NULL, 0};
    int running = 1;

    while (running) {
        char *choice_input;
        long choice;

        show_menu();
        choice_input = read_input("Choose an option: ");
        if (choice_input == NULL) {
            putchar('\n');
            break;
        }
        if (!parse_number(choice_input, &choice)) {
            puts("Invalid input. Enter a menu number from 1 to 10.");
            free(choice_input);
            continue;
        }
        free(choice_input);

        switch (choice) {
        case 1: {
            char *position_input = read_input("Insert at line number: ");
            char *text;
            long position;

            if (position_input == NULL) {
                break;
            }
            if (!parse_number(position_input, &position) || position < 1 ||
                (unsigned long)position > document.line_count + 1) {
                printf("Invalid line number. Enter a number from 1 to %zu.\n",
                       document.line_count + 1);
                free(position_input);
                break;
            }
            free(position_input);
            text = read_input("Text: ");
            if (text == NULL) {
                break;
            }
            if (!insert_line(&document, (size_t)position, text)) {
                fprintf(stderr, "Error: unable to allocate memory for the new line.\n");
            } else {
                puts("Line inserted.");
            }
            free(text);
            break;
        }
        case 2: {
            char *position_input = read_input("Delete line number: ");
            long position;

            if (position_input == NULL) {
                break;
            }
            if (!parse_number(position_input, &position) || position < 1 ||
                (unsigned long)position > document.line_count) {
                printf("Invalid line number. The document has %zu line(s).\n",
                       document.line_count);
            } else {
                delete_line(&document, (size_t)position);
                puts("Line deleted.");
            }
            free(position_input);
            break;
        }
        case 3:
            display_document(&document);
            break;
        case 4:
        case 5: {
            char *filename = read_input("Filename: ");
            if (filename == NULL) {
                break;
            }
            if (*filename == '\0') {
                puts("Filename cannot be empty.");
            } else if (choice == 4) {
                save_document(&document, filename);
            } else {
                load_document(&document, filename);
            }
            free(filename);
            break;
        }
        case 6: {
            char *query = read_input("Search for: ");
            if (query != NULL) {
                search_document(&document, query);
                free(query);
            }
            break;
        }
        case 7:
            replace_document_text(&document);
            break;
        case 8:
            show_statistics(&document);
            break;
        case 9:
            show_help();
            break;
        case 10:
            running = 0;
            break;
        default:
            puts("Invalid choice. Enter a menu number from 1 to 10.");
            break;
        }
    }

    clear_document(&document);
    puts("Goodbye.");
    return 0;
}
