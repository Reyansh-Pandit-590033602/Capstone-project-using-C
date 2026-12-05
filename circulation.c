#include "library.h"

void issueBook(void)
{
    int bookId;
    int memberId;
    int bookIndex;
    int i;

    IssueRecord *temp;

    bookId =
        readInt("Book ID: ", 1, 999999);

    memberId =
        readInt("Member ID: ", 1, 999999);

    bookIndex =
        findBook(books, bookCount, bookId);

    if (bookIndex < 0)
    {
        printf("Book does not exist.\n");
        return;
    }

    if (findMember(
            members,
            memberCount,
            memberId) < 0)
    {
        printf("Member does not exist.\n");
        return;
    }

    if (books[bookIndex].availableCopies == 0)
    {
        printf("Book unavailable: all copies issued.\n");
        return;
    }

    for (i = 0; i < issueCount; i++)
    {
        if (issues[i].bookId == bookId &&
            issues[i].memberId == memberId &&
            !issues[i].returned)
        {
            printf("This member already has this book.\n");
            return;
        }
    }

    temp = realloc(
        issues,
        (issueCount + 1) * sizeof(IssueRecord)
    );

    if (temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    issues = temp;

    issues[issueCount].bookId = bookId;
    issues[issueCount].memberId = memberId;
    issues[issueCount].overdueDays = 0;
    issues[issueCount].returned = 0;
    issues[issueCount].fine = 0;

    issueCount++;

    books[bookIndex].availableCopies--;

    books[bookIndex].borrowCount++;

    printf("Book issued successfully.\n");
}

void returnBook(void)
{
    int bookId;
    int memberId;
    int issueIndex = -1;
    int bookIndex;
    int overdueDays;
    int i;

    bookId =
        readInt("Book ID: ", 1, 999999);

    memberId =
        readInt("Member ID: ", 1, 999999);

    for (i = 0; i < issueCount; i++)
    {
        if (issues[i].bookId == bookId &&
            issues[i].memberId == memberId &&
            !issues[i].returned)
        {
            issueIndex = i;
            break;
        }
    }

    if (issueIndex < 0)
    {
        printf("Active issue record not found.\n");
        return;
    }

    overdueDays =
        readInt(
            "Overdue days (0 if on time): ",
            0,
            3650
        );

    issues[issueIndex].overdueDays =
        overdueDays;

    issues[issueIndex].fine =
        calculateFine(overdueDays);

    issues[issueIndex].returned = 1;

    bookIndex =
        findBook(
            books,
            bookCount,
            bookId
        );

    if (bookIndex >= 0 &&
        books[bookIndex].availableCopies <
        books[bookIndex].totalCopies)
    {
        books[bookIndex].availableCopies++;
    }

    printf(
        "Returned. Fine: Rs. %.2f\n",
        issues[issueIndex].fine
    );
}

void displayIssuedBooks(void)
{
    int i;
    int found = 0;

    printf(
        "%-8s %-10s %-12s %-10s\n",
        "Book",
        "Member",
        "OverdueDays",
        "Fine"
    );

    for (i = 0; i < issueCount; i++)
    {
        if (!issues[i].returned)
        {
            printf(
                "%-8d %-10d %-12d Rs. %-7.2f\n",
                issues[i].bookId,
                issues[i].memberId,
                issues[i].overdueDays,
                calculateFine(
                    issues[i].overdueDays
                )
            );

            found = 1;
        }
    }

    if (!found)
    {
        printf("No books currently issued.\n");
    }
}
