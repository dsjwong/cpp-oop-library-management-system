#include "User.h"
#include "Book.h"

User::User()
{
    userId = 0;
    name = "";
    numBooksBorrowed = 0;
    maxBooks = 5;
    booksBorrowed = new Book *[maxBooks];
    for (int i = 0; i < maxBooks; i++)
    {
        booksBorrowed[i] = nullptr;
    }
}

User::User(int id, const string &n, int borrow, int max)
{
    userId = id;
    name = n;
    numBooksBorrowed = borrow;
    maxBooks = max;
    booksBorrowed = new Book *[maxBooks];
    for (int i = 0; i < maxBooks; i++)
    {
        booksBorrowed[i] = nullptr;
    }
}

User::~User()
{
    delete[] booksBorrowed;
    booksBorrowed = nullptr;
}

void User::borrowBook(Book *book)
{
    if (numBooksBorrowed >= maxBooks)
    {
        cout << "You cannot borrow more books." << endl;
        return;
    }

    if (book == nullptr || book->getInventoryCount() == 0)
    {
        cout << "This book is currently unavailable." << endl;
        return;
    }

    book->changeInventoryCount(-1);
    booksBorrowed[numBooksBorrowed] = book;
    numBooksBorrowed++;
    cout << "Successfully borrowed: " << book->getTitle() << endl;
}

void User::returnBook(Book *book)
{
    bool found = false;
    for (int i = 0; i < numBooksBorrowed; i++)
    {
        if (booksBorrowed[i] == book)
        {
            found = true;
            cout << "Successfully returned: " << book->getTitle() << endl;

            for (int j = i; j < numBooksBorrowed - 1; j++)
            {
                booksBorrowed[j] = booksBorrowed[j + 1];
            }
            booksBorrowed[numBooksBorrowed - 1] = nullptr;
            numBooksBorrowed--;
            break;
        }
    }

    if (!found)
    {
        cout << "This book was not borrowed by you." << endl;
    }
}

int User::getNumBooksBorrowed() const
{
    return numBooksBorrowed;
}

int User::getUserId() const
{
    return userId;
}

string User::getUserName() const
{
    return name;
}

int User::getMaxBooks() const
{
    return maxBooks;
}

void User::viewBorrowedBooks() const
{
    if (numBooksBorrowed == 0)
    {
        cout << name << " has not borrowed any books." << endl;
    }
    else
    {
        cout << name << "'s Borrowed Books:" << endl;

        Book** uniqueBooks = new Book*[numBooksBorrowed];
        int* bookCounts = new int[numBooksBorrowed];
        int uniqueBookCount = 0;

        for (int i = 0; i < numBooksBorrowed; i++)
        {
            Book* currentBook = booksBorrowed[i];
            string title = currentBook->getTitle();
            bool found = false;

            for (int j = 0; j < uniqueBookCount; j++)
            {
                if (uniqueBooks[j]->getTitle() == title)
                {
                    bookCounts[j]++;
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                uniqueBooks[uniqueBookCount] = currentBook;
                bookCounts[uniqueBookCount] = 1;
                uniqueBookCount++;
            }
        }

        for (int i = 0; i < uniqueBookCount - 1; i++)
        {
            for (int j = i + 1; j < uniqueBookCount; j++)
            {
                if (uniqueBooks[i]->getTitle() < uniqueBooks[j]->getTitle())
                {
                    Book* tempBook = uniqueBooks[i];
                    uniqueBooks[i] = uniqueBooks[j];
                    uniqueBooks[j] = tempBook;

                    int tempCount = bookCounts[i];
                    bookCounts[i] = bookCounts[j];
                    bookCounts[j] = tempCount;
                }
            }
        }

        for (int i = 0; i < uniqueBookCount; i++)
        {
            cout << uniqueBooks[i]->getTitle() << " (x" << bookCounts[i] << ")" << endl;
        }

        delete[] uniqueBooks;
        delete[] bookCounts;
    }
}

void User::giveRating(BookList &list, int bookId, double newRating)
{
    if (numBooksBorrowed >= maxBooks)
    {
        cout << "User is blocked and cannot rate books." << endl;
        return;
    }

    list.rateBook(bookId, newRating);
}

void User::updateMaxBooks(int additionalSlots)
{
    if (additionalSlots <= 0)
    {
        cout << "Invalid number of additional slots." << endl;
        return;
    }

    maxBooks += additionalSlots;
    Book **temp = new Book *[maxBooks];

    for (int i = 0; i < numBooksBorrowed; i++)
    {
        temp[i] = booksBorrowed[i];
    }

    if (booksBorrowed != nullptr)
    {
        delete[] booksBorrowed;
    }

    booksBorrowed = temp;

    cout << "Max books updated to: " << maxBooks << endl;
}
