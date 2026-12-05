#include "library.h"

static void saveOne(
    const char *filename,
    const void *data,
    size_t size,
    int count
)
{
    FILE *file;

    file = fopen(filename, "wb");

    if (file == NULL)
    {
        printf(
            "Cannot open %s for writing.\n",
            filename
        );

        return;
    }

    fwrite(
        &count,
        sizeof(count),
        1,
        file
    );

    if (count > 0)
    {
        fwrite(
            data,
            size,
            count,
            file
        );
    }

    fclose(file);
}

static void *loadOne(
    const char *filename,
    size_t size,
    int *count
)
{
    FILE *file;
    void *data;

    file = fopen(filename, "rb");

    if (file == NULL)
    {
        *count = 0;
        return NULL;
    }

    if (fread(
            count,
            sizeof(*count),
            1,
            file) != 1 ||
        *count < 0)
    {
        fclose(file);

        *count = 0;

        return NULL;
    }

    if (*count > 0)
        data = calloc(*count, size);
    else
        data = NULL;

    if (*count > 0)
    {
        if (data == NULL ||
            fread(
                data,
                size,
                *count,
                file
            ) != (size_t)*count)
        {
            free(data);

            data = NULL;

            *count = 0;
        }
    }

    fclose(file);

    return data;
}

void saveRecords(void)
{
    saveOne(
        "books.txt",
        books,
        sizeof(Book),
        bookCount
    );

    saveOne(
        "members.txt",
        members,
        sizeof(Member),
        memberCount
    );

    saveOne(
        "issues.txt",
        issues,
        sizeof(IssueRecord),
        issueCount
    );
}

void loadRecords(void)
{
    freeMemory();

    books = loadOne(
        "books.txt",
        sizeof(Book),
        &bookCount
    );

    members = loadOne(
        "members.txt",
        sizeof(Member),
        &memberCount
    );

    issues = loadOne(
        "issues.txt",
        sizeof(IssueRecord),
        &issueCount
    );
}

void generateReport(void)
{
    FILE *file;
    int i;

    file = fopen(
        "library_report.txt",
        "w"
    );

    if (file == NULL)
        return;

    fprintf(
        file,
        "LIBRARY REPORT\n"
    );

    fprintf(
        file,
        "Book titles: %d\n",
        bookCount
    );

    fprintf(
        file,
        "Members: %d\n",
        memberCount
    );

    fprintf(
        file,
        "Issue records: %d\n\n",
        issueCount
    );

    for (i = 0; i < bookCount; i++)
    {
        fprintf(
            file,
            "%d | %s | %s | %s | "
            "%u/%u available | "
            "borrowed %u times\n",

            books[i].bookId,
            books[i].title,
            books[i].author,
            books[i].category,
            books[i].availableCopies,
            books[i].totalCopies,
            books[i].borrowCount
        );
    }

    fclose(file);
}
