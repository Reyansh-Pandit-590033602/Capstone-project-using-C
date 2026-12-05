# Library Book Circulation Management System

> **HDOC Day-95 Capstone Project (C Programming)**

---

## 1. Project Title and Problem Statement

**Project Title:** Library Book Circulation Management System

**Problem Statement:**  
Manual library circulation frequently leads to duplicate book or member IDs, inaccurate available-copy counts, books being issued to unregistered borrowers, missed duplicate active issues, errors in overdue fine calculations, and a lack of real-time operational visibility.

This project solves these problems through a **modular, menu-driven C console application** that manages book catalogues, student and external member registrations, validated issue/return transactions, automated overdue fine calculation (`Rs. 2.00/day`), persistent binary file storage, console dashboard analytics, and text report generation—without any external database or third-party dependencies.

---

## 2. Team Details

- **Team Name:** Good Boys
- **Batch No.:** Batch 16
- **Team Members:**
  1. **Reyansh Pandit** — `library.h`, `main.c`, `books.c` (Menu, core data types, book management)
  2. **Ranveer Jat** — `members.c`, `circulation.c`, `fine.c` (Member registration, issue/return validation, fine calculation)
  3. **Aryan Mehandiratta** — `dashboard.c`, `file_handler.c`, `utilities.c` (Dashboard analytics, file persistence, input validation & memory management)

---

## 3. Objectives and Features

### Objectives
- Maintain dynamic, in-memory book, member, and issue-record collections.
- Enforce strict referential and business validation (unique IDs, valid registered members, available stock checks, no duplicate active issues).
- Automate return processing, stock restoration, and overdue fine computation.
- Persist records reliably across restarts using binary file handling (`books.txt`, `members.txt`, `issues.txt`).
- Provide a real-time console dashboard and export a human-readable `library_report.txt`.
- Demonstrate core C programming concepts using clean modular architecture.

### Key Features
- **Book Management:** Add books with unique IDs (`1–999999`), title, author, category, and copy counts; display formatted catalogue table; search books by ID.
- **Member Management:** Register **Student** or **External** members using an `enum` (`MemberType`) and `union` (`MemberReference`).
- **Circulation Control:** Issue books with full validation (book exists, member exists, `availableCopies > 0`, no duplicate active issue for same book & member); return books with overdue-day input and automatic stock restoration.
- **Fine Calculation:** Computes `Fine = overdueDays × Rs. 2.00` via a `static const` fine rate (`0` for non-overdue returns).
- **Issued Books View:** Lists all currently unreturned books with live calculated fines.
- **Library Dashboard:** Displays total titles, total/available/issued copies, registered members, overdue book count, pending fines, and most-borrowed category.
- **Persistence & Reporting:** Saves/reloads records safely (gracefully handling missing files on first launch) and exports `library_report.txt` on exit.

---

## 4. Algorithm, Pseudocode, and Flowchart

### System Flowchart

```mermaid
flowchart TD
    A([Start Program]) --> B[loadRecords from books.txt, members.txt, issues.txt]
    B --> C[Display Main Menu Options 1 to 11]
    C --> D["choice = readInt(1..11)"]
    D --> E{Switch choice}
    E -->|1| F[addBook: validate unique ID, realloc, read details]
    E -->|2| G[registerMember: validate unique ID, union ref]
    E -->|3| H[displayBooks: print formatted catalogue]
    E -->|4| I[findBook: search by Book ID]
    E -->|5| J[issueBook: validate book, member, stock, duplicate]
    E -->|6| K[returnBook: find active issue, calc fine, restore copy]
    E -->|7| L[calculateFine: overdueDays * 2.00]
    E -->|8| M[displayIssuedBooks: list unreturned records]
    E -->|9| N[displayLibraryDashboard: aggregate stats]
    E -->|10| O[saveRecords and loadRecords]
    E -->|11| P[saveRecords, generateReport, freeMemory]
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    P --> Q([Exit])
```

### Pseudocode — Core Workflows

#### Main Control Loop (`main.c`)
```text
BEGIN
    loadRecords()
    DO
        Print Main Menu (1..11)
        choice <- readInt("Enter choice: ", 1, 11)
        SWITCH (choice)
            CASE 1: addBook()
            CASE 2: registerMember()
            CASE 3: displayBooks()
            CASE 4: id <- readInt(...); index <- findBook(books, bookCount, id); display result
            CASE 5: issueBook()
            CASE 6: returnBook()
            CASE 7: days <- readInt(...); print calculateFine(days)
            CASE 8: displayIssuedBooks()
            CASE 9: displayLibraryDashboard()
            CASE 10: saveRecords(); loadRecords()
            CASE 11: saveRecords(); generateReport()
        END SWITCH
    WHILE (choice != 11)
    freeMemory()
END
```

#### Issue Book (`circulation.c`)
```text
PROCEDURE issueBook()
    bookId <- readInt("Book ID: ", 1, 999999)
    memberId <- readInt("Member ID: ", 1, 999999)
    bookIndex <- findBook(books, bookCount, bookId)
    IF bookIndex < 0 THEN PRINT "Book does not exist." ; RETURN
    IF findMember(members, memberCount, memberId) < 0 THEN PRINT "Member does not exist." ; RETURN
    IF books[bookIndex].availableCopies == 0 THEN PRINT "Book unavailable: all copies issued." ; RETURN
    FOR each record in issues DO
        IF record matches (bookId, memberId) AND NOT record.returned THEN
            PRINT "This member already has this book." ; RETURN
        END IF
    END FOR
    Resize issues array using realloc()
    Append IssueRecord(bookId, memberId, overdueDays=0, returned=0, fine=0)
    books[bookIndex].availableCopies--
    books[bookIndex].borrowCount++
    PRINT "Book issued successfully."
END PROCEDURE
```

#### Return Book (`circulation.c`)
```text
PROCEDURE returnBook()
    bookId <- readInt("Book ID: ", 1, 999999)
    memberId <- readInt("Member ID: ", 1, 999999)
    Locate active issue record where !returned
    IF not found THEN PRINT "Active issue record not found." ; RETURN
    overdueDays <- readInt("Overdue days (0 if on time): ", 0, 3650)
    issue.overdueDays <- overdueDays
    issue.fine <- calculateFine(overdueDays)   // overdueDays * 2.00
    issue.returned <- 1
    Restore 1 copy to books[bookIndex].availableCopies
    PRINT "Returned. Fine: Rs. <fine>"
END PROCEDURE
```

---

## 5. C Programming Concepts Used

| Concept | Usage in Project |
| :--- | :--- |
| **Structures (`struct`)** | `Book`, `Member`, and `IssueRecord` in `library.h` |
| **Unions (`union`)** | `MemberReference` stores either `studentId` or `externalMemberId` depending on `memberType` |
| **Enumerations (`enum`)** | `MemberType` (`STUDENT = 1`, `EXTERNAL = 2`) and `BookStatus` (`BOOK_AVAILABLE = 1`, `BOOK_UNAVAILABLE = 0`) |
| **Pointers & Pointer Arithmetic** | Dynamic record arrays and `(books + i)->bookId` traversal in `findBook()` |
| **Dynamic Memory Allocation** | `realloc()` to grow arrays on insertion, `calloc()` on file load, `free()` in `freeMemory()` |
| **Storage Classes & Qualifiers** | `extern` globals across modules, `static` internal file helpers (`saveOne`, `loadOne`), `static const` fine rate, `const` read-only parameters |
| **Unsigned Data Types** | `unsigned` for `totalCopies`, `availableCopies`, and `borrowCount` |
| **Modular Programming** | Separate `.c` files per domain sharing declarations via `library.h` include-guard header |
| **File Handling** | Binary persistence (`fopen`, `fwrite`, `fread`, `fclose`) and formatted report export (`fprintf`) |
| **Input Validation** | `fgets()` + `sscanf()` integer range validation (`readInt`) and non-empty string validation (`readString`) |

### Project File Index

- `library.h` — Shared structures, enums, union, `extern` declarations, and function prototypes
- `main.c` — Entry point, global arrays, and menu-driven control loop
- `books.c` — `addBook()`, `displayBooks()`, `findBook()`
- `members.c` — `registerMember()`, `findMember()`
- `circulation.c` — `issueBook()`, `returnBook()`, `displayIssuedBooks()`
- `fine.c` — `calculateFine()`
- `dashboard.c` — `displayLibraryDashboard()`
- `file_handler.c` — `saveRecords()`, `loadRecords()`, `generateReport()`, `saveOne()`, `loadOne()`
- `utilities.c` — `readInt()`, `readString()`, `printLine()`, `freeMemory()`

---

## 6. Instructions to Compile and Execute

Ensure all 9 source files (`.c` and `library.h`) are in the project root directory.

### Windows (MinGW / GCC)
```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c books.c members.c circulation.c fine.c dashboard.c file_handler.c utilities.c -o library.exe
.\library.exe
```

### Linux / macOS (GCC)
```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c books.c members.c circulation.c fine.c dashboard.c file_handler.c utilities.c -o library
./library
```

*Verified clean compilation with GCC 16.1.0 (`-std=c11 -Wall -Wextra -pedantic`) with zero warnings and zero errors.*

---

## 7. Sample Test Cases with Expected and Actual Outputs

All test cases below were executed against the compiled `library.exe` binary.

| # | Test Scenario | Input Summary | Expected Output | Actual Observed Output | Status |
|---|---|---|---|---|---|
| 1 | Missing save files on startup | Launch with no `.txt` files | Program starts cleanly with empty arrays | Menu loads cleanly; `Book titles: 0` | PASS |
| 2 | Empty book list display | Choice `3` before adding books | Safe empty-list message | `No books available.` | PASS |
| 3 | Invalid menu choice | Choice `99` | Reject and re-prompt `1` to `11` | `Invalid input. Enter 1 to 11.` | PASS |
| 4 | Add valid book | ID `101`, `The C Programming Language`, `Dennis Ritchie`, `Programming`, copies `2` | Book stored; `available = 2/2` | `Book added successfully.` | PASS |
| 5 | Duplicate Book ID | Choice `1`, ID `101` again | Reject duplicate ID | `Duplicate Book ID not allowed.` | PASS |
| 6 | Search valid Book ID | Choice `4`, ID `101` | Display matching book details | `Book Found` + Title, Author, Category, `Available : 2/2` | PASS |
| 7 | Search invalid Book ID | Choice `4`, ID `999` | Not-found message | `Book not found.` | PASS |
| 8 | Register Student & External members | ID `501` (`Reyansh Pandit`, Student `590336`), ID `503` (`Aryan Mehandiratta`, External `800101`) | Members stored with union ref | `Member registered successfully.` | PASS |
| 9 | Duplicate Member ID | Choice `2`, ID `501` again | Reject duplicate Member ID | `Duplicate Member ID not allowed.` | PASS |
| 10 | Issue available book | Book `101` to Member `501` | Issue created; available drops `2 -> 1` | `Book issued successfully.` | PASS |
| 11 | Duplicate active issue | Book `101` to Member `501` again | Reject duplicate active issue | `This member already has this book.` | PASS |
| 12 | Issue to invalid member | Book `101` to Member `999` | Reject unregistered member | `Member does not exist.` | PASS |
| 13 | Issue unavailable book | Book `102` (1 copy, already issued) to Member `503` | Reject unavailable book | `Book unavailable: all copies issued.` | PASS |
| 14 | Return on time (0 overdue days) | Book `101`, Member `501`, `0` days | Fine `Rs. 0.00`; copy restored | `Returned. Fine: Rs. 0.00` | PASS |
| 15 | Return 5 days overdue | Book `102`, Member `502`, `5` days | Fine `Rs. 10.00`; copy restored | `Returned. Fine: Rs. 10.00` | PASS |
| 16 | Standalone fine calculation | Choice `7`, `7` overdue days | Fine `Rs. 14.00` | `Fine = Rs. 14.00` | PASS |
| 17 | Dashboard accuracy | Choice `9` | Accurate totals & top category | `Book titles: 3`, `Total copies: 6`, `Available copies: 5`, `Issued copies: 1`, `Registered members: 3`, `Most-borrowed category: Programming` | PASS |
| 18 | Save, reload & restart persistence | Choice `10`, exit (`11`), relaunch | All records restored; `library_report.txt` written | `Records saved and reloaded successfully.` + all 3 books & active issue `103` intact on restart | PASS |

### Sample Generated Dashboard Output
```text
=======================================================
                 LIBRARY DASHBOARD
=======================================================
Book titles              : 3
Total copies             : 6
Available copies         : 5
Issued copies            : 1
Registered members       : 3
Overdue books            : 0
Pending fines            : Rs. 0.00
Most-borrowed category   : Programming
=======================================================
```

### Sample Generated `library_report.txt`
```text
LIBRARY REPORT
Book titles: 3
Members: 3
Issue records: 3

101 | The C Programming Language | Dennis Ritchie | Programming | 2/2 available | borrowed 1 times
102 | Data Structures in C | Reema Thareja | Algorithms | 1/1 available | borrowed 1 times
103 | Operating System Concepts | Silberschatz | Systems | 2/3 available | borrowed 1 times
```

---

## 8. Screenshots & Submission Deliverables

- **Combined Source Code PDF:** [`GoodBoys.pdf`](./GoodBoys.pdf)
- **Project Presentation:** [`GoodBoys.pptx`](./GoodBoys.pptx)
- **Supporting Project Report:** [`docs/Library_Book_Circulation_Project_Report.pdf`](./docs/Library_Book_Circulation_Project_Report.pdf)
- **Sample Output Report:** [`docs/sample_library_report.txt`](./docs/sample_library_report.txt)
- **Execution Screenshots:**
  - [`screenshots/01_compile_and_menu.png`](./screenshots/01_compile_and_menu.png)
  - [`screenshots/02_books_and_members.png`](./screenshots/02_books_and_members.png)
  - [`screenshots/03_issue_return_and_fine.png`](./screenshots/03_issue_return_and_fine.png)
  - [`screenshots/04_dashboard_persistence_report.png`](./screenshots/04_dashboard_persistence_report.png)

![GCC Build & Main Menu](screenshots/01_compile_and_menu.png)
![Issue, Return & Fine Calculation](screenshots/03_issue_return_and_fine.png)
![Dashboard & Report](screenshots/04_dashboard_persistence_report.png)

---

## 9. Conclusion

The **Library Book Circulation Management System** demonstrates how structured C programming—combining modular files, pointers, dynamic memory management (`realloc`/`calloc`/`free`), `struct`/`union`/`enum` modeling, input validation, and binary/text file I/O—can automate core library operations cleanly and reliably offline.
