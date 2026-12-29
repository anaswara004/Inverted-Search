# Inverted Search in C

## 1. Project Overview

An **Inverted Index** is a data structure that maps each word to the files in which it appears. It is the basic idea behind how search engines find information quickly.

This project implements Inverted Search using C programming. It reads multiple text files, builds a word database, and shows which files contain a given word and how many times it appears in each.

The database is built using a hash table and linked lists. The project demonstrates the practical application of C programming concepts such as file handling, strings, pointers, structures, dynamic memory allocation, command-line arguments, and modular programming.

---

## 2. Objectives

- Understand the working principle of inverted indexing.
- Implement a hash table using arrays and linked lists.
- Count the occurrences of each word across multiple files.
- Search for words without reading the files again.
- Save the database to a file and load it later.
- Develop a modular C program using multiple source files and a header file.

---

## 3. Features

- **File Validation:** Rejects files that are missing, empty, duplicated, or not `.txt`.
- **Create Database:** Indexes the words from all valid input files.
- **Display Database:** Shows each word with its index, file count, file names, and word counts.
- **Search Word:** Lists the files containing a word and its count in each.
- **Update Database:** Loads a saved database and skips the files it already covers.
- **Save Database:** Writes the database to a `.txt` file.
- **Command-Line Arguments:** Accepts the input files when the program starts.
- **Modular Programming:** Separates each operation into its own source file.

---

## 4. Technologies and Concepts Used

| Technology / Concept | Application |
|---|---|
| C Programming | Core implementation |
| Hashing | Grouping words by their first character |
| Linked Lists | Storing words and file details |
| Structures | Defining the list nodes |
| Pointers | Linking and traversing nodes |
| Dynamic Memory Allocation | Creating nodes at run time |
| File Handling | Reading input files and saving the database |
| String Handling | Comparing and splitting strings |
| Command-Line Arguments | Accepting the input filenames |
| Makefile | Simplifying compilation |

---

## 5. Project Structure

```text
Inverted-Search/
│
├── main.c
│
├── validate.c
├── create.c
├── display.c
├── search.c
├── save.c
├── update.c
│
├── inv_search.h
├── Makefile
└── .gitignore
```

### File Descriptions

| File | Description |
|---|---|
| `main.c` | Validates the argument count and runs the menu. |
| `validate.c` | Checks the input files and builds the file list. |
| `create.c` | Reads the files and builds the database. |
| `display.c` | Displays the database. |
| `search.c` | Searches for a word. |
| `save.c` | Saves the database to a file. |
| `update.c` | Loads a saved database and updates the file list. |
| `inv_search.h` | Contains structure definitions, macros, and function prototypes. |
| `Makefile` | Contains the build instructions. |

---

## 6. Data Structure Used

The database is a hash table with **27 indexes**, selected by the first character of each word.

| Index | Words Starting With |
|---|---|
| 0 to 25 | `a` to `z` (upper or lower case) |
| 26 | Digits and symbols |

- **Main node:** Stores a word, its file count, and a link to its sub nodes.
- **Sub node:** Stores a filename and the word count in that file.
- **File node:** Stores the name of a validated input file.

```text
arr[7] -> [Hi | 2] --------------> [Hello | 1] -> NULL
             |                          |
             v                          v
        [f1.txt | 2]               [f1.txt | 1]
             |
             v
        [f2.txt | 1]
```

---

## 7. Working Principle

### Creating the Database

1. Read the filenames from the command line.
2. Validate each file and add it to the file list.
3. Read each file word by word.
4. Find the index using the first character of the word.
5. If the word is new, create a main node and a sub node.
6. If the word exists in the same file, increase its word count.
7. If the word exists but the file is new, add a sub node and increase the file count.

### Updating the Database

1. Read and check the saved database file.
2. Rebuild the main nodes and sub nodes from it.
3. Remove the files already in the database from the file list.
4. Choose **Create database** to index the remaining files.

---

## 8. Compilation

Clone the repository:

```bash
git clone https://github.com/anaswara004/Inverted-Search.git
cd Inverted-Search
```

Compile using the Makefile:

```bash
make
```

---

## 9. Execution

Pass your own non-empty `.txt` files as arguments. The repository does not include sample input files, so the names below are examples.

```bash
./a.out f1.txt f2.txt
```

### Menu

```text
1. Create database
2. Display
3. Search
4. Update
5. Save
6. Exit
```

**Note:** **Update** must be chosen before **Create database**, and it can be used only once per run.

---

## 10. Sample Execution

Create two input files:

```bash
printf 'Hi Hello Hi\n' > f1.txt
printf 'Hi welcome 34\n' > f2.txt
```

### Display Output

```text
Index      Word                 Filecount       Filename             Wordcount
--------------------------------------------------------------------------
7          Hi                   2               f1.txt               2
7          Hi                   2               f2.txt               1
7          Hello                1               f1.txt               1
22         welcome              1               f2.txt               1
26         34                   1               f2.txt               1
--------------------------------------------------------------------------
```

### Search Output

```text
Enter a word to search : Hi
Word Hi is present in 2 files.
f1.txt : 2
f2.txt : 1
```

### Saved Database Format

```text
#index;word;filecount;filename;wordcount;...;#
#7;Hi;2;f1.txt;2;f2.txt;1;#
```

---

## 11. Limitations

- Word search is case-sensitive.
- Punctuation is treated as part of a word.
- Words and filenames should be at most 29 characters.
- Update does not detect changes in files that are already in the database.
- Words containing `;` or `#` do not reload correctly.

---

## 12. Key Learning Outcomes

Through this project, I gained practical experience in:

- Understanding how inverted indexing works.
- Implementing hashing with linked lists.
- Managing memory dynamically.
- Reading, writing, and parsing files.
- Handling command-line arguments.
- Developing modular programs using header and source files.

---

## 13. Future Enhancements

- Support case-insensitive search.
- Ignore punctuation while indexing.
- Handle words of any length safely.
- Free all allocated memory before exit.

---

## 14. Author

**Anaswara Jathish**

- **GitHub:** [anaswara004](https://github.com/anaswara004)
- **Project:** [Inverted Search](https://github.com/anaswara004/Inverted-Search)

---
