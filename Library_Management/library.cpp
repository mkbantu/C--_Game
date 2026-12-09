#include <iostream>
#include <string>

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
    // Default constructor: an empty book that is not checked out.
    Book()
        : isbn_(""), title_(""), author_(""), copyrightDate_(0),
          checkedOut_(false), genre_(Genre::fiction)
    {
    }

    // Parameterized constructor: creates a book that is not checked out.
    Book(string isbn, string title, string author, int copyrightDate, Genre genre)
        : isbn_(isbn), title_(title), author_(author),
          copyrightDate_(copyrightDate), checkedOut_(false), genre_(genre)
    {
    }

    // Getter functions.
    string isbn() const { return isbn_; }
    string title() const { return title_; }
    string author() const { return author_; }
    int copyrightDate() const { return copyrightDate_; }
    Genre genre() const { return genre_; }
    bool isCheckedOut() const { return checkedOut_; }

    // Mark this book as checked out.
    void checkOut() { checkedOut_ = true; }

    // Mark this book as checked in (returned).
    void checkIn() { checkedOut_ = false; }

    // Two books are equal when they have the same ISBN.
    bool operator==(const Book &other) const
    {
        return isbn_ == other.isbn_;
    }

    bool operator!=(const Book &other) const
    {
        return isbn_ != other.isbn_;
    }

    // Print title, author, ISBN, and genre, each on its own line.
    friend ostream &operator<<(ostream &os, const Book &book)
    {
        os << "Title: " << book.title_ << "\n";
        os << "Author: " << book.author_ << "\n";
        os << "ISBN: " << book.isbn_ << "\n";
        os << "Genre: " << genreName(book.genre_);
        return os;
    }
};

class Patron
{
private:
    string name_;
    string cardNumber_;
    int owedFees_;

public:
    // Default constructor: an unnamed patron with no card and no fees.
    Patron()
        : name_(""), cardNumber_(""), owedFees_(0)
    {
    }

    // Parameterized constructor: creates a patron with the given details.
    Patron(string name, string cardNumber, int owedFees)
        : name_(name), cardNumber_(cardNumber), owedFees_(owedFees)
    {
    }

    // Getter functions.
    string name() const { return name_; }
    string cardNumber() const { return cardNumber_; }
    int owedFees() const { return owedFees_; }

    // Return true when this patron owes fees to the library.
    bool owesFees() const { return owedFees_ > 0; }

    // Set the amount of fees this patron owes.
    void setFees(int fees) { owedFees_ = fees; }
};

// Show the opening (welcome) screen when the program starts.
void showOpeningScreen()
{
    cout << "========================================\n";
    cout << "     LIBRARY MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "  Welcome! Borrow, return, and track\n";
    cout << "  books with ease.\n";
    cout << "----------------------------------------\n";
    cout << "  Books        : add and list books\n";
    cout << "  Patrons      : register and view fees\n";
    cout << "  Borrow/Return: check books out and in\n";
    cout << "  Transactions : view borrowing history\n";
    cout << "========================================\n\n";
}

// Temporary demo main: will be replaced/extended when Transaction
// and Library are added. It only tests the Book and Patron classes.
int main()
{
    showOpeningScreen();
    Book first("978-1", "The Example", "Jane Doe", 2020, Genre::fiction);
    Book sameIsbn("978-1", "A Different Title", "Someone Else", 2021, Genre::nonfiction);
    Book other("978-2", "Real Facts", "John Smith", 2019, Genre::nonfiction);

    cout << first << "\n\n";

    cout << "first == sameIsbn (same ISBN): "
         << (first == sameIsbn ? "true" : "false") << "\n";
    cout << "first == other (different ISBN): "
         << (first == other ? "true" : "false") << "\n";
    cout << "first != other (different ISBN): "
         << (first != other ? "true" : "false") << "\n";

    cout << "\nChecked out before checkOut(): "
         << (first.isCheckedOut() ? "yes" : "no") << "\n";
    first.checkOut();
    cout << "Checked out after checkOut(): "
         << (first.isCheckedOut() ? "yes" : "no") << "\n";
    first.checkIn();
    cout << "Checked out after checkIn(): "
         << (first.isCheckedOut() ? "yes" : "no") << "\n";

    Patron alice("Alice", "C001", 0);
    Patron bob("Bob", "C002", 25);

    cout << "\nPatron: " << alice.name()
         << ", card: " << alice.cardNumber()
         << ", fees owed: " << alice.owedFees() << "\n";
    cout << "Alice owes fees: "
         << (alice.owesFees() ? "yes" : "no") << "\n";
    cout << "Bob owes fees: "
         << (bob.owesFees() ? "yes" : "no") << "\n";

    bob.setFees(0);
    cout << "Bob owes fees after setFees(0): "
         << (bob.owesFees() ? "yes" : "no") << "\n";

    return 0;
}
