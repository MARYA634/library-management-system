# Library Management System (C++ OOP Project)

A console-based library system written in C++17. Librarians manage the catalogue and members;
members search, borrow and return items; overdue items produce fines.

## Build and run

```bash
make
./library
make clean
```

Or compile manually:

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o library
./library
```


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

## Team Members and Contributions

| Member | Classes / Files | Responsibilities |
|---|---|---|
| Houd Al-Sibani | Person, Member, Librarian | Inheritance and user management |
| Marya Al-Busaidi | Item, Book, Magazine, DVD | Polymorphism, item management and fine calculation |
| Al Yazan Al-Hadhrami | Library, Loan | Borrowing, returning, file handling and exception handling |

**Shared Responsibilities:** All team members contributed to project planning, testing, debugging, documentation and final integration.
