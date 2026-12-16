// Person.h - abstract base class for everyone who uses the library.
// Demonstrates ENCAPSULATION (private data, public getters) and an abstract class.
#pragma once
#include <string>

class Person {
private:
    int id;
    std::string name;
    std::string email;
public:
    Person(int id, const std::string& name, const std::string& email);
    virtual ~Person();                       // virtual destructor: safe deletion through base pointer

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getEmail() const { return email; }
    void setEmail(const std::string& e) { email = e; }

    virtual void displayInfo() const = 0;    // pure virtual -> Person is abstract
    virtual std::string getRole() const = 0;
};
