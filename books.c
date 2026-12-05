#include "library.h"

int findBook(const Book *books, int count, int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if ((books + i)->bookId == id)
            return i;
    }

    return -1;
}

void addBook(void)
{
    int id;

    Book *temp;
    Book *book;

    id = readInt("Book ID: ", 1, 999999);

    if (findBook(books, bookCount, id) >= 0)
    {
        printf("Duplicate Book ID not allowed.\n");
        return;
    }

    temp = realloc(
        books,
        (bookCount + 1) * sizeof(Book)
    );

    if (temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    books = temp;

    book = &books[bookCount];

    book->bookId = id;

    readString(
        "Title: ",
        book->title,
        sizeof(book->title)
    );

    readString(
        "Author: ",
        book->author,
        sizeof(book->author)
    );

    readString(
        "Category: ",
        book->category,
        sizeof(book->category)
    );

    book->totalCopies =
        (unsigned)readInt(
            "Total copies: ",
            1,
            10000
        );

    book->availableCopies =
        book->totalCopies;

    book->borrowCount = 0;

    bookCount++;

    printf("Book added successfully.\n");
}

void displayBooks(void)
{
    int i;

    if (bookCount == 0)
    {
        printf("No books available.\n");
        return;
    }

    printLine('-', 100);

    printf("%-7s %-28s %-20s %-15s %-10s\n",
           "ID",
           "Title",
           "Author",
           "Category",
           "Available");

    printLine('-', 100);

    for (i = 0; i < bookCount; i++)
    {
        printf("%-7d %-28.28s %-20.20s %-15.15s %u/%u\n",
               books[i].bookId,
               books[i].title,
               books[i].author,
               books[i].category,
               books[i].availableCopies,
               books[i].totalCopies);
    }

    printLine('-', 100);
}
