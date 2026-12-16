// Exceptions.h - custom exception hierarchy for the Library Management System.
// All exceptions derive from LibraryException, which itself derives from std::exception.
#pragma once
#include <exception>
#include <string>

class LibraryException : public std::exception {
    std::string message;
public:
    explicit LibraryException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class InvalidInputException : public LibraryException {
public:
    explicit InvalidInputException(const std::string& msg) : LibraryException(msg) {}
};

class ItemNotFoundException : public LibraryException {
public:
    explicit ItemNotFoundException(int id)
        : LibraryException("No item found with ID " + std::to_string(id)) {}
};

class MemberNotFoundException : public LibraryException {
public:
    explicit MemberNotFoundException(int id)
        : LibraryException("No member found with ID " + std::to_string(id)) {}
};

class ItemNotAvailableException : public LibraryException {
public:
    explicit ItemNotAvailableException(const std::string& title)
        : LibraryException("Item is not available: " + title) {}
};

class LoanLimitException : public LibraryException {
public:
    LoanLimitException(const std::string& name, int limit)
        : LibraryException(name + " has reached the borrowing limit of " + std::to_string(limit) + " items") {}
};
