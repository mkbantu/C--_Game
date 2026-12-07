#include <iostream>
#include <string>
#include <vector>

using namespace std;

// The allowed book categories are represented by an enum.
enum class Genre
{
    fiction,
    nonfiction,
    periodical,
    biography,
    children
};

// Convert a genre value into text so it can be printed.
string genreName(Genre genre)
{
    switch (genre)
    {
    case Genre::fiction:
        return "fiction";
    case Genre::nonfiction:
        return "nonfiction";
    case Genre::periodical:
        return "periodical";
    case Genre::biography:
        return "biography";
    case Genre::children:
        return "children";
    }

    return "unknown";
}

// A simple calendar date used when a transaction is recorded.
class Date
{
private:
    int day_;
    int month_;
    int year_;

public:
    Date(int day = 1, int month = 1, int year = 2026)
        : day_(day), month_(month), year_(year)
    {
    }

    int day() const { return day_; }
    int month() const { return month_; }
    int year() const { return year_; }
};

// A book in the library. Two books are equal when their ISBN matches.
class Book
{
private:
    string isbn_;
    string title_;
    string author_;
    int copyrightDate_;
    bool checkedOut_;
    Genre genre_;

public:
    Book()
        : isbn_(""), title_(""), author_(""), copyrightDate_(0), checkedOut_(false), genre_(Genre::fiction)
    {
    }

    Book(string isbn, string title, string author, int copyrightDate, Genre genre)
        : isbn_(isbn), title_(title), author_(author), copyrightDate_(copyrightDate), checkedOut_(false), genre_(genre)
    {
    }

    const string &isbn() const { return isbn_; }
    const string &title() const { return title_; }
    const string &author() const { return author_; }
    int copyrightDate() const { return copyrightDate_; }
    bool isCheckedOut() const { return checkedOut_; }
    Genre genre() const { return genre_; }

    void checkOut() { checkedOut_ = true; }
    void checkIn() { checkedOut_ = false; }

    bool operator==(const Book &other) const { return isbn_ == other.isbn_; }
    bool operator!=(const Book &other) const { return !(*this == other); }

    friend ostream &operator<<(ostream &os, const Book &book);
};

// Display the title, author, ISBN, and genre on separate lines.
ostream &operator<<(ostream &os, const Book &book)
{
    os << "Title: " << book.title_ << "\n"
       << "Author: " << book.author_ << "\n"
       << "ISBN: " << book.isbn_ << "\n"
       << "Genre: " << genreName(book.genre_) << "\n";
    return os;
}

// A library user with a card number and any owed fees.
class Patron
{
private:
    string name_;
    string cardNumber_;
    int owedFees_;

public:
    Patron()
        : name_(""), cardNumber_(""), owedFees_(0)
    {
    }

    Patron(string name, string cardNumber, int owedFees = 0)
        : name_(name), cardNumber_(cardNumber), owedFees_(owedFees)
    {
    }

    const string &name() const { return name_; }
    const string &cardNumber() const { return cardNumber_; }
    int owedFees() const { return owedFees_; }

    bool owesFees() const { return owedFees_ > 0; }
    void setFees(int fees) { owedFees_ = fees; }
};

// One check out or check in event, with the book, patron, and date.
class Transaction
{
private:
    Book book_;
    Patron patron_;
    string activity_;
    Date date_;

public:
    Transaction(const Book &book, const Patron &patron, string activity, const Date &date)
        : book_(book), patron_(patron), activity_(activity), date_(date)
    {
    }

    const Book &book() const { return book_; }
    const Patron &patron() const { return patron_; }
    const string &activity() const { return activity_; }
    const Date &date() const { return date_; }
};

// Store books, patrons, and transactions, and control check out rules.
class Library
{
private:
    vector<Book> books_;
    vector<Patron> patrons_;
    vector<Transaction> transactions_;

    // Return the vector position of an ISBN, or -1 when it is not stored.
    int findBook(const string &isbn) const
    {
        for (size_t i = 0; i < books_.size(); i++)
        {
            if (books_[i].isbn() == isbn)
            {
                return static_cast<int>(i);
            }
        }

        return -1;
    }

    // Return the vector position of a card number, or -1 when it is not stored.
    int findPatron(const string &cardNumber) const
    {
        for (size_t i = 0; i < patrons_.size(); i++)
        {
            if (patrons_[i].cardNumber() == cardNumber)
            {
                return static_cast<int>(i);
            }
        }

        return -1;
    }

public:
    void addBook(const Book &book) { books_.push_back(book); }
    void addPatron(const Patron &patron) { patrons_.push_back(patron); }

    // A book may only be checked out when both records exist and no fees are owed.
    bool checkOutBook(const string &isbn, const string &cardNumber, const Date &date)
    {
        int bookIndex = findBook(isbn);

        if (bookIndex == -1)
        {
            cout << "Error: book is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);

        if (patronIndex == -1)
        {
            cout << "Error: patron is not in the library.\n";
            return false;
        }

        if (patrons_[patronIndex].owesFees())
        {
            cout << "Error: patron owes fees and cannot check out a book.\n";
            return false;
        }

        books_[bookIndex].checkOut();
        transactions_.push_back(Transaction(books_[bookIndex], patrons_[patronIndex], "check out", date));
        return true;
    }

    // A book may be returned once both records are found.
    bool checkInBook(const string &isbn, const string &cardNumber, const Date &date)
    {
        int bookIndex = findBook(isbn);

        if (bookIndex == -1)
        {
            cout << "Error: book is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);

        if (patronIndex == -1)
        {
            cout << "Error: patron is not in the library.\n";
            return false;
        }

        books_[bookIndex].checkIn();
        transactions_.push_back(Transaction(books_[bookIndex], patrons_[patronIndex], "check in", date));
        return true;
    }

    // Collect the names of every patron who currently owes money.
    vector<string> patronsWithFees() const
    {
        vector<string> names;

        for (const Patron &patron : patrons_)
        {
            if (patron.owesFees())
            {
                names.push_back(patron.name());
            }
        }

        return names;
    }

    const vector<Book> &books() const { return books_; }
    const vector<Transaction> &transactions() const { return transactions_; }
};

//now the main part of the program is here
int main()
{
    Library library;

    Book firstBook("978-1", "The Example", "Jane Doe", 2020, Genre::fiction);
    Book secondBook("978-2", "Real Facts", "John Smith", 2019, Genre::nonfiction);
    Patron alice("Alice", "C001", 0);
    Patron bob("Bob", "C002", 25);

    library.addBook(firstBook);
    library.addBook(secondBook);
    library.addPatron(alice);
    library.addPatron(bob);

    Date today(26, 11, 2026);

    library.checkOutBook("978-1", "C001", today);
    library.checkOutBook("978-2", "C002", today);
    library.checkInBook("978-1", "C001", today);

    cout << "\nBooks in the library:\n";
    for (const Book &book : library.books())
    {
        cout << book << "\n";
    }

    cout << "Patrons who owe fees:\n";
    vector<string> debtors = library.patronsWithFees();
    for (const string &name : debtors)
    {
        cout << name << "\n";
    }

    cout << "Number of transactions: " << library.transactions().size() << "\n";

    return 0;
}
