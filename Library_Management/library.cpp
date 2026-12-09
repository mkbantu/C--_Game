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

// Temporary demo main: will be replaced/extended when Patron,
// Transaction, and Library are added. It only tests the Book class.
int main()
{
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

    return 0;
}
