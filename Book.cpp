#include "Book.h"

Book::Book()
{
    bookId = 0;
    title = "";
    author = "";
    inventoryCount = 1;
    rating = 0.0;
    ratingCount = 0;
}

Book::Book(int id, const string &t, const string &a, int count, double rat, int ratCount)
{
    this->bookId = id;
    this->title = t;
    this->author = a;
    this->inventoryCount = count;
    this->rating = rat;
    this->ratingCount = ratCount;
}

int Book::getId() const
{
    return bookId;
}

int Book::getInventoryCount() const
{
    return inventoryCount;
}

void Book::changeInventoryCount(int c)
{
    inventoryCount += c;
}

string Book::getTitle() const
{
    return title;
}

string Book::getAuthor() const
{
    return author;
}

double Book::getRating() const
{
    return rating;
}

void Book::addRating(double newRating)
{
    if (newRating >= 0.0 && newRating <= 5.0)
    {
        double totalRating = rating * ratingCount;
        totalRating += newRating;
        ratingCount++;
        rating = totalRating / ratingCount;
    }
    else
    {
        cout << "Rating must be between 0 and 5." << endl;
    }
}