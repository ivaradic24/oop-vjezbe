// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ovdje napisite klase

class Item {
protected:
    string title;

public:
    Item(const string& t) : title(t) {}

    virtual void print() const {
        cout << title;
    }

    virtual ~Item() {}
};

class Book : public Item {
    string author;

public:
    Book(const string& t, const string& a)
        : Item(t), author(a) {}

    void print() const override {
        Item::print();
        cout << " (" << author << ")";
    }
};

class Film : public Item {
    int duration;

public:
    Film(const string& t, int d)
        : Item(t), duration(d) {}

    void print() const override {
        Item::print();
        cout << " [" << duration << " min]";
    }
};

class Member {
    string name;
    vector<Item*> items;

public:
    Member(const std::string& n) : name(n) {}

    void add(Item* item) {
        items.push_back(item);
    }

    Item* remove(int index) {
        if (index < 0 || index >= items.size())
            return nullptr;

        Item* item = items[index];
        items.erase(items.begin() + index);

        return item;
    }

    void print() const {
        cout << name << ": ";

        for (Item* item : items) {
            item->print();
        }

        cout << '\n';
    }

    int size() const {
        return items.size();
    }
};

class Library {
    vector<Item*> items;

public:
    void add(Item* item) {
        items.push_back(item);
    }

    bool lend(int index, Member& member) {
        if (index < 0 || index >= items.size())
            return false;

        Item* item = items[index];

        items.erase(items.begin() + index);
        member.add(item);

        return true;
    }

    void take_back(Member& member, int index) {
        Item* item = member.remove(index);

        if (item != nullptr)
            items.push_back(item);
    }

    void print() const {
        cout << "knjiznica: ";

        for (Item* item : items) {
            item->print();
        }

        cout << '\n';
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/
