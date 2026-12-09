#include <algorithm>
#include <iostream>
#include <string>
#include <sys/ioctl.h>
#include <unistd.h>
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

    return size;
}

// Clear the visible screen and move the cursor back to the top-left.
void clearScreen()
{
    cout << "\033[2J\033[H" << flush;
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

// Show the opening (welcome) screen, sized to fit the visible terminal
// without scrolling. On shorter terminals it uses a compact version.
void showOpeningScreen()
{
    clearScreen();

    TerminalSize size = getTerminalSize();
    int width = size.width > 4 ? min(size.width - 2, 60) : size.width;
    if (width < 1)
        width = 1;

    string title = "LIBRARY MANAGEMENT SYSTEM";
    if (static_cast<int>(title.size()) > width)
        title = "LIBRARY SYSTEM";
    if (static_cast<int>(title.size()) > width)
        title = "LIBRARY";

    string border(width, '=');
    vector<string> lines;

    lines.push_back(border);
    lines.push_back(centerText(title, width));
    lines.push_back(border);
    lines.push_back(centerText("Welcome!", width));

    if (size.height >= 10)
    {
        lines.push_back(string(width, '-'));
        lines.push_back(paddedLine("Books: add and list books", width));
        lines.push_back(paddedLine("Patrons: register and view fees", width));
        lines.push_back(paddedLine("Borrow/Return: rent and return books", width));
        lines.push_back(paddedLine("Transactions: view borrowing history", width));
    }

    lines.push_back(border);

    if (static_cast<int>(lines.size()) > size.height)
        lines.resize(max(0, size.height));

    for (size_t i = 0; i < lines.size(); i++)
    {
        cout << lines[i];
        if (i + 1 < lines.size())
            cout << "\n";
    }
    cout << flush;
}

// Temporary demo main: will be replaced/extended when Transaction
// and Library are added. It only tests the Book and Patron classes.
int main()
{
    showOpeningScreen();
    cout << "\n\n";
    Book first("978-1", "The Example", "Jane Doe", 2020, Genre::fiction,
               5, 40, 15, 2);
    Book sameIsbn("978-1", "A Different Title", "Someone Else", 2021, Genre::nonfiction,
                  5, 40, 15, 1);
    Book other("978-2", "Real Facts", "John Smith", 2019, Genre::nonfiction,
               3, 25, 10, 1);

    cout << first << "\n\n";

    cout << "first == sameIsbn (same ISBN): "
         << (first == sameIsbn ? "true" : "false") << "\n";
    cout << "first == other (different ISBN): "
         << (first == other ? "true" : "false") << "\n";
    cout << "first != other (different ISBN): "
         << (first != other ? "true" : "false") << "\n";

    cout << "\nChecked out before checkOut(): "
         << (first.isCheckedOut() ? "yes" : "no") << "\n";
    cout << "Copies available before checkOut(): "
         << first.availableCopies() << "/" << first.totalCopies() << "\n";
    first.checkOut();
    cout << "Checked out after checkOut(): "
         << (first.isCheckedOut() ? "yes" : "no") << "\n";
    cout << "Copies available after checkOut(): "
         << first.availableCopies() << "/" << first.totalCopies() << "\n";
    first.checkIn();
    cout << "Checked out after checkIn(): "
         << (first.isCheckedOut() ? "yes" : "no") << "\n";
    cout << "Copies available after checkIn(): "
         << first.availableCopies() << "/" << first.totalCopies() << "\n";
    first.sellCopy();
    cout << "Copies after selling one copy: "
         << first.availableCopies() << "/" << first.totalCopies() << "\n";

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

    Date rentedOn(9, 1, 2026);
    Date dueOn = rentedOn.addMonths(1);
    Date returnedOn(12, 2, 2026);

    cout << "\nRented on: " << rentedOn << "\n";
    cout << "Due on (one month later): " << dueOn << "\n";
    cout << "Returned on: " << returnedOn << "\n";
    cout << "Days late: " << dueOn.daysUntil(returnedOn) << "\n";

    Transaction rental(first, alice, Activity::checkOut, rentedOn, dueOn, first.rentalFee());
    Transaction booking(other, bob, Activity::booking, rentedOn);
    Transaction sale(other, alice, Activity::sale, rentedOn, rentedOn, other.salePrice());
    Transaction payment(other, bob, Activity::payment, returnedOn, returnedOn, 25);

    cout << "\nTransactions:\n";
    cout << rental << "\n";
    cout << booking << "\n";
    cout << sale << "\n";
    cout << payment << "\n";

    Library library;
    Book dune("978-3", "Dune", "Frank Herbert", 1965, Genre::fiction,
              5, 40, 15, 2);
    Book duneMoreCopies("978-3", "Dune", "Frank Herbert", 1965, Genre::fiction,
                        5, 40, 15, 1);
    Patron carol("Carol", "C003", 0);
    Patron dave("Dave", "C004", 10);

    cout << "\nLibrary test:\n";
    library.addBook(dune);
    library.addBook(duneMoreCopies);
    library.addPatron(carol);
    library.addPatron(dave);
    bool duplicatePatronAdded = library.addPatron(carol);

    cout << "Books stored: " << library.books().size() << "\n";
    cout << "Dune copies (available/total): "
         << library.books()[0].availableCopies() << "/"
         << library.books()[0].totalCopies() << "\n";
    cout << "Patrons stored: " << library.patrons().size() << "\n";
    cout << "Duplicate patron added: "
         << (duplicatePatronAdded ? "yes" : "no") << "\n";
    cout << "Transactions stored: " << library.transactions().size() << "\n";
    cout << "Revenue collected: " << library.totalRevenue() << "\n";
    cout << "Patrons who owe fees:";
    for (const string &name : library.patronsWithFees())
        cout << " " << name;
    cout << "\n";

    cout << "\nRent test:\n";
    library.checkOutBook("978-3", "C003", rentedOn);
    library.checkOutBook("978-3", "C003", rentedOn);
    library.checkOutBook("978-3", "C003", rentedOn);
    library.checkOutBook("978-3", "C003", rentedOn);
    library.checkOutBook("978-3", "C004", rentedOn);
    library.checkOutBook("999", "C003", rentedOn);
    library.checkOutBook("978-3", "C999", rentedOn);

    cout << "Dune copies after rent test: "
         << library.books()[0].availableCopies() << "/"
         << library.books()[0].totalCopies() << "\n";
    cout << "Carol active rentals: " << library.activeRentalCount("C003") << "\n";
    cout << "Transactions stored: " << library.transactions().size() << "\n";
    cout << "Revenue collected: " << library.totalRevenue() << "\n";

    cout << "\nReturn test:\n";
    library.checkInBook("978-3", "C003", returnedOn, false);
    library.checkInBook("978-3", "C003", returnedOn, true);
    library.checkInBook("978-3", "C003", dueOn, false);
    library.checkInBook("978-3", "C004", dueOn, false);

    cout << "Dune copies after return test: "
         << library.books()[0].availableCopies() << "/"
         << library.books()[0].totalCopies() << "\n";
    cout << "Carol active rentals: " << library.activeRentalCount("C003") << "\n";
    cout << "Transactions stored: " << library.transactions().size() << "\n";
    cout << "Revenue collected: " << library.totalRevenue() << "\n";
    cout << "Patrons who owe fees:";
    for (const string &name : library.patronsWithFees())
        cout << " " << name;
    cout << "\n";

    Patron eve("Eve", "C005", 0);
    Patron frank("Frank", "C006", 0);
    Patron grace("Grace", "C007", 0);
    library.addPatron(eve);
    library.addPatron(frank);
    library.addPatron(grace);

    cout << "\nBooking test:\n";
    library.checkOutBook("978-3", "C005", rentedOn);
    library.checkOutBook("978-3", "C005", rentedOn);
    library.checkOutBook("978-3", "C006", rentedOn);
    library.makeBooking("978-3", "C007", rentedOn);
    library.makeBooking("978-3", "C007", rentedOn);
    library.makeBooking("978-3", "C004", rentedOn);
    library.checkOutBook("978-3", "C007", rentedOn);
    library.checkInBook("978-3", "C006", dueOn, false);
    library.checkOutBook("978-3", "C005", rentedOn);
    library.cancelBooking("978-3", "C007", dueOn);
    library.checkOutBook("978-3", "C007", rentedOn);
    library.cancelBooking("978-3", "C004", dueOn);
    library.checkOutBook("978-3", "C007", rentedOn);

    cout << "Dune copies after booking test: "
         << library.books()[0].availableCopies() << "/"
         << library.books()[0].totalCopies() << "\n";
    cout << "Grace active rentals: " << library.activeRentalCount("C007") << "\n";
    cout << "Active Dune bookings: " << library.activeBookingCount("978-3") << "\n";
    cout << "Transactions stored: " << library.transactions().size() << "\n";
    cout << "Revenue collected: " << library.totalRevenue() << "\n";

    Book foundation("978-4", "Foundation", "Isaac Asimov", 1951, Genre::fiction,
                    4, 25, 10, 2);
    library.addBook(foundation);

    cout << "\nSale test:\n";
    library.sellBook("978-4", "C005", rentedOn);
    library.sellBook("978-4", "C007", rentedOn);
    library.sellBook("978-4", "C005", rentedOn);
    library.sellBook("999", "C005", rentedOn);
    library.sellBook("978-4", "C999", rentedOn);

    cout << "Books stored: " << library.books().size() << "\n";
    cout << "Foundation copies after sale test: "
         << library.books()[1].availableCopies() << "/"
         << library.books()[1].totalCopies() << "\n";
    cout << "Transactions stored: " << library.transactions().size() << "\n";
    cout << "Revenue collected: " << library.totalRevenue() << "\n";

    cout << "\nPayment test:\n";
    library.payFees("C003", 21, returnedOn);
    library.payFees("C003", 1, returnedOn);
    library.payFees("C004", 5, returnedOn);
    library.payFees("C004", 6, returnedOn);
    library.payFees("C004", 5, returnedOn);
    library.payFees("C999", 1, returnedOn);

    cout << "Transactions stored: " << library.transactions().size() << "\n";
    cout << "Revenue collected: " << library.totalRevenue() << "\n";
    cout << "Patrons who owe fees:";
    for (const string &name : library.patronsWithFees())
        cout << " " << name;
    cout << "\n";

    return 0;
}
