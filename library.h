#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    STUDENT = 1,
    EXTERNAL = 2
} MemberType;

typedef enum {
    BOOK_AVAILABLE = 1,
    BOOK_UNAVAILABLE = 0
} BookStatus;

typedef union {
    int studentId;
    int externalMemberId;
} MemberReference;

typedef struct {
    int bookId;
    char title[60];
    char author[50];
    char category[30];
    unsigned totalCopies;
    unsigned availableCopies;
    unsigned borrowCount;
} Book;

typedef struct {
    int memberId;
    char name[50];
    char contact[20];
    int memberType;
    MemberReference reference;
} Member;

typedef struct {
    int bookId;
    int memberId;
    int overdueDays;
    int returned;
    float fine;
} IssueRecord;

extern Book *books;
extern Member *members;
extern IssueRecord *issues;

extern int bookCount;
extern int memberCount;
extern int issueCount;

void addBook(void);
void displayBooks(void);
int findBook(const Book *, int, int);

void registerMember(void);
int findMember(const Member *, int, int);

void issueBook(void);
void returnBook(void);
void displayIssuedBooks(void);

float calculateFine(int overdueDays);

void displayLibraryDashboard(void);

void saveRecords(void);
void loadRecords(void);
void generateReport(void);

int readInt(const char *, int, int);
void readString(const char *, char *, int);
void printLine(char, int);
void freeMemory(void);

#endif
