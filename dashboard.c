#include "library.h"

void displayLibraryDashboard(void)
{
    unsigned totalCopies = 0;
    unsigned availableCopies = 0;

    int issuedCopies = 0;
    int overdueBooks = 0;

    float pendingFines = 0;

    char topCategory[30] = "N/A";

    unsigned highestBorrowCount = 0;

    int i;
    int j;

    for (i = 0; i < bookCount; i++)
    {
        unsigned categoryCount = 0;

        totalCopies +=
            books[i].totalCopies;

        availableCopies +=
            books[i].availableCopies;

        for (j = 0; j < bookCount; j++)
        {
            if (strcmp(
                    books[i].category,
                    books[j].category) == 0)
            {
                categoryCount +=
                    books[j].borrowCount;
            }
        }

        if (categoryCount >
            highestBorrowCount)
        {
            highestBorrowCount =
                categoryCount;

            strncpy(
                topCategory,
                books[i].category,
                sizeof(topCategory) - 1
            );

            topCategory[
                sizeof(topCategory) - 1
            ] = '\0';
        }
    }

    for (i = 0; i < issueCount; i++)
    {
        if (!issues[i].returned)
        {
            issuedCopies++;

            if (issues[i].overdueDays > 0)
                overdueBooks++;

            pendingFines +=
                calculateFine(
                    issues[i].overdueDays
                );
        }
    }

    printLine('=', 55);

    printf("                 LIBRARY DASHBOARD\n");

    printLine('=', 55);

    printf(
        "Book titles              : %d\n",
        bookCount
    );

    printf(
        "Total copies             : %u\n",
        totalCopies
    );

    printf(
        "Available copies         : %u\n",
        availableCopies
    );

    printf(
        "Issued copies            : %d\n",
        issuedCopies
    );

    printf(
        "Registered members       : %d\n",
        memberCount
    );

    printf(
        "Overdue books            : %d\n",
        overdueBooks
    );

    printf(
        "Pending fines            : Rs. %.2f\n",
        pendingFines
    );

    printf(
        "Most-borrowed category   : %s\n",
        topCategory
    );

    printLine('=', 55);
}
