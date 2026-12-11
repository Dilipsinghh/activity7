# Simple Line Editor in C

A command-line text editor for creating and editing a document one line at a time. Lines are stored in a dynamically allocated singly linked list and can be inserted, deleted, searched, replaced, saved, and loaded.

## Project Objective

Build a modular C program that demonstrates linked-list operations, dynamic memory management, file handling, and input validation through a simple terminal menu.

## Technologies

- C (ISO C11)
- GCC
- Visual Studio Code terminal
- Standard C library only

## Data Structure

Each `LineNode` contains a dynamically allocated string holding one line and a pointer to the next node. The `Document` stores the head pointer and the current line count. Lines use 1-based positions for user operations.

## Features

- Insert a line at the beginning, middle, or end.
- Delete a valid line and report invalid line numbers.
- Display the document, including a clear empty-document message.
- Save to and load from text files.
- Search case-sensitively for a word or phrase.
- Replace text on one line or throughout the document.
- Count lines and whitespace-separated words.
- Validate menu and line-number input; free document memory on exit.

## Project Structure

```text
Activity-7-Line-Editor/
├── .gitignore
├── HELP.md
├── README.md
├── main.c
└── sample.txt
```

## Compile

Open the project folder in VS Code. In the integrated terminal, move into this folder if needed, then run:

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c -o line_editor
```

## Run

On macOS or Linux:

```sh
./line_editor
```

On Windows with GCC:

```powershell
.\line_editor.exe
```

Use menu option `5` and enter `sample.txt` to load the example document. Files are read from and written to the program's current working directory.

## Sample Output

```text
===== SIMPLE LINE EDITOR =====
1. Insert Line
2. Delete Line
3. Display Document
4. Save Document
5. Load Document
6. Search Text
7. Find and Replace
8. Document Statistics
9. Help
10. Exit
Choose an option: 3
1: Welcome to the simple line editor.
2: Lines are stored in a singly linked list.
```

## Team Members

- [Team member 1 name]
- [Team member 2 name]
- [Team member 3 name]
