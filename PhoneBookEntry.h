#ifndef PHONEBOOKENTRY_H
#define PHONEBOOKENTRY_H

#include <iostream>
using namespace std;

class PhoneBookEntry {
    char name[50];
    char phone[20];
    char email[50];
    char gender;

public:
    PhoneBookEntry();
    PhoneBookEntry(const char n[], const char p[], const char e[], char g);

    void setName(const char n[]);
    void setPhone(const char p[]);
    void setEmail(const char e[]);
    void setGender(char g);

    const char* getName() const;
    const char* getPhone() const;
    const char* getEmail() const;
    char getGender() const;

    friend ostream& operator<<(ostream& out, const PhoneBookEntry& e);
};

#endif
