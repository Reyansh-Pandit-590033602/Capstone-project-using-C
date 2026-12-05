#include "library.h"

Book *books = NULL;
Member *members = NULL;
IssueRecord *issues = NULL;

int bookCount = 0;
int memberCount = 0;
int issueCount = 0;

int main(void)
{
    int choice;

    loadRecords();

    do
    {
        printLine('=', 58);

        printf(" LIBRARY BOOK CIRCULATION MANAGEMENT SYSTEM\n");

        printLine('=', 58);

        printf("1. Add Book\n");
        printf("2. Register Member\n");
        printf("3. Display Books\n");
        printf("4. Search Book\n");
        printf("5. Issue Book\n");
        printf("6. Return Book\n");
        printf("7. Calculate Fine\n");
        printf("8. Display Issued Books\n");
        printf("9. Display Dashboard\n");
        printf("10. Save and Load Records\n");
        printf("11. Exit\n");

        choice = readInt("Enter choice: ", 1, 11);

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                registerMember();
                break;

            case 3:
                displayBooks();
                break;

            case 4:
            {
                int id;
                int index;

                id = readInt("Book ID: ", 1, 999999);

                index = findBook(books, bookCount, id);

                if (index >= 0)
                {
                    printf("\nBook Found\n");
                    printf("Title     : %s\n", books[index].title);
                    printf("Author    : %s\n", books[index].author);
                    printf("Category  : %s\n", books[index].category);
                    printf("Available : %u/%u\n",
                           books[index].availableCopies,
                           books[index].totalCopies);
                }
                else
                {
                    printf("Book not found.\n");
                }

                break;
            }

            case 5:
                issueBook();
                break;

            case 6:
                returnBook();
                break;

            case 7:
            {
                int days;

                days = readInt("Overdue days: ", 0, 3650);

                printf("Fine = Rs. %.2f\n",
                       calculateFine(days));

                break;
            }

            case 8:
                displayIssuedBooks();
                break;

            case 9:
                displayLibraryDashboard();
                break;

            case 10:
                saveRecords();
                loadRecords();

                printf("Records saved and reloaded successfully.\n");
                break;

            case 11:
                saveRecords();
                generateReport();
                break;
        }

    } while (choice != 11);

    freeMemory();

    return 0;
}
