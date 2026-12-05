#include "library.h"

int findMember(
    const Member *members,
    int count,
    int id
)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (members[i].memberId == id)
            return i;
    }

    return -1;
}

void registerMember(void)
{
    int id;

    Member *temp;
    Member *member;

    id = readInt(
        "Member ID: ",
        1,
        999999
    );

    if (findMember(
            members,
            memberCount,
            id) >= 0)
    {
        printf("Duplicate Member ID not allowed.\n");
        return;
    }

    temp = realloc(
        members,
        (memberCount + 1) * sizeof(Member)
    );

    if (temp == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    members = temp;

    member = &members[memberCount];

    member->memberId = id;

    readString(
        "Name: ",
        member->name,
        sizeof(member->name)
    );

    readString(
        "Contact: ",
        member->contact,
        sizeof(member->contact)
    );

    member->memberType =
        readInt(
            "Member type (1 Student, 2 External): ",
            1,
            2
        );

    if (member->memberType == STUDENT)
    {
        member->reference.studentId =
            readInt(
                "Student ID: ",
                1,
                999999
            );
    }
    else
    {
        member->reference.externalMemberId =
            readInt(
                "External Member ID: ",
                1,
                999999
            );
    }

    memberCount++;

    printf("Member registered successfully.\n");
}
