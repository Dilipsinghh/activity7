# Simple Line Editor - Help

The editor uses a numbered menu. Enter the number of the operation you want, then follow the prompts. Line numbers start at 1.

## 1. Insert Line

- **Command:** Choose `1`, enter the insertion line number, then enter the text.
- **Purpose:** Inserts text before the current line at that position. Use `1` for the beginning and `line count + 1` for the end.
- **Example:** In a three-line document, entering position `2` and text `A new sentence` places that sentence between lines 1 and 2.

## 2. Delete Line

- **Command:** Choose `2` and enter the line number to remove.
- **Purpose:** Removes the selected line and closes the gap in the numbering. Invalid numbers (including any number in an empty document) are rejected.
- **Example:** Enter `1` to remove the first line.

## 3. Display Document

- **Command:** Choose `3`.
- **Purpose:** Displays all lines with their current line numbers. An empty document is identified explicitly.
- **Example:**

  ```text
  1: First line
  2: Second line
  ```

## 4. Save Document

- **Command:** Choose `4`, then enter a filename.
- **Purpose:** Writes all document lines to a text file, one line per row.
- **Example:** Enter `notes.txt` to save to `notes.txt` in the program's current working directory.

## 5. Load Document

- **Command:** Choose `5`, then enter an existing filename.
- **Purpose:** Loads a text file into the editor, replacing the current document only if the file is read successfully.
- **Example:** Enter `sample.txt` to load the included sample file.

## 6. Search Text

- **Command:** Choose `6`, then enter a word or phrase.
- **Purpose:** Finds case-sensitive occurrences and displays every matching line number and line.
- **Example:** Searching for `linked list` displays each line containing that phrase.

## 7. Find and Replace

- **Command:** Choose `7`, enter the text to find and its replacement, then choose `1` for a single line or `2` for the whole document. For a single line, enter its line number.
- **Purpose:** Replaces every non-overlapping occurrence on the selected line or across the document. The search text cannot be empty.
- **Example:** Find `old`, replace with `new`, and choose `2` to replace it throughout the document.

## 8. Document Statistics

- **Command:** Choose `8`.
- **Purpose:** Displays the total number of lines and words. Words are separated by whitespace.
- **Example:**

  ```text
  Lines: 2
  Words: 5
  ```

## 9. Help

- **Command:** Choose `9`.
- **Purpose:** Displays this menu guide in the terminal.
- **Example:** Enter `9` at the main menu.

## 10. Exit

- **Command:** Choose `10`.
- **Purpose:** Exits the editor after freeing all document memory.
- **Example:** Enter `10` at the main menu.
