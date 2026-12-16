# Library Management System (C++ OOP Project)

A console-based library system written in C++17. Librarians manage the catalogue and members;
members search, borrow and return items; overdue items produce fines.

## Build and run
```bash
make            # builds the executable "library"
./library       # run (first run loads demo data; data is saved to library_data.txt on exit)
make clean
```
Or without make: `g++ -std=c++17 -Isrc src/*.cpp -o library`

## Quick demo
- Choose **2 (Member)**, enter member ID `1`, borrow items, then return with "Days kept" = 20 to see a fine.
- Choose **1 (Librarian)** to add/remove items, register members and list loans.

## Class structure
| Class | Role |
|---|---|
| `Person` (abstract) | Base: id, name, email, pure virtual `displayInfo()` |
| `Member`, `Librarian` | Derived from Person |
| `Item` (abstract) | Base: id, title, availability, virtual loan period / fine rules |
| `Book`, `Magazine`, `DVD` | Derived from Item, override loan period and fines |
| `Date` | Calendar date with overloaded `-`, `+`, `<`, `==`, `<<` |
| `Loan` | Links Member and Item; **has** three `Date` objects |
| `Library` | Controller; owns `vector<Item*>`, `vector<Member*>`, `vector<Loan*>` |
| `Exceptions.h` | `LibraryException` and derived exceptions |

## OOP concepts used
Classes/objects, encapsulation (private data + getters), constructors/destructors
(`Library::~Library` frees all owned objects), inheritance, polymorphism (virtual functions
and overriding), composition (`Loan` has `Date`s, `Library` has collections), operator
overloading (`Date`, `Item::operator==`), pointers (`Item*` polymorphic storage), exception
handling (custom exception hierarchy with try/catch), modular design (one .h/.cpp per class).

## Team contributions
| Member | Classes / files |
|---|---|
| [Member 1] | Person, Member, Librarian |
| [Member 2] | Item, Book, Magazine, DVD |
| [Member 3] | Date, Loan |
| [Member 4] | Library (incl. file save/load) |
| [Member 5] | main.cpp, Exceptions.h, README, testing |
