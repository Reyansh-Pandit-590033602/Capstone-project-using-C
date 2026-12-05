#include "library.h"

float calculateFine(int overdueDays)
{
    static const float fineRate = 2.0f;

    if (overdueDays > 0)
        return overdueDays * fineRate;

    return 0.0f;
}
