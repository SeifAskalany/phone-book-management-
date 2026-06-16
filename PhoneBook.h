#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include <iostream>
#include "PhoneBookEntry.h"
using namespace std;

class PhoneBook {
    PhoneBookEntry* entries;
    int size;
    int count;

    bool equals(const char* a, const char* b) const;
    bool contains(const char* text, const char* part) const;

public:
    PhoneBook(int s);
    ~PhoneBook();

    void add(const PhoneBookEntry& e);
    void remove(const char email[]);
    PhoneBookEntry* searchByEmail(const char email[]);
    void searchByName(const char part[]);
    void displayByGender(char g);
    void update(const char email[]);
    friend ostream& operator<<(ostream& out, const PhoneBook& pb);
};

#endif
