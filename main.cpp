#include <iostream>
#include "PhoneBook.h"
using namespace std;
PhoneBookEntry::PhoneBookEntry() {
    name[0] = phone[0] = email[0] = '\0';
    gender = ' ';
}

PhoneBookEntry::PhoneBookEntry(const char n[], const char p[], const char e[], char g) {
    setName(n);
    setPhone(p);
    setEmail(e);
    gender = g;
}

void PhoneBookEntry::setName(const char n[]) {
    int i=0; while(n[i]!='\0'){ name[i]=n[i]; i++; } name[i]='\0';
}
void PhoneBookEntry::setPhone(const char p[]) {
    int i=0; while(p[i]!='\0'){ phone[i]=p[i]; i++; } phone[i]='\0';
}
void PhoneBookEntry::setEmail(const char e[]) {
    int i=0; while(e[i]!='\0'){ email[i]=e[i]; i++; } email[i]='\0';
}
void PhoneBookEntry::setGender(char g) { gender = g; }

const char* PhoneBookEntry::getName() const { return name; }
const char* PhoneBookEntry::getPhone() const { return phone; }
const char* PhoneBookEntry::getEmail() const { return email; }
char PhoneBookEntry::getGender() const { return gender; }

ostream& operator<<(ostream& out, const PhoneBookEntry& e) {
    out << "Name: " << e.name
        << ", Phone: " << e.phone
        << ", Email: " << e.email
        << ", Gender: " << e.gender;
    return out;
}


PhoneBook::PhoneBook(int s) {
    size = s;
    count = 0;
    entries = new PhoneBookEntry[size];
}

PhoneBook::~PhoneBook() {
    delete[] entries;
}

bool PhoneBook::equals(const char* a, const char* b) const {
    int i=0;
    while(a[i] && b[i]) {
        if(a[i]!=b[i]) return false;
        i++;
    }
    return a[i]==b[i];
}

bool PhoneBook::contains(const char* text, const char* part) const {
    for(int i=0;text[i]!='\0';i++) {
        int j=0;
        while(part[j]!='\0' && text[i+j]==part[j]) j++;
        if(part[j]=='\0') return true;
    }
    return false;
}

void PhoneBook::add(const PhoneBookEntry& e) {
    if(count>=size) { cout<<"PhoneBook full\n"; return; }
    for(int i=0;i<count;i++) {
        if(equals(entries[i].getEmail(), e.getEmail())) {
            cout<<"Duplicate email\n"; return;
        }
    }
    entries[count++] = e;
    cout<<"Entry added\n";
}

void PhoneBook::remove(const char email[]) {
    for(int i=0;i<count;i++) {
        if(equals(entries[i].getEmail(), email)) {
            for(int j=i;j<count-1;j++) entries[j]=entries[j+1];
            count--;
            cout<<"Entry deleted\n";
            return;
        }
    }
    cout<<"Email not found\n";
}

PhoneBookEntry* PhoneBook::searchByEmail(const char email[]) {
    for(int i=0;i<count;i++) {
        if(equals(entries[i].getEmail(), email)) return &entries[i];
    }
    return NULL;
}

void PhoneBook::searchByName(const char part[]) {
    for(int i=0;i<count;i++) {
        if(contains(entries[i].getName(), part)) {
            cout<<entries[i]<<endl;
        }
    }
}

void PhoneBook::displayByGender(char g) {
    for(int i=0;i<count;i++) {
        if(entries[i].getGender()==g) cout<<entries[i]<<endl;
    }
}

void PhoneBook::update(const char email[]) {
    PhoneBookEntry* e = searchByEmail(email);
    if(e==NULL) { cout<<"Email not found\n"; return; }
    char n[50],p[20],em[50],g;
    cout<<"New name: "; cin>>n;
    cout<<"New phone: "; cin>>p;
    cout<<"New email: "; cin>>em;
    cout<<"New gender: "; cin>>g;
    e->setName(n);
    e->setPhone(p);
    e->setEmail(em);
    e->setGender(g);
    cout<<"Updated\n";
}

ostream& operator<<(ostream& out, const PhoneBook& pb) {
    for(int i=0;i<pb.count;i++) out<<pb.entries[i]<<endl;
    return out;
}


int main() {
    int s;
    cout<<"Enter phonebook size: "; cin>>s;
    PhoneBook pb(s);
    int choice;
    do {
        cout<<"\n1- Add entry\n2- Delete entry\n3- Display phonebook\n4- Search by name\n5- Search by email\n6- Display by gender\n7- Update by email\n0- Exit\nChoice: ";
        cin>>choice;
        if(choice==1) {
            char n[50],p[20],e[50],g;
            cout<<"Name: "; cin>>n;
            cout<<"Phone: "; cin>>p;
            cout<<"Email: "; cin>>e;
            cout<<"Gender: "; cin>>g;
            PhoneBookEntry entry(n,p,e,g);
            pb.add(entry);
        }
        else if(choice==2) {
            char e[50];
            cout<<"Email: "; cin>>e;
            pb.remove(e);
        }
        else if(choice==3) cout<<pb;
        else if(choice==4) {
            char n[50];
            cout<<"Name part: "; cin>>n;
            pb.searchByName(n);
        }
        else if(choice==5) {
            char e[50];
            cout<<"Email: "; cin>>e;
            PhoneBookEntry* res = pb.searchByEmail(e);
            if(res) cout<<*res<<endl; else cout<<"Not found\n";
        }
        else if(choice==6) {
            char g; cout<<"Gender (M/F): "; cin>>g;
            pb.displayByGender(g);
        }
        else if(choice==7) {
            char e[50];
            cout<<"Email to update: "; cin>>e;
            pb.update(e);
        }
    } while(choice!=0);
    return 0;
}
//Made by A.H
