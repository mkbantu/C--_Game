#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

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
    int rentalFee_;
    int salePrice_;
    int damageFee_;
    int totalCopies_;
    int availableCopies_;

public:
    // Default constructor: an empty book that is not checked out.
    Book()
        : isbn_(""), title_(""), author_(""), copyrightDate_(0),
          checkedOut_(false), genre_(Genre::fiction),
          rentalFee_(0), salePrice_(0), damageFee_(0),
          totalCopies_(0), availableCopies_(0)
    {
    }

    // Parameterized constructor: creates a book with its fees/prices
    // and inventory copies. All copies start available on the shelf.
    Book(string isbn, string title, string author, int copyrightDate, Genre genre,
         int rentalFee, int salePrice, int damageFee, int copies)
        : isbn_(isbn), title_(title), author_(author),
          copyrightDate_(copyrightDate), checkedOut_(false), genre_(genre),
          rentalFee_(rentalFee), salePrice_(salePrice), damageFee_(damageFee),
          totalCopies_(copies), availableCopies_(copies)
    {
    }

    // Getter functions.
    string isbn() const { return isbn_; }
    string title() const { return title_; }
    string author() const { return author_; }
    int copyrightDate() const { return copyrightDate_; }
    Genre genre() const { return genre_; }
    bool isCheckedOut() const { return checkedOut_; }
    int rentalFee() const { return rentalFee_; }
    int salePrice() const { return salePrice_; }
    int damageFee() const { return damageFee_; }
    int totalCopies() const { return totalCopies_; }
    int availableCopies() const { return availableCopies_; }
    bool hasAvailableCopy() const { return availableCopies_ > 0; }

    // Rent one copy: one fewer copy is available on the shelf.
    void checkOut()
    {
        if (availableCopies_ > 0)
        {
            availableCopies_--;
            checkedOut_ = availableCopies_ < totalCopies_;
        }
    }

    // Return one copy: one more copy is available on the shelf.
    void checkIn()
    {
        if (availableCopies_ < totalCopies_)
        {
            availableCopies_++;
            checkedOut_ = availableCopies_ < totalCopies_;
        }
    }

    // Sell one available copy: the library owns one copy fewer.
    void sellCopy()
    {
        if (availableCopies_ > 0)
        {
            availableCopies_--;
            totalCopies_--;
            checkedOut_ = availableCopies_ < totalCopies_;
        }
    }

    // Add more copies of this same book to the inventory.
    void addCopies(int copies)
    {
        if (copies > 0)
        {
            totalCopies_ += copies;
            availableCopies_ += copies;
            checkedOut_ = availableCopies_ < totalCopies_;
        }
    }

    // Two books are equal when they have the same ISBN.
    bool operator==(const Book &other) const
    {
        return isbn_ == other.isbn_;
    }

    bool operator!=(const Book &other) const
    {
        return isbn_ != other.isbn_;
    }

    // Print title, author, ISBN, and genre, each on its own line,
    // followed by the private-library inventory and price details.
    friend ostream &operator<<(ostream &os, const Book &book)
    {
        os << "Title: " << book.title_ << "\n";
        os << "Author: " << book.author_ << "\n";
        os << "ISBN: " << book.isbn_ << "\n";
        os << "Genre: " << genreName(book.genre_) << "\n";
        os << "Copies available: " << book.availableCopies_
           << "/" << book.totalCopies_ << "\n";
        os << "Rental fee: " << book.rentalFee_ << "\n";
        os << "Sale price: " << book.salePrice_ << "\n";
        os << "Damage fee: " << book.damageFee_;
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

// A simple calendar date used for rentals, bookings, due dates, and fees.
class Date
{
private:
    int day_;
    int month_;
    int year_;

    static bool isLeapYear(int year)
    {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    static int daysInMonth(int month, int year)
    {
        static const int days[] = {31, 28, 31, 30, 31, 30,
                                   31, 31, 30, 31, 30, 31};
        if (month == 2 && isLeapYear(year))
            return 29;
        return days[month - 1];
    }

    // Convert this date to a day count so dates can be added/subtracted.
    long toSerial() const
    {
        long days = (year_ - 1) * 365L + (year_ - 1) / 4
                  - (year_ - 1) / 100 + (year_ - 1) / 400;

        for (int m = 1; m < month_; m++)
            days += daysInMonth(m, year_);

        return days + day_ - 1;
    }

    static Date fromSerial(long serial)
    {
        int year = 1;
        while (true)
        {
            int daysInYear = isLeapYear(year) ? 366 : 365;
            if (serial < daysInYear)
                break;
            serial -= daysInYear;
            year++;
        }

        int month = 1;
        while (true)
        {
            int dim = daysInMonth(month, year);
            if (serial < dim)
                break;
            serial -= dim;
            month++;
        }

        return Date(static_cast<int>(serial) + 1, month, year);
    }

public:
    Date(int day = 1, int month = 1, int year = 2026)
        : day_(day), month_(month), year_(year)
    {
    }

    int day() const { return day_; }
    int month() const { return month_; }
    int year() const { return year_; }

    bool operator==(const Date &other) const
    {
        return day_ == other.day_ && month_ == other.month_ && year_ == other.year_;
    }

    bool operator!=(const Date &other) const { return !(*this == other); }

    bool operator<(const Date &other) const { return toSerial() < other.toSerial(); }
    bool operator>(const Date &other) const { return toSerial() > other.toSerial(); }

    // Return the date this many days after this date.
    Date addDays(int days) const { return fromSerial(toSerial() + days); }

    // Return the date this many calendar months after this date.
    // Example: 9 Jan + 1 month = 9 Feb (the one-month rental period).
    Date addMonths(int months) const
    {
        int total = year_ * 12 + (month_ - 1) + months;
        int newYear = total / 12;
        int newMonth = total % 12 + 1;
        int maxDay = daysInMonth(newMonth, newYear);
        int newDay = day_ < maxDay ? day_ : maxDay;
        return Date(newDay, newMonth, newYear);
    }

    // Days from this date until other date (positive when other is later).
    // Used to calculate how many days a book was returned late.
    int daysUntil(const Date &other) const
    {
        return static_cast<int>(other.toSerial() - toSerial());
    }

    friend ostream &operator<<(ostream &os, const Date &date)
    {
        os << date.day_ << "/" << date.month_ << "/" << date.year_;
        return os;
    }
};

// The kind of activity recorded in a transaction.
enum class Activity
{
    checkOut, // patron rents a book
    checkIn,  // patron returns a book
    booking,  // patron books a book that is rented out
    bookingCancelled, // patron cancels a booking
    sale,     // patron buys a book
    payment   // patron pays fees
};

// Convert an activity value into text so it can be printed.
string activityName(Activity activity)
{
    switch (activity)
    {
    case Activity::checkOut:
        return "Rent";
    case Activity::checkIn:
        return "Return";
    case Activity::booking:
        return "Booking";
    case Activity::bookingCancelled:
        return "Booking cancelled";
    case Activity::sale:
        return "Sale";
    case Activity::payment:
        return "Payment";
    }

    return "Unknown";
}

class Transaction
{
private:
    Book book_;
    Patron patron_;
    Activity activity_;
    Date date_;
    Date dueDate_; // only meaningful for a rental (checkOut)
    int amount_;   // rent/sale price, fees charged, or payment amount

public:
    // Full constructor: records the activity, its date, the rental due
    // date (for check-outs), and the money amount involved.
    Transaction(Book book, Patron patron, Activity activity, Date date,
                Date dueDate, int amount)
        : book_(book), patron_(patron), activity_(activity), date_(date),
          dueDate_(dueDate), amount_(amount)
    {
    }

    // Simple constructor: no due date or amount is needed
    // (for example, for a booking). The due date defaults to the
    // transaction date and the amount defaults to 0.
    Transaction(Book book, Patron patron, Activity activity, Date date)
        : Transaction(book, patron, activity, date, date, 0)
    {
    }

    // Getter functions.
    Book book() const { return book_; }
    Patron patron() const { return patron_; }
    Activity activity() const { return activity_; }
    Date date() const { return date_; }
    Date dueDate() const { return dueDate_; }
    int amount() const { return amount_; }

    // Print one transaction record for the transaction history.
    friend ostream &operator<<(ostream &os, const Transaction &transaction)
    {
        if (transaction.activity_ == Activity::payment &&
            transaction.book_.isbn().empty())
        {
            os << "Payment: fees for " << transaction.patron_.name()
               << " [" << transaction.patron_.cardNumber() << "]"
               << " on " << transaction.date_;
            if (transaction.amount_ != 0)
                os << ", amount " << transaction.amount_;
            return os;
        }

        os << activityName(transaction.activity_)
           << ": \"" << transaction.book_.title() << "\" (" << transaction.book_.isbn() << ")"
           << " by " << transaction.patron_.name()
           << " [" << transaction.patron_.cardNumber() << "]"
           << " on " << transaction.date_;

        if (transaction.activity_ == Activity::checkOut)
            os << ", due " << transaction.dueDate_;

        if (transaction.amount_ != 0)
            os << ", amount " << transaction.amount_;

        return os;
    }
};

class Library
{
private:
    vector<Book> books_;
    vector<Patron> patrons_;
    vector<Transaction> transactions_;
    int totalRevenue_;

    // Return the position of the book with this ISBN, or -1 if not found.
    int findBook(const string &isbn) const
    {
        for (size_t i = 0; i < books_.size(); i++)
        {
            if (books_[i].isbn() == isbn)
                return static_cast<int>(i);
        }
        return -1;
    }

    // Return the position of the patron with this card number, or -1.
    int findPatron(const string &cardNumber) const
    {
        for (size_t i = 0; i < patrons_.size(); i++)
        {
            if (patrons_[i].cardNumber() == cardNumber)
                return static_cast<int>(i);
        }
        return -1;
    }

    // Return transaction positions of this ISBN's active bookings, in
    // queue order. A booking stops being active when that patron rents
    // the book or cancels the booking.
    vector<int> activeBookingIndices(const string &isbn) const
    {
        vector<int> pending;

        for (size_t i = 0; i < transactions_.size(); i++)
        {
            const Transaction &transaction = transactions_[i];
            if (transaction.book().isbn() != isbn)
                continue;

            if (transaction.activity() == Activity::booking)
            {
                bool alreadyBooked = false;
                for (int index : pending)
                {
                    if (transactions_[index].patron().cardNumber() ==
                        transaction.patron().cardNumber())
                        alreadyBooked = true;
                }
                if (!alreadyBooked)
                    pending.push_back(static_cast<int>(i));
            }
            else if (transaction.activity() == Activity::checkOut ||
                     transaction.activity() == Activity::bookingCancelled ||
                     transaction.activity() == Activity::sale)
            {
                for (size_t j = 0; j < pending.size(); j++)
                {
                    if (transactions_[pending[j]].patron().cardNumber() ==
                        transaction.patron().cardNumber())
                    {
                        pending.erase(pending.begin() + j);
                        break;
                    }
                }
            }
        }

        return pending;
    }

    // True when this patron currently has this ISBN rented out.
    bool hasActiveRental(const string &isbn, const string &cardNumber) const
    {
        int balance = 0;

        for (const Transaction &transaction : transactions_)
        {
            if (transaction.book().isbn() != isbn ||
                transaction.patron().cardNumber() != cardNumber)
                continue;

            if (transaction.activity() == Activity::checkOut)
                balance++;
            else if (transaction.activity() == Activity::checkIn)
                balance--;
        }

        return balance > 0;
    }

public:
    Library()
        : totalRevenue_(0)
    {
    }

    // Add a book to the library. If the ISBN already exists, the new
    // copies are added to that book's inventory instead of duplicating it.
    bool addBook(const Book &book)
    {
        if (book.totalCopies() <= 0)
        {
            cout << "Error: a book must have at least one copy.\n";
            return false;
        }

        int index = findBook(book.isbn());
        if (index != -1)
        {
            books_[index].addCopies(book.totalCopies());
            return true;
        }

        books_.push_back(book);
        return true;
    }

    // Register a patron. A card number cannot be registered twice.
    bool addPatron(const Patron &patron)
    {
        if (findPatron(patron.cardNumber()) != -1)
        {
            cout << "Error: card number " << patron.cardNumber()
                 << " is already registered.\n";
            return false;
        }

        patrons_.push_back(patron);
        return true;
    }

    // Return the names of all patrons who owe fees to the library.
    vector<string> patronsWithFees() const
    {
        vector<string> names;

        for (const Patron &patron : patrons_)
        {
            if (patron.owesFees())
                names.push_back(patron.name());
        }

        return names;
    }

    // Count this patron's books that are currently rented out.
    // A rental is active when its check-out has no matching check-in yet.
    int activeRentalCount(const string &cardNumber) const
    {
        int active = 0;

        for (const Transaction &transaction : transactions_)
        {
            if (transaction.patron().cardNumber() != cardNumber)
                continue;

            if (transaction.activity() == Activity::checkOut)
                active++;
            else if (transaction.activity() == Activity::checkIn)
                active--;
        }

        return active;
    }

    // Rent one copy of a book to a patron for one month.
    // Checks that the book and patron exist, the patron owes no fees,
    // the patron has fewer than 3 active rentals, and a copy is available.
    bool checkOutBook(const string &isbn, const string &cardNumber, const Date &date)
    {
        int bookIndex = findBook(isbn);
        if (bookIndex == -1)
        {
            cout << "Error: book with ISBN " << isbn << " is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);
        if (patronIndex == -1)
        {
            cout << "Error: patron with card " << cardNumber << " is not in the library.\n";
            return false;
        }

        if (patrons_[patronIndex].owesFees())
        {
            cout << "Error: " << patrons_[patronIndex].name()
                 << " owes fees and cannot rent a book.\n";
            return false;
        }

        if (activeRentalCount(cardNumber) >= 3)
        {
            cout << "Error: " << patrons_[patronIndex].name()
                 << " already has 3 books rented out (the maximum).\n";
            return false;
        }

        if (!books_[bookIndex].hasAvailableCopy())
        {
            cout << "Error: no copies of \"" << books_[bookIndex].title()
                 << "\" are currently available.\n";
            return false;
        }

        vector<int> bookings = activeBookingIndices(isbn);
        if (!bookings.empty())
        {
            string firstCard = transactions_[bookings[0]].patron().cardNumber();
            if (firstCard != cardNumber)
            {
                int firstPatron = findPatron(firstCard);
                cout << "Error: \"" << books_[bookIndex].title()
                     << "\" is reserved for " << patrons_[firstPatron].name()
                     << ", first in the booking queue.\n";
                return false;
            }
        }

        Date dueDate = date.addMonths(1);
        books_[bookIndex].checkOut();
        totalRevenue_ += books_[bookIndex].rentalFee();

        Transaction transaction(books_[bookIndex], patrons_[patronIndex],
                                Activity::checkOut, date, dueDate,
                                books_[bookIndex].rentalFee());
        transactions_.push_back(transaction);

        cout << "Rented: \"" << books_[bookIndex].title() << "\" to "
             << patrons_[patronIndex].name() << ", due " << dueDate
             << ", rental fee " << books_[bookIndex].rentalFee() << "\n";
        return true;
    }

    // Return one rented copy. Late days are charged at a fixed daily
    // rate; a damaged copy also charges that book's fixed damage fee.
    // Charged fees are added to the patron's owed fees (not yet revenue).
    bool checkInBook(const string &isbn, const string &cardNumber,
                     const Date &date, bool damaged = false)
    {
        static constexpr int dailyLateFee = 1;

        int bookIndex = findBook(isbn);
        if (bookIndex == -1)
        {
            cout << "Error: book with ISBN " << isbn << " is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);
        if (patronIndex == -1)
        {
            cout << "Error: patron with card " << cardNumber << " is not in the library.\n";
            return false;
        }

        // Find this patron's oldest unmatched rental of this book.
        vector<int> pendingRentals;
        for (size_t i = 0; i < transactions_.size(); i++)
        {
            const Transaction &transaction = transactions_[i];
            if (transaction.book().isbn() != isbn ||
                transaction.patron().cardNumber() != cardNumber)
                continue;

            if (transaction.activity() == Activity::checkOut)
                pendingRentals.push_back(static_cast<int>(i));
            else if (transaction.activity() == Activity::checkIn &&
                     !pendingRentals.empty())
                pendingRentals.erase(pendingRentals.begin());
        }

        if (pendingRentals.empty())
        {
            cout << "Error: " << patrons_[patronIndex].name()
                 << " has not rented \"" << books_[bookIndex].title() << "\".\n";
            return false;
        }

        Date dueDate = transactions_[pendingRentals[0]].dueDate();
        int lateDays = dueDate.daysUntil(date);
        if (lateDays < 0)
            lateDays = 0;

        int lateFee = lateDays * dailyLateFee;
        int damageFee = damaged ? books_[bookIndex].damageFee() : 0;
        int totalFee = lateFee + damageFee;

        books_[bookIndex].checkIn();
        patrons_[patronIndex].setFees(patrons_[patronIndex].owedFees() + totalFee);

        Transaction transaction(books_[bookIndex], patrons_[patronIndex],
                                Activity::checkIn, date, date, totalFee);
        transactions_.push_back(transaction);

        cout << "Returned: \"" << books_[bookIndex].title() << "\" by "
             << patrons_[patronIndex].name() << " on " << date << "\n";
        if (lateDays > 0)
            cout << "Late fee: " << lateDays << " day(s) x " << dailyLateFee
                 << " = " << lateFee << "\n";
        if (damaged)
            cout << "Damage fee: " << damageFee << "\n";
        cout << "Fees charged: " << totalFee
             << ". Total fees owed now: " << patrons_[patronIndex].owedFees() << "\n";
        return true;
    }

    // Number of patrons currently waiting to rent this ISBN.
    int activeBookingCount(const string &isbn) const
    {
        return static_cast<int>(activeBookingIndices(isbn).size());
    }

    // Add a patron to the booking queue for a book that cannot be rented
    // right now (all copies are out, or earlier patrons are waiting).
    bool makeBooking(const string &isbn, const string &cardNumber, const Date &date)
    {
        int bookIndex = findBook(isbn);
        if (bookIndex == -1)
        {
            cout << "Error: book with ISBN " << isbn << " is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);
        if (patronIndex == -1)
        {
            cout << "Error: patron with card " << cardNumber << " is not in the library.\n";
            return false;
        }

        if (hasActiveRental(isbn, cardNumber))
        {
            cout << "Error: " << patrons_[patronIndex].name()
                 << " has already rented \"" << books_[bookIndex].title() << "\".\n";
            return false;
        }

        vector<int> bookings = activeBookingIndices(isbn);
        for (int index : bookings)
        {
            if (transactions_[index].patron().cardNumber() == cardNumber)
            {
                cout << "Error: " << patrons_[patronIndex].name()
                     << " already has a booking for \""
                     << books_[bookIndex].title() << "\".\n";
                return false;
            }
        }

        if (books_[bookIndex].hasAvailableCopy() && bookings.empty())
        {
            cout << "Error: copies of \"" << books_[bookIndex].title()
                 << "\" are available; rent the book directly instead.\n";
            return false;
        }

        Transaction transaction(books_[bookIndex], patrons_[patronIndex],
                                Activity::booking, date);
        transactions_.push_back(transaction);

        cout << "Booked: \"" << books_[bookIndex].title() << "\" for "
             << patrons_[patronIndex].name()
             << ". Booking queue position: " << bookings.size() + 1 << "\n";
        return true;
    }

    // Cancel a patron's active booking for a book.
    bool cancelBooking(const string &isbn, const string &cardNumber, const Date &date)
    {
        int bookIndex = findBook(isbn);
        if (bookIndex == -1)
        {
            cout << "Error: book with ISBN " << isbn << " is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);
        if (patronIndex == -1)
        {
            cout << "Error: patron with card " << cardNumber << " is not in the library.\n";
            return false;
        }

        for (int index : activeBookingIndices(isbn))
        {
            if (transactions_[index].patron().cardNumber() == cardNumber)
            {
                Transaction transaction(books_[bookIndex], patrons_[patronIndex],
                                        Activity::bookingCancelled, date);
                transactions_.push_back(transaction);

                cout << "Booking cancelled: \"" << books_[bookIndex].title()
                     << "\" for " << patrons_[patronIndex].name() << "\n";
                return true;
            }
        }

        cout << "Error: " << patrons_[patronIndex].name()
             << " has no active booking for \"" << books_[bookIndex].title() << "\".\n";
        return false;
    }

    // Sell one available copy to a patron. A copy reserved for the
    // first patron in the booking queue cannot be sold to someone else.
    bool sellBook(const string &isbn, const string &cardNumber, const Date &date)
    {
        int bookIndex = findBook(isbn);
        if (bookIndex == -1)
        {
            cout << "Error: book with ISBN " << isbn << " is not in the library.\n";
            return false;
        }

        int patronIndex = findPatron(cardNumber);
        if (patronIndex == -1)
        {
            cout << "Error: patron with card " << cardNumber << " is not in the library.\n";
            return false;
        }

        if (!books_[bookIndex].hasAvailableCopy())
        {
            cout << "Error: no copies of \"" << books_[bookIndex].title()
                 << "\" are available to sell.\n";
            return false;
        }

        vector<int> bookings = activeBookingIndices(isbn);
        if (!bookings.empty())
        {
            string firstCard = transactions_[bookings[0]].patron().cardNumber();
            if (firstCard != cardNumber)
            {
                int firstPatron = findPatron(firstCard);
                cout << "Error: \"" << books_[bookIndex].title()
                     << "\" is reserved for " << patrons_[firstPatron].name()
                     << ", first in the booking queue.\n";
                return false;
            }
        }

        books_[bookIndex].sellCopy();
        totalRevenue_ += books_[bookIndex].salePrice();

        Transaction transaction(books_[bookIndex], patrons_[patronIndex],
                                Activity::sale, date, date,
                                books_[bookIndex].salePrice());
        transactions_.push_back(transaction);

        cout << "Sold: \"" << books_[bookIndex].title() << "\" to "
             << patrons_[patronIndex].name()
             << " for " << books_[bookIndex].salePrice() << "\n";
        return true;
    }

    // Record a patron paying fees. The payment reduces what the patron
    // owes and becomes collected library revenue.
    bool payFees(const string &cardNumber, int amount, const Date &date)
    {
        int patronIndex = findPatron(cardNumber);
        if (patronIndex == -1)
        {
            cout << "Error: patron with card " << cardNumber << " is not in the library.\n";
            return false;
        }

        if (amount <= 0)
        {
            cout << "Error: payment amount must be greater than zero.\n";
            return false;
        }

        if (!patrons_[patronIndex].owesFees())
        {
            cout << "Error: " << patrons_[patronIndex].name()
                 << " owes no fees.\n";
            return false;
        }

        if (amount > patrons_[patronIndex].owedFees())
        {
            cout << "Error: payment " << amount << " exceeds fees owed ("
                 << patrons_[patronIndex].owedFees() << ").\n";
            return false;
        }

        // Link the payment to the book from the patron's latest charged
        // fee, when there is one. Otherwise the payment is account-level.
        Book paymentBook;
        for (size_t i = transactions_.size(); i > 0; i--)
        {
            const Transaction &transaction = transactions_[i - 1];
            if (transaction.patron().cardNumber() == cardNumber &&
                transaction.activity() == Activity::checkIn &&
                transaction.amount() > 0)
            {
                paymentBook = transaction.book();
                break;
            }
        }

        patrons_[patronIndex].setFees(patrons_[patronIndex].owedFees() - amount);
        totalRevenue_ += amount;

        Transaction transaction(paymentBook, patrons_[patronIndex],
                                Activity::payment, date, date, amount);
        transactions_.push_back(transaction);

        cout << "Paid: " << amount << " by " << patrons_[patronIndex].name()
             << ". Fees remaining: " << patrons_[patronIndex].owedFees() << "\n";
        return true;
    }

    // Accessors so the rest of the program can display library state.
    const vector<Book> &books() const { return books_; }
    const vector<Patron> &patrons() const { return patrons_; }
    const vector<Transaction> &transactions() const { return transactions_; }
    int totalRevenue() const { return totalRevenue_; }
};

struct TerminalSize
{
    int width;
    int height;
};

// Ask the terminal how many columns and rows are currently visible.
// Falls back to a standard 80 x 24 terminal when detection is not possible.
TerminalSize getTerminalSize()
{
    TerminalSize size{80, 24};

#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hOut, &csbi))
        {
            size.width = static_cast<int>(csbi.srWindow.Right - csbi.srWindow.Left + 1);
            size.height = static_cast<int>(csbi.srWindow.Bottom - csbi.srWindow.Top + 1);
            if (size.width <= 0)
                size.width = 80;
            if (size.height <= 0)
                size.height = 24;
        }
    }
#else
    winsize ws{};

    const int fds[] = {STDOUT_FILENO, STDERR_FILENO, STDIN_FILENO};
    for (int fd : fds)
    {
        if (ioctl(fd, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && ws.ws_row > 0)
        {
            size.width = ws.ws_col;
            size.height = ws.ws_row;
            break;
        }
    }
#endif

    return size;
}

// Clear the visible screen and move the cursor back to the top-left.
// On Windows, virtual terminal processing is enabled so ANSI escape
// codes work; otherwise the Windows console API is used as a fallback.
void clearScreen()
{
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode))
        {
            DWORD newMode = mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            if (SetConsoleMode(hOut, newMode))
            {
                cout << "\033[2J\033[H" << flush;
                return;
            }
        }

        // Fallback: clear the screen buffer with the Windows console API.
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hOut, &csbi))
        {
            DWORD written = 0;
            COORD home = {0, 0};
            DWORD cellCount = static_cast<DWORD>(csbi.dwSize.X * csbi.dwSize.Y);
            FillConsoleOutputCharacter(hOut, ' ', cellCount, home, &written);
            FillConsoleOutputAttribute(hOut, csbi.wAttributes, cellCount, home, &written);
            SetConsoleCursorPosition(hOut, home);
        }
    }
#else
    cout << "\033[2J\033[H" << flush;
#endif
}

string fitToWidth(const string &text, int width)
{
    if (width <= 0)
        return "";
    if (static_cast<int>(text.size()) <= width)
        return text;
    return text.substr(0, width);
}

string centerText(const string &text, int width)
{
    string fitted = fitToWidth(text, width);
    int padding = width - static_cast<int>(fitted.size());
    int left = padding / 2;
    int right = padding - left;
    return string(left, ' ') + fitted + string(right, ' ');
}

string paddedLine(const string &text, int width)
{
    string line = fitToWidth("  " + text, width);
    if (static_cast<int>(line.size()) < width)
        line += string(width - static_cast<int>(line.size()), ' ');
    return line;
}

// Return one letter (A-Z, a-z, space) drawn in a 5 x 7 block font.
// Each returned string is exactly 5 characters wide.
vector<string> letterRows(char c)
{
    c = static_cast<char>(toupper(static_cast<unsigned char>(c)));

    auto mk = [](const string &r0, const string &r1, const string &r2,
                 const string &r3, const string &r4, const string &r5,
                 const string &r6) -> vector<string>
    {
        return {r0, r1, r2, r3, r4, r5, r6};
    };

    switch (c)
    {
    case 'L': return mk("#####", "#    ", "#    ", "#    ", "#    ", "#    ", "#####");
    case 'I': return mk("#####", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "#####");
    case 'B': return mk("#### ", "#   #", "#### ", "#   #", "#   #", "#   #", "#### ");
    case 'R': return mk("#### ", "#   #", "#### ", "#  # ", "#   #", "#   #", "#### ");
    case 'A': return mk("  #  ", " # # ", "#   #", "#####", "#   #", "#   #", "#   #");
    case 'Y': return mk("#   #", "#   #", " # # ", "  #  ", "  #  ", "  #  ", "  #  ");
    case 'M': return mk("#   #", "##  #", "# # #", "#  ##", "#   #", "#   #", "#   #");
    case 'N': return mk("#   #", "##  #", "# # #", "#  ##", "#   #", "#   #", "#   #");
    case 'E': return mk("#####", "#    ", "#    ", "#### ", "#    ", "#    ", "#####");
    case 'G': return mk(" ####", "#    ", "#    ", "#  ##", "#   #", "#   #", " ####");
    case 'T': return mk("#####", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ");
    case 'S': return mk(" ####", "#    ", "#    ", " ####", "    #", "    #", " ####");
    default:  return mk("     ", "     ", "     ", "     ", "     ", "     ", "     ");
    }
}

// Render text in the big block font, with one space between letters.
vector<string> bigFontRows(const string &text)
{
    vector<string> result(7, "");

    for (size_t i = 0; i < text.size(); i++)
    {
        vector<string> letter = letterRows(text[i]);
        for (int r = 0; r < 7; r++)
        {
            if (i > 0)
                result[r] += " ";
            result[r] += letter[r];
        }
    }

    return result;
}

// Show the opening (welcome) screen, sized to fit the visible terminal
// without scrolling. On shorter terminals it uses a compact version.
void showOpeningScreen()
{
    clearScreen();

    TerminalSize size = getTerminalSize();
    int width = size.width > 4 ? min(size.width - 2, 60) : size.width;
    if (width < 1)
        width = 1;

    // ANSI color codes (work on Linux/macOS and on modern Windows terminals;
    // clearScreen() enables virtual-terminal processing on Windows).
    const string BOLD = "\033[1m";
    const string RESET = "\033[0m";
    const string CYAN = "\033[96m";
    const string YELLOW = "\033[93m";
    const string GREEN = "\033[92m";
    const string WHITE = "\033[97m";

    // Big, colorful title, stacked so it fits within the screen width.
    cout << BOLD << CYAN;
    for (const char *word : {"LIBRARY", "MANAGEMENT", "SYSTEM"})
    {
        vector<string> rows = bigFontRows(string(word));

        bool fits = true;
        for (const string &line : rows)
        {
            if (static_cast<int>(line.size()) > width)
            {
                fits = false;
                break;
            }
        }

        if (fits)
        {
            for (const string &line : rows)
                cout << centerText(line, width) << "\n";
        }
        else
        {
            cout << centerText(word, width) << "\n";
        }
    }
    cout << RESET << "\n";

    cout << YELLOW << centerText("Welcome!", width) << RESET << "\n\n";

    string border(width, '=');
    cout << CYAN << border << RESET << "\n";

    if (size.height >= 11)
    {
        cout << GREEN;
        cout << paddedLine("Books: add and list books", width) << "\n";
        cout << paddedLine("Patrons: register and view fees", width) << "\n";
        cout << paddedLine("Rentals: rent, return, and bookings", width) << "\n";
        cout << paddedLine("Sales: sell books and pay fees", width) << "\n";
        cout << paddedLine("Reports: history and revenue", width) << "\n";
        cout << RESET;
    }

    cout << CYAN << border << RESET << "\n";

    if (size.height >= 8)
        cout << WHITE << centerText("Press Enter to continue...", width) << RESET << "\n";

    cout << flush;
}

// Read one whole line. If input ends (for example, piped input is
// exhausted), exit cleanly instead of looping forever.
string readRawLine()
{
    string line;
    if (!std::getline(cin, line))
    {
        cout << "\nEnd of input. Exiting program.\n";
        exit(0);
    }
    return line;
}

string trimText(const string &text)
{
    size_t first = text.find_first_not_of(" \t\r");
    if (first == string::npos)
        return "";

    size_t last = text.find_last_not_of(" \t\r");
    return text.substr(first, last - first + 1);
}

string readLine(const string &prompt)
{
    cout << prompt << flush;
    return trimText(readRawLine());
}

bool tryReadInt(const string &prompt, int &value)
{
    string text = readLine(prompt);
    if (text.empty())
        return false;

    try
    {
        size_t used = 0;
        value = stoi(text, &used);
        return used == text.size();
    }
    catch (...)
    {
        return false;
    }
}

int readInt(const string &prompt)
{
    int value = 0;
    while (!tryReadInt(prompt, value))
        cout << "Invalid number. Please try again.\n";
    return value;
}

int readNonNegativeInt(const string &prompt)
{
    while (true)
    {
        int value = readInt(prompt);
        if (value >= 0)
            return value;
        cout << "Please enter a value of 0 or more.\n";
    }
}

void waitForEnter(const string &prompt = "Press Enter to continue...")
{
    cout << "\n" << prompt << flush;
    readRawLine();
}

struct ScreenLayout
{
    TerminalSize size;
    int width;
};

// Clear the screen, then draw a titled header sized to the terminal.
ScreenLayout beginScreen(const string &title)
{
    clearScreen();

    ScreenLayout screen;
    screen.size = getTerminalSize();
    screen.width = screen.size.width > 4
                       ? min(screen.size.width - 2, 60)
                       : max(1, screen.size.width);

    cout << string(screen.width, '=') << "\n";
    cout << centerText(title, screen.width) << "\n";
    cout << string(screen.width, '=') << "\n";
    return screen;
}

void printScreenLine(const ScreenLayout &screen, const string &text)
{
    cout << fitToWidth(text, screen.width) << "\n";
}

// Show lines one page at a time so long lists never scroll the screen.
void paginateLines(const vector<string> &items, const string &title)
{
    vector<string> safeItems = items;
    if (safeItems.empty())
        safeItems.push_back("No records found.");

    size_t page = 0;
    while (true)
    {
        ScreenLayout screen = beginScreen(title);
        int rowsPerPage = max(1, screen.size.height - 6);
        size_t totalPages = (safeItems.size() + rowsPerPage - 1) / rowsPerPage;

        if (page >= totalPages)
            page = totalPages - 1;

        size_t start = page * rowsPerPage;
        size_t end = min(safeItems.size(), start + static_cast<size_t>(rowsPerPage));

        for (size_t i = start; i < end; i++)
            printScreenLine(screen, safeItems[i]);

        cout << "Page " << page + 1 << " of " << totalPages << "\n";

        if (page + 1 >= totalPages)
        {
            waitForEnter();
            return;
        }

        string answer = readLine("Press Enter for next page, or Q to quit: ");
        if (answer == "q" || answer == "Q")
            return;

        page++;
    }
}

Genre readGenre()
{
    cout << "Genre:\n";
    cout << "  1. Fiction\n";
    cout << "  2. Nonfiction\n";
    cout << "  3. Periodical\n";
    cout << "  4. Biography\n";
    cout << "  5. Children\n";

    while (true)
    {
        int choice = readInt("Genre (1-5): ");
        switch (choice)
        {
        case 1:
            return Genre::fiction;
        case 2:
            return Genre::nonfiction;
        case 3:
            return Genre::periodical;
        case 4:
            return Genre::biography;
        case 5:
            return Genre::children;
        default:
            cout << "Invalid genre. Please enter a number from 1 to 5.\n";
        }
    }
}

Date readDate(const string &label)
{
    cout << label << "\n";
    while (true)
    {
        int day = readInt(" Day (1-31): ");
        int month = readInt(" Month (1-12): ");
        int year = readInt(" Year: ");
        if (day >= 1 && day <= 31 && month >= 1 && month <= 12 && year >= 1)
            return Date(day, month, year);

        cout << "Invalid date. Please try again.\n";
    }
}

bool readYesNo(const string &prompt)
{
    while (true)
    {
        string answer = readLine(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "YES")
            return true;
        if (answer == "n" || answer == "N" || answer == "no" || answer == "NO")
            return false;

        cout << "Please enter y or n.\n";
    }
}

void showBookList(const Library &library)
{
    vector<string> items;
    for (const Book &book : library.books())
    {
        stringstream line;
        line << book.isbn() << " | " << book.title() << " by " << book.author()
             << " | " << genreName(book.genre())
             << " | Copies " << book.availableCopies() << "/" << book.totalCopies()
             << " | Rent " << book.rentalFee()
             << " | Sale " << book.salePrice()
             << " | Damage " << book.damageFee();
        items.push_back(line.str());
    }

    paginateLines(items, "BOOK LIST");
}

void showPatronList(const Library &library)
{
    vector<string> items;
    for (const Patron &patron : library.patrons())
    {
        stringstream line;
        line << patron.name() << " [" << patron.cardNumber() << "]"
             << " | Fees owed: " << patron.owedFees();
        items.push_back(line.str());
    }

    paginateLines(items, "PATRON LIST");
}

void showTransactionList(const Library &library)
{
    vector<string> items;
    for (const Transaction &transaction : library.transactions())
    {
        stringstream line;
        line << transaction;
        items.push_back(line.str());
    }

    paginateLines(items, "TRANSACTION HISTORY");
}

void showDebtors(const Library &library)
{
    vector<string> names = library.patronsWithFees();
    if (names.empty())
        names.push_back("No patrons owe fees.");

    paginateLines(names, "PATRONS WHO OWE FEES");
}

void showRevenueReport(const Library &library)
{
    int totalCopies = 0;
    int availableCopies = 0;
    int activeBookings = 0;
    int outstandingFees = 0;

    for (const Book &book : library.books())
    {
        totalCopies += book.totalCopies();
        availableCopies += book.availableCopies();
        activeBookings += library.activeBookingCount(book.isbn());
    }
    for (const Patron &patron : library.patrons())
        outstandingFees += patron.owedFees();

    vector<string> items;
    items.push_back("Collected revenue: " + to_string(library.totalRevenue()));
    items.push_back("Outstanding patron fees: " + to_string(outstandingFees));
    items.push_back("Books in catalogue: " + to_string(library.books().size()));
    items.push_back("Total copies owned: " + to_string(totalCopies));
    items.push_back("Copies available: " + to_string(availableCopies));
    items.push_back("Copies rented out: " + to_string(totalCopies - availableCopies));
    items.push_back("Active bookings: " + to_string(activeBookings));
    items.push_back("Patrons registered: " + to_string(library.patrons().size()));
    items.push_back("Transactions recorded: " + to_string(library.transactions().size()));

    paginateLines(items, "REVENUE REPORT");
}

void addBookScreen(Library &library)
{
    beginScreen("ADD A BOOK");

    string isbn = readLine("ISBN: ");
    string title = readLine("Title: ");
    string author = readLine("Author: ");
    int year = readInt("Copyright year: ");
    Genre genre = readGenre();
    int rentalFee = readNonNegativeInt("Rental fee: ");
    int salePrice = readNonNegativeInt("Sale price: ");
    int damageFee = readNonNegativeInt("Damage fee: ");

    int copies = 0;
    while (copies <= 0)
    {
        copies = readInt("Number of copies: ");
        if (copies <= 0)
            cout << "A book must have at least one copy.\n";
    }

    Book book(isbn, title, author, year, genre, rentalFee, salePrice, damageFee, copies);
    if (library.addBook(book))
        cout << "Book added: \"" << title << "\"\n";

    waitForEnter();
}

void addPatronScreen(Library &library)
{
    beginScreen("ADD A PATRON");

    string name = readLine("Name: ");
    string cardNumber = readLine("Card number: ");
    int fees = readNonNegativeInt("Fees owed (0 if none): ");

    Patron patron(name, cardNumber, fees);
    if (library.addPatron(patron))
        cout << "Patron added: " << name << " [" << cardNumber << "]\n";

    waitForEnter();
}

void rentBookScreen(Library &library)
{
    beginScreen("RENT A BOOK");

    string isbn = readLine("ISBN: ");
    string cardNumber = readLine("Card number: ");
    Date date = readDate("Rental date:");

    library.checkOutBook(isbn, cardNumber, date);
    waitForEnter();
}

void returnBookScreen(Library &library)
{
    beginScreen("RETURN A BOOK");

    string isbn = readLine("ISBN: ");
    string cardNumber = readLine("Card number: ");
    Date date = readDate("Return date:");
    bool damaged = readYesNo("Was the book damaged?");

    library.checkInBook(isbn, cardNumber, date, damaged);
    waitForEnter();
}

void makeBookingScreen(Library &library)
{
    beginScreen("MAKE A BOOKING");

    string isbn = readLine("ISBN: ");
    string cardNumber = readLine("Card number: ");
    Date date = readDate("Booking date:");

    library.makeBooking(isbn, cardNumber, date);
    waitForEnter();
}

void cancelBookingScreen(Library &library)
{
    beginScreen("CANCEL A BOOKING");

    string isbn = readLine("ISBN: ");
    string cardNumber = readLine("Card number: ");
    Date date = readDate("Cancellation date:");

    library.cancelBooking(isbn, cardNumber, date);
    waitForEnter();
}

void sellBookScreen(Library &library)
{
    beginScreen("SELL A BOOK");

    string isbn = readLine("ISBN: ");
    string cardNumber = readLine("Card number: ");
    Date date = readDate("Sale date:");

    library.sellBook(isbn, cardNumber, date);
    waitForEnter();
}

void payFeesScreen(Library &library)
{
    beginScreen("PAY FEES");

    string cardNumber = readLine("Card number: ");
    int amount = readInt("Amount to pay: ");
    Date date = readDate("Payment date:");

    library.payFees(cardNumber, amount, date);
    waitForEnter();
}

void booksMenu(Library &library)
{
    while (true)
    {
        ScreenLayout screen = beginScreen("BOOKS");
        printScreenLine(screen, "  1. Add a book");
        printScreenLine(screen, "  2. List books");
        printScreenLine(screen, "  0. Back to main menu");

        int choice = readInt("Choose an option: ");
        if (choice == 0)
            return;
        else if (choice == 1)
            addBookScreen(library);
        else if (choice == 2)
            showBookList(library);
        else
        {
            cout << "Invalid option. Please choose 0, 1, or 2.\n";
            waitForEnter();
        }
    }
}

void patronsMenu(Library &library)
{
    while (true)
    {
        ScreenLayout screen = beginScreen("PATRONS");
        printScreenLine(screen, "  1. Add a patron");
        printScreenLine(screen, "  2. List patrons");
        printScreenLine(screen, "  3. Patrons who owe fees");
        printScreenLine(screen, "  0. Back to main menu");

        int choice = readInt("Choose an option: ");
        if (choice == 0)
            return;
        else if (choice == 1)
            addPatronScreen(library);
        else if (choice == 2)
            showPatronList(library);
        else if (choice == 3)
            showDebtors(library);
        else
        {
            cout << "Invalid option. Please choose 0, 1, 2, or 3.\n";
            waitForEnter();
        }
    }
}

void rentalsMenu(Library &library)
{
    while (true)
    {
        ScreenLayout screen = beginScreen("RENTALS AND BOOKINGS");
        printScreenLine(screen, "  1. Rent a book");
        printScreenLine(screen, "  2. Return a book");
        printScreenLine(screen, "  3. Make a booking");
        printScreenLine(screen, "  4. Cancel a booking");
        printScreenLine(screen, "  0. Back to main menu");

        int choice = readInt("Choose an option: ");
        if (choice == 0)
            return;
        else if (choice == 1)
            rentBookScreen(library);
        else if (choice == 2)
            returnBookScreen(library);
        else if (choice == 3)
            makeBookingScreen(library);
        else if (choice == 4)
            cancelBookingScreen(library);
        else
        {
            cout << "Invalid option. Please choose 0, 1, 2, 3, or 4.\n";
            waitForEnter();
        }
    }
}

void salesPaymentsMenu(Library &library)
{
    while (true)
    {
        ScreenLayout screen = beginScreen("SALES AND PAYMENTS");
        printScreenLine(screen, "  1. Sell a book");
        printScreenLine(screen, "  2. Pay fees");
        printScreenLine(screen, "  0. Back to main menu");

        int choice = readInt("Choose an option: ");
        if (choice == 0)
            return;
        else if (choice == 1)
            sellBookScreen(library);
        else if (choice == 2)
            payFeesScreen(library);
        else
        {
            cout << "Invalid option. Please choose 0, 1, or 2.\n";
            waitForEnter();
        }
    }
}

void reportsMenu(Library &library)
{
    while (true)
    {
        ScreenLayout screen = beginScreen("REPORTS");
        printScreenLine(screen, "  1. Transaction history");
        printScreenLine(screen, "  2. Revenue report");
        printScreenLine(screen, "  0. Back to main menu");

        int choice = readInt("Choose an option: ");
        if (choice == 0)
            return;
        else if (choice == 1)
            showTransactionList(library);
        else if (choice == 2)
            showRevenueReport(library);
        else
        {
            cout << "Invalid option. Please choose 0, 1, or 2.\n";
            waitForEnter();
        }
    }
}

void runMainMenu(Library &library)
{
    while (true)
    {
        ScreenLayout screen = beginScreen("MAIN MENU");
        printScreenLine(screen, "  1. Books");
        printScreenLine(screen, "  2. Patrons");
        printScreenLine(screen, "  3. Rentals and bookings");
        printScreenLine(screen, "  4. Sales and payments");
        printScreenLine(screen, "  5. Reports");
        printScreenLine(screen, "  0. Exit");

        int choice = readInt("Choose an option: ");
        if (choice == 0)
            return;
        else if (choice == 1)
            booksMenu(library);
        else if (choice == 2)
            patronsMenu(library);
        else if (choice == 3)
            rentalsMenu(library);
        else if (choice == 4)
            salesPaymentsMenu(library);
        else if (choice == 5)
            reportsMenu(library);
        else
        {
            cout << "Invalid option. Please choose 0 to 5.\n";
            waitForEnter();
        }
    }
}

int main()
{
    Library library;

    showOpeningScreen();
    readRawLine(); // Opening screen already asks the user to press Enter.

    runMainMenu(library);

    clearScreen();
    cout << "Thank you for using the Library Management System.\n";
    return 0;
}
