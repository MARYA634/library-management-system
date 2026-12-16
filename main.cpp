// main.cpp - console menu for the Library Management System.
#include "Book.h"
#include "DVD.h"
#include "Exceptions.h"
#include "Librarian.h"
#include "Library.h"
#include "Loan.h"
#include "Magazine.h"
#include "Member.h"
#include <iostream>
#include <string>

static const std::string DATA_FILE = "library_data.txt";

// ---------- input helpers (throw InvalidInputException on bad input) ----------
static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) throw LibraryException("Input closed");
    for (char& c : s) if (c == '|') c = '/';      // '|' is our file separator
    return s;
}

static std::string readNonEmpty(const std::string& prompt) {
    std::string s = readLine(prompt);
    if (s.empty()) throw InvalidInputException("This field cannot be empty");
    return s;
}

static int readInt(const std::string& prompt) {
    std::string s = readLine(prompt);
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) throw std::invalid_argument("extra");
        return v;
    } catch (const std::exception&) {
        throw InvalidInputException("Please enter a whole number");
    }
}

// ---------- demo data used on the very first run ----------
static void seedDemoData(Library& lib, const Librarian& staff) {
    staff.addItem(lib, new Book(lib.nextItemId(), "The C++ Programming Language", "Bjarne Stroustrup"));
    staff.addItem(lib, new Book(lib.nextItemId(), "Clean Code", "Robert C. Martin"));
    staff.addItem(lib, new Book(lib.nextItemId(), "Effective Modern C++", "Scott Meyers"));
    staff.addItem(lib, new Magazine(lib.nextItemId(), "National Geographic", "March 2026"));
    staff.addItem(lib, new DVD(lib.nextItemId(), "The Imitation Game", 114));
    staff.registerMember(lib, new Member(lib.nextMemberId(), "Aisha Al-Balushi", "aisha@example.com"));
    staff.registerMember(lib, new Member(lib.nextMemberId(), "Omar Al-Harthy", "omar@example.com"));
}

// ---------- librarian menu ----------
static void librarianMenu(Library& lib, const Librarian& staff) {
    while (true) {
        std::cout << "\n--- Librarian Menu ---\n"
                     "1. Add book\n2. Add magazine\n3. Add DVD\n4. Remove item\n"
                     "5. Register member\n6. List all items\n7. List members\n"
                     "8. List active loans\n9. Save data\n0. Back\n";
        try {
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            switch (choice) {
                case 1: case 2: case 3: {
                    std::string title = readNonEmpty("Title: ");
                    Item* item = nullptr;
                    if (choice == 1) item = new Book(lib.nextItemId(), title, readNonEmpty("Author: "));
                    else if (choice == 2) item = new Magazine(lib.nextItemId(), title, readNonEmpty("Issue (e.g. May 2026): "));
                    else {
                        int mins = readInt("Duration in minutes: ");
                        if (mins <= 0) throw InvalidInputException("Duration must be positive");
                        item = new DVD(lib.nextItemId(), title, mins);
                    }
                    try { staff.addItem(lib, item); }
                    catch (...) { delete item; throw; }
                    std::cout << "Added: "; item->displayInfo();
                    break;
                }
                case 4: staff.removeItem(lib, readInt("Item ID to remove: ")); std::cout << "Item removed.\n"; break;
                case 5: {
                    std::string name = readNonEmpty("Member name: ");
                    std::string email = readNonEmpty("Email: ");
                    Member* m = new Member(lib.nextMemberId(), name, email);
                    try { staff.registerMember(lib, m); }
                    catch (...) { delete m; throw; }
                    std::cout << "Registered. Member ID = " << m->getId() << "\n";
                    break;
                }
                case 6: lib.listItems(); break;
                case 7: lib.listMembers(); break;
                case 8: lib.listLoans(true); break;
                case 9: lib.saveToFile(DATA_FILE); std::cout << "Data saved.\n"; break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

// ---------- member menu ----------
static void memberMenu(Library& lib) {
    Member* me = nullptr;
    try {
        me = lib.findMember(readInt("Enter your member ID: "));
    } catch (const LibraryException& e) {
        std::cout << "Error: " << e.what() << "\n";
        return;
    }
    std::cout << "Welcome, " << me->getName() << "!\n";
    while (true) {
        std::cout << "\n--- Member Menu ---\n"
                     "1. Search items\n2. List all items\n3. Borrow item\n"
                     "4. Return item\n5. My loans\n0. Back\n";
        try {
            int choice = readInt("Choice: ");
            if (choice == 0) return;
            switch (choice) {
                case 1: {
                    auto found = lib.searchItems(readNonEmpty("Search for: "));
                    if (found.empty()) std::cout << "No matches.\n";
                    for (const Item* i : found) i->displayInfo();
                    break;
                }
                case 2: lib.listItems(); break;
                case 3: {
                    Loan* loan = lib.borrowItem(me->getId(), readInt("Item ID to borrow: "));
                    std::cout << "Borrowed '" << loan->getItem()->getTitle() << "'. Due on " << loan->getDueDate() << ".\n";
                    break;
                }
                case 4: {
                    int itemId = readInt("Item ID to return: ");
                    Loan* loan = lib.findActiveLoan(itemId);
                    if (!loan) throw LibraryException("That item is not currently on loan");
                    if (loan->getMember()->getId() != me->getId())
                        throw LibraryException("That item was borrowed by another member");
                    int days = readInt("Days kept (0 = returning today; use e.g. 20 to test fines): ");
                    if (days < 0) throw InvalidInputException("Days cannot be negative");
                    Date when = (days > 0) ? loan->getBorrowDate() + days : Date();
                    double fine = lib.returnItem(itemId, when);
                    std::cout << "Returned. Fine: " << Item::formatMoney(fine) << "\n";
                    break;
                }
                case 5: lib.listMemberLoans(me->getId()); break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

int main() {
    Library lib("City Library");
    Librarian staff(1, "Head Librarian", "librarian@example.com");

    try {
        if (!lib.loadFromFile(DATA_FILE)) {
            std::cout << "No saved data found - loading demo data.\n";
            seedDemoData(lib, staff);
        } else {
            std::cout << "Saved data loaded.\n";
        }
    } catch (const LibraryException& e) {
        std::cout << "Warning: could not load data file (" << e.what() << ")\n";
    }

    std::cout << "=== Welcome to the " << lib.getName() << " Management System ===\n";
    try {
        while (true) {
            std::cout << "\n=== Main Menu ===\n1. Librarian\n2. Member\n0. Save and exit\n";
            try {
                int choice = readInt("Choice: ");
                if (choice == 0) break;
                if (choice == 1) librarianMenu(lib, staff);
                else if (choice == 2) memberMenu(lib);
                else std::cout << "Invalid choice.\n";
            } catch (const InvalidInputException& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        }
        lib.saveToFile(DATA_FILE);
        std::cout << "Data saved. Goodbye!\n";
    } catch (const LibraryException& e) {   // e.g. input stream closed
        std::cout << "\n" << e.what() << " - exiting.\n";
        try { lib.saveToFile(DATA_FILE); } catch (...) {}
    }
    return 0;   // ~Library() frees every Item, Member and Loan
}
