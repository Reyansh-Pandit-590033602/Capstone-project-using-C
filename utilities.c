#include "library.h"

int readInt(
    const char *message,
    int min,
    int max
)
{
    char buffer[100];
    char extra;

    int value;

    while (1)
    {
        printf("%s", message);

        if (!fgets(
                buffer,
                sizeof(buffer),
                stdin))
        {
            continue;
        }

        if (sscanf(
                buffer,
                "%d %c",
                &value,
                &extra) == 1 &&
            value >= min &&
            value <= max)
        {
            return value;
        }

        printf(
            "Invalid input. Enter %d to %d.\n",
            min,
            max
        );
    }
}

void readString(
    const char *message,
    char *value,
    int size
)
{
    do
    {
        printf("%s", message);

        if (!fgets(
                value,
                size,
                stdin))
        {
            value[0] = '\0';
        }

        value[
            strcspn(value, "\n")
        ] = '\0';

        if (!value[0])
        {
            printf(
                "Value cannot be empty.\n"
            );
        }

    } while (!value[0]);
}

void printLine(char symbol, int length)
{
    while (length--)
        putchar(symbol);

    putchar('\n');
}

void freeMemory(void)
{
    free(books);
    free(members);
    free(issues);

    books = NULL;
    members = NULL;
    issues = NULL;
}
