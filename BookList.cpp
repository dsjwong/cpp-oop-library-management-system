#include "BookList.h"
#include "Book.h"

BookList::BookList()
{
    head = nullptr;
}

BookList::BookList(const BookList &other)
{
    head = nullptr;

    if (other.head == nullptr)
    {
        return;
    }

    Node *current = other.head;
    Node *previous = nullptr;

    while (current != nullptr)
    {
        Node *newNode = new Node(current->data);

        if (previous == nullptr)
        {
            head = newNode;
        }
        else
        {
            previous->next = newNode;
        }

        previous = newNode;
        current = current->next;
    }
}

BookList::~BookList()
{
    Node *current = head;
    while (current != nullptr)
    {
        Node *next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

bool BookList::isEmpty() const
{
    return head == nullptr;
}

void BookList::insertBook(Book *book)
{
    if (head == nullptr)
    {
        head = new Node(book);
    }
    else
    {
        Node *current = head;
        Node *previous = nullptr;

        while (current != nullptr)
        {
            if (current->data->getId() == book->getId())
            {
                current->data->changeInventoryCount(1);
                return;
            }
            previous = current;
            current = current->next;
        }

        Node *newNode = new Node(book);
        previous->next = newNode;
    }
}

void BookList::removeBook(Book *book)
{
    if (head == nullptr)
    {
        return;
    }

    Node *current = head;
    Node *previous = nullptr;

    while (current != nullptr)
    {
        if (current->data->getId() == book->getId())
        {

            if (current->data->getInventoryCount() > 1)
            {
                current->data->changeInventoryCount(-1);
                return;
            }
            else
            {

                if (previous == nullptr)
                {
                    head = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;
                return;
            }
        }

        previous = current;
        current = current->next;
    }

    // Book not found in the list
}

void BookList::displayBooks() const
{
    cout << "Library Book Details:" << endl;

    if (head == nullptr)
    {
        cout << "The book list is empty." << endl;
        return;
    }

    Node *current = head;

    while (current != nullptr)
    {
        cout << "ID: " << current->data->getId()
             << " - Title: " << current->data->getTitle()
             << " - Author: " << current->data->getAuthor()
             << " - Rating: " << current->data->getRating()
             << endl;

        current = current->next;
    }
}

void BookList::sortBooks(SortCriteria criteria)
{
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    bool sorted = false;
    Node *current;
    Node *nextNode;
    Book *temp;

    while (!sorted)
    {
        sorted = true;
        current = head;

        while (current->next != nullptr)
        {
            nextNode = current->next;

            if (criteria == BY_TITLE)
            {
                if (current->data->getTitle() > nextNode->data->getTitle())
                {
                    temp = current->data;
                    current->data = nextNode->data;
                    nextNode->data = temp;
                    sorted = false;
                }
            }
            else if (criteria == BY_RATING)
            {
                if (current->data->getRating() < nextNode->data->getRating())
                {
                    temp = current->data;
                    current->data = nextNode->data;
                    nextNode->data = temp;
                    sorted = false;
                }
            }

            current = current->next;
        }
    }
}

Book *BookList::searchList(int bookId) const
{
    Node *current = head;

    while (current != nullptr)
    {
        if (current->data->getId() == bookId)
        {
            return current->data;
        }

        current = current->next;
    }

    return nullptr;
}

int BookList::countBooks() const
{
    int totalCount = 0;
    Node *current = head;

    while (current != nullptr)
    {
        totalCount += current->data->getInventoryCount();
        current = current->next;
    }

    return totalCount;
}

void BookList::rateBook(int bookId, double newRating)
{
    Book *book = searchList(bookId);

    if (book != nullptr)
    {
        book->addRating(newRating);
        cout << "Rating updated for Book " << bookId << ". New rating: " << book->getRating() << endl;
    }
    else
    {
        cout << "Book with ID " << bookId << " not found." << endl;
    }
}

Book *BookList::getBookWithMaxRating() const
{
    if (head == nullptr)
    {
        cout << "The book list is empty." << endl;
        return nullptr;
    }

    Book *maxRatedBook = head->data;
    Node *current = head->next;

    while (current != nullptr)
    {
        if (current->data->getRating() > maxRatedBook->getRating())
        {
            maxRatedBook = current->data;
        }

        current = current->next;
    }

    return maxRatedBook;
}

Book *BookList::getBookWithMinRating() const
{
    if (head == nullptr)
    {
        cout << "The book list is empty." << endl;
        return nullptr;
    }

    Book *minRatedBook = head->data;
    Node *current = head->next;

    while (current != nullptr)
    {
        if (current->data->getRating() < minRatedBook->getRating())
        {
            minRatedBook = current->data;
        }

        current = current->next;
    }

    return minRatedBook;
}

void BookList::reverseBooksByRating()
{
    sortBooks(BY_RATING); // Sort the books by rating in descending order first to get the reverse order

    if (head == nullptr)
    {
        cout << "The book list is empty." << endl;
        return;
    }

    Node *prev = nullptr;
    Node *current = head;
    Node *next = nullptr;

    while (current != nullptr)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    head = prev;
}