/*
 * ╔══════════════════════════════════════════════════════════╗
 * ║         LIBRARY MANAGEMENT SYSTEM  — C++                 ║
 * ║   OOP + File Handling | Issue, Return, Search             ║
 * ╚══════════════════════════════════════════════════════════╝
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

const string BOOKS_FILE   = "books.dat";
const string MEMBERS_FILE = "members.dat";
const string BORROW_FILE  = "borrowings.dat";

void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// ═══════════════════════════════════════════════════════════
// ─── Book Class ────────────────────────────────────────────
// ═══════════════════════════════════════════════════════════
class Book {
private:
    int    bookId;
    string title;
    string author;
    string genre;
    bool   available;

public:
    Book() : bookId(0), available(true) {}
    Book(int id, string t, string a, string g, bool avail = true)
        : bookId(id), title(t), author(a), genre(g), available(avail) {}

    int    getBookId()   const { return bookId; }
    string getTitle()    const { return title; }
    string getAuthor()   const { return author; }
    string getGenre()    const { return genre; }
    bool   isAvailable() const { return available; }

    void setAvailable(bool status) { available = status; }

    void display() const {
        cout << "  │ " << left
             << setw(5)  << bookId
             << setw(28) << title.substr(0, 26)
             << setw(20) << author.substr(0, 18)
             << setw(5)  << (available ? "Yes" : "No ")
             << " │\n";
    }

    string serialize() const {
        ostringstream oss;
        oss << bookId << "," << title << "," << author << ","
            << genre << "," << (available ? 1 : 0);
        return oss.str();
    }

    static Book deserialize(const string& line) {
        istringstream iss(line);
        string token;
        int id; string t, a, g; bool av;

        getline(iss, token, ','); id = stoi(token);
        getline(iss, token, ','); t  = token;
        getline(iss, token, ','); a  = token;
        getline(iss, token, ','); g  = token;
        getline(iss, token, ','); av = stoi(token);

        return Book(id, t, a, g, av);
    }
};

// ═══════════════════════════════════════════════════════════
// ─── Member Class ──────────────────────────────────────────
// ═══════════════════════════════════════════════════════════
class Member {
private:
    int    memberId;
    string name;
    string contact;

public:
    Member() : memberId(0) {}
    Member(int id, string n, string c)
        : memberId(id), name(n), contact(c) {}

    int    getMemberId() const { return memberId; }
    string getName()     const { return name; }
    string getContact()  const { return contact; }

    void display() const {
        cout << "  │ " << left
             << setw(6)  << memberId
             << setw(24) << name.substr(0, 22)
             << setw(20) << contact.substr(0, 18)
             << " │\n";
    }

    string serialize() const {
        return to_string(memberId) + "," + name + "," + contact;
    }

    static Member deserialize(const string& line) {
        istringstream iss(line);
        string token;
        int id; string n, c;

        getline(iss, token, ','); id = stoi(token);
        getline(iss, token, ','); n  = token;
        getline(iss, token, ','); c  = token;

        return Member(id, n, c);
    }
};

// ═══════════════════════════════════════════════════════════
// ─── Borrowing Record ──────────────────────────────────────
// ═══════════════════════════════════════════════════════════
struct Borrowing {
    int    memberId;
    int    bookId;
    string issueDate;
    string returnDate; // empty if not returned

    string serialize() const {
        return to_string(memberId) + "," + to_string(bookId) + ","
               + issueDate + "," + returnDate;
    }

    static Borrowing deserialize(const string& line) {
        Borrowing b;
        istringstream iss(line);
        string token;

        getline(iss, token, ','); b.memberId   = stoi(token);
        getline(iss, token, ','); b.bookId     = stoi(token);
        getline(iss, token, ','); b.issueDate  = token;
        getline(iss, token, ','); b.returnDate = token;

        return b;
    }
};

// ═══════════════════════════════════════════════════════════
// ─── Library System ────────────────────────────────────────
// ═══════════════════════════════════════════════════════════
class Library {
private:
    vector<Book>      books;
    vector<Member>    members;
    vector<Borrowing> borrowings;

    // ── File helpers ─────────────────────────────────────
    template<typename T>
    static vector<T> loadFile(const string& fname) {
        vector<T> items;
        ifstream fin(fname);
        string line;
        while (getline(fin, line))
            if (!line.empty())
                items.push_back(T::deserialize(line));
        return items;
    }

    template<typename T>
    static void saveFile(const string& fname, const vector<T>& items) {
        ofstream fout(fname, ios::trunc);
        for (const auto& item : items)
            fout << item.serialize() << "\n";
    }

    void saveBorrowings() const {
        ofstream fout(BORROW_FILE, ios::trunc);
        for (const auto& b : borrowings)
            fout << b.serialize() << "\n";
    }

    vector<Borrowing> loadBorrowings() {
        vector<Borrowing> items;
        ifstream fin(BORROW_FILE);
        string line;
        while (getline(fin, line))
            if (!line.empty())
                items.push_back(Borrowing::deserialize(line));
        return items;
    }

    int nextBookId() const {
        int mx = 1000;
        for (const auto& b : books) mx = max(mx, b.getBookId());
        return mx + 1;
    }

    int nextMemberId() const {
        int mx = 100;
        for (const auto& m : members) mx = max(mx, m.getMemberId());
        return mx + 1;
    }

    Book* findBook(int id) {
        auto it = find_if(books.begin(), books.end(),
                          [id](const Book& b) { return b.getBookId() == id; });
        return (it != books.end()) ? &(*it) : nullptr;
    }

    Member* findMember(int id) {
        auto it = find_if(members.begin(), members.end(),
                          [id](const Member& m) { return m.getMemberId() == id; });
        return (it != members.end()) ? &(*it) : nullptr;
    }

public:
    Library() {
        books      = loadFile<Book>(BOOKS_FILE);
        members    = loadFile<Member>(MEMBERS_FILE);
        borrowings = loadBorrowings();
    }

    // ── Book Operations ──────────────────────────────────
    void addBook() {
        string title, author, genre;
        clearInput();
        cout << "\n  ── Add New Book ──\n";
        cout << "  Title  : "; getline(cin, title);
        cout << "  Author : "; getline(cin, author);
        cout << "  Genre  : "; getline(cin, genre);

        books.emplace_back(nextBookId(), title, author, genre);
        saveFile(BOOKS_FILE, books);
        cout << "  ✔ Book added! ID: " << books.back().getBookId() << "\n";
    }

    void displayBooks() const {
        if (books.empty()) { cout << "\n  No books found.\n"; return; }
        cout << "\n  ┌" << string(60, '─') << "┐\n";
        cout << "  │ " << left
             << setw(5)  << "ID"
             << setw(28) << "Title"
             << setw(20) << "Author"
             << setw(5)  << "Avail" << " │\n";
        cout << "  ├" << string(60, '─') << "┤\n";
        for (const auto& b : books) b.display();
        cout << "  └" << string(60, '─') << "┘\n";
        cout << "  Total: " << books.size() << " book(s)\n";
    }

    // ── Member Operations ────────────────────────────────
    void addMember() {
        string name, contact;
        clearInput();
        cout << "\n  ── Add New Member ──\n";
        cout << "  Name    : "; getline(cin, name);
        cout << "  Contact : "; getline(cin, contact);

        members.emplace_back(nextMemberId(), name, contact);
        saveFile(MEMBERS_FILE, members);
        cout << "  ✔ Member added! ID: " << members.back().getMemberId() << "\n";
    }

    void displayMembers() const {
        if (members.empty()) { cout << "\n  No members found.\n"; return; }
        cout << "\n  ┌" << string(52, '─') << "┐\n";
        cout << "  │ " << left
             << setw(6)  << "ID"
             << setw(24) << "Name"
             << setw(20) << "Contact" << " │\n";
        cout << "  ├" << string(52, '─') << "┤\n";
        for (const auto& m : members) m.display();
        cout << "  └" << string(52, '─') << "┘\n";
    }

    // ── Issue Book ───────────────────────────────────────
    void issueBook() {
        int memberId, bookId;
        cout << "\n  ── Issue Book ──\n";
        cout << "  Enter Member ID : "; cin >> memberId;
        cout << "  Enter Book ID   : "; cin >> bookId;

        Member* m = findMember(memberId);
        Book*   b = findBook(bookId);

        if (!m) { cout << "  ✘ Member not found.\n"; return; }
        if (!b) { cout << "  ✘ Book not found.\n";   return; }
        if (!b->isAvailable()) { cout << "  ✘ Book is already issued.\n"; return; }

        b->setAvailable(false);
        saveFile(BOOKS_FILE, books);

        Borrowing rec;
        rec.memberId   = memberId;
        rec.bookId     = bookId;
        rec.issueDate  = "22-Jun-2026"; // static for demo; use ctime for live date
        rec.returnDate = "";
        borrowings.push_back(rec);
        saveBorrowings();

        cout << "  ✔ Book \"" << b->getTitle() << "\" issued to " << m->getName() << "\n";
    }

    // ── Return Book ──────────────────────────────────────
    void returnBook() {
        int memberId, bookId;
        cout << "\n  ── Return Book ──\n";
        cout << "  Enter Member ID : "; cin >> memberId;
        cout << "  Enter Book ID   : "; cin >> bookId;

        // Find open borrowing
        auto it = find_if(borrowings.begin(), borrowings.end(),
                          [memberId, bookId](const Borrowing& br) {
                              return br.memberId == memberId &&
                                     br.bookId   == bookId   &&
                                     br.returnDate.empty();
                          });

        if (it == borrowings.end()) {
            cout << "  ✘ No active borrowing record found.\n";
            return;
        }

        it->returnDate = "22-Jun-2026";
        saveBorrowings();

        Book* b = findBook(bookId);
        if (b) {
            b->setAvailable(true);
            saveFile(BOOKS_FILE, books);
            cout << "  ✔ Book \"" << b->getTitle() << "\" returned successfully.\n";
        }
    }

    // ── Search ───────────────────────────────────────────
    void searchBooks() {
        clearInput();
        string keyword;
        cout << "\n  Search by (title/author): "; getline(cin, keyword);
        string kw = toLower(keyword);

        bool found = false;
        cout << "\n  ┌" << string(60, '─') << "┐\n";
        cout << "  │ " << left
             << setw(5)  << "ID"
             << setw(28) << "Title"
             << setw(20) << "Author"
             << setw(5)  << "Avail" << " │\n";
        cout << "  ├" << string(60, '─') << "┤\n";

        for (const auto& b : books) {
            if (toLower(b.getTitle()).find(kw)  != string::npos ||
                toLower(b.getAuthor()).find(kw) != string::npos) {
                b.display();
                found = true;
            }
        }
        cout << "  └" << string(60, '─') << "┘\n";
        if (!found) cout << "  No books matched \"" << keyword << "\"\n";
    }

    // ── Borrowing Records ────────────────────────────────
    void viewBorrowings() const {
        if (borrowings.empty()) { cout << "\n  No borrowing records.\n"; return; }
        cout << "\n  ── Borrowing Records ──\n";
        cout << "  " << left
             << setw(10) << "MemberID"
             << setw(10) << "BookID"
             << setw(14) << "Issue Date"
             << setw(14) << "Return Date" << "\n";
        cout << "  " << string(48, '-') << "\n";
        for (const auto& br : borrowings) {
            cout << "  " << left
                 << setw(10) << br.memberId
                 << setw(10) << br.bookId
                 << setw(14) << br.issueDate
                 << setw(14) << (br.returnDate.empty() ? "Pending" : br.returnDate)
                 << "\n";
        }
    }
};

// ─── Menu ─────────────────────────────────────────────────
int main() {
    Library lib;
    int choice;

    do {
        cout << "\n╔══════════════════════════════╗\n";
        cout << "║   LIBRARY MANAGEMENT SYSTEM   ║\n";
        cout << "╠══════════════════════════════╣\n";
        cout << "║  1. Add Book                  ║\n";
        cout << "║  2. Display All Books         ║\n";
        cout << "║  3. Search Books              ║\n";
        cout << "║  4. Add Member                ║\n";
        cout << "║  5. Display All Members       ║\n";
        cout << "║  6. Issue Book                ║\n";
        cout << "║  7. Return Book               ║\n";
        cout << "║  8. View Borrowing Records    ║\n";
        cout << "║  0. Exit                      ║\n";
        cout << "╚══════════════════════════════╝\n";
        cout << "  Choice: "; cin >> choice;

        switch (choice) {
            case 1: lib.addBook();         break;
            case 2: lib.displayBooks();    break;
            case 3: lib.searchBooks();     break;
            case 4: lib.addMember();       break;
            case 5: lib.displayMembers();  break;
            case 6: lib.issueBook();       break;
            case 7: lib.returnBook();      break;
            case 8: lib.viewBorrowings();  break;
            case 0: cout << "\n  Goodbye!\n"; break;
            default: cout << "  Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
