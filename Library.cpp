#include "Library.h"

// Constructor
Library::Library(int initialCapacity)
{
    userCount = 0;
    capacity = initialCapacity;
    totalRevenue = 0.0;
    users = new User*[capacity];
    for (int i = 0; i < capacity; i++)
    {
        users[i] = nullptr;
    }
}

// Destructor
Library::~Library()
{
    for (int i = 0; i < userCount; i++)
    {
        delete users[i];
    }
    delete[] users;
}


void Library::addUser(int id, const string &name)
{
    if (userCount == capacity)
    {
        capacity *= 2;
        User **newUsers = new User*[capacity];

        for (int i = 0; i < userCount; i++)
        {
            newUsers[i] = users[i];
        }

        if (users != nullptr){
            delete[] users;
        }

        users = newUsers;
    }

    User *newUser = new User(id, name);

    users[userCount] = newUser;

    userCount++;

    totalRevenue += 5.0;
}

void Library::upgradeUserSlots(int userId, int additionalSlots)
{
    User *user = getUserById(userId);

    if (user != nullptr)
    {
        user->updateMaxBooks(additionalSlots);

        totalRevenue += additionalSlots;

        cout << "User ID " << userId << " upgraded by " << additionalSlots << " slots." << endl;
    }
    else
    {
        cout << "User ID " << userId << " not found." << endl;
    }
}

double Library::getTotalRevenue() const
{
    return totalRevenue;
}

void Library::displayUsers() const
{
    for (int i = 0; i < userCount; i++)
    {
        User *user = users[i];
        cout << "User ID: " << user->getUserId()
        << ", Name: " << user->getUserName()
        << ", Borrowed Books: " << user->getNumBooksBorrowed()
        << ", Max Books: " << user->getMaxBooks()
        << endl;
    }
}

User *Library::getUserById(int userId) const
{
    for (int i = 0; i < userCount; i++)
    {
        if (users[i] != nullptr && users[i]->getUserId() == userId)
        {
            return users[i];
        }
    }
    return nullptr;
}

void Library::addNewBook(Book *book)
{
    Book* existingBook = libraryInventory.searchList(book->getId());
    if (existingBook != nullptr)
    {
        totalRevenue -= 2.0;
        libraryInventory.insertBook(book);
        cout << "Book '" << book->getTitle() << "' added to the library." << endl;
        return;
    }

    if (totalRevenue >= 2.0)
    {
        totalRevenue -= 2.0;

        libraryInventory.insertBook(book);

        cout << "Book '" << book->getTitle() << "' added to the library." << endl;
    }
    else
    {
        cout << "Insufficient funds to add the book '" << book->getTitle() << "'." << endl;
    }
}

void Library::removeBook(int bookId)
{
    Book* book = libraryInventory.searchList(bookId);
    if (book != nullptr)
    {
        int copies = book->getInventoryCount();
        for (int i = 0; i < copies; ++i)
        {
            libraryInventory.removeBook(book);
            totalRevenue += 1.0;
        }
    }
    else
    {
        cout << "Book with ID " << bookId << " not found in the library." << endl;
    }
}

void Library::displayBooks() const
{
    libraryInventory.displayBooks();
}

BookList &Library::getLibraryInventory()
{
    return libraryInventory;
}
