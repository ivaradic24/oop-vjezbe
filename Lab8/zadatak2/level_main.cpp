// Vjezba 8, zadatak 2: napisite klase Enemy, Goblin, Bat, Ghost i Level iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ovdje napisite klase

class Enemy {
protected:
    string name;
    int health;

public:
    Enemy(const string& n, int h)
        : name(n), health(h) {}

    virtual void take_damage(int d) {
        health -= d;
        if (health < 0)
            health = 0;
    }

    bool is_dead() const {
        return health <= 0;
    }

    virtual void print() const {
        cout << name << " " << health << '\n';
    }

    virtual ~Enemy() {
        cout << name << " nestaje\n";
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 20) {}
};

class Bat : public Enemy {
    int hits = 0;

public:
    Bat() : Enemy("Bat", 15) {}

    void take_damage(int d) override {
        hits++;

        if (hits % 2 == 0) {
            cout << "Bat izbjegne udarac\n";
            return;
        }

        Enemy::take_damage(d);
    }
};

class Ghost : public Enemy {
public:
    Ghost() : Enemy("Ghost", 30) {}

    void take_damage(int d) override {
        Enemy::take_damage(d / 2);
    }
};

class Level {
    vector<Enemy*> enemies;

public:
    void add(Enemy* e) {
        enemies.push_back(e);
    }

    int size() const {
        return enemies.size();
    }

    void explode(int d) {
        for (Enemy* e : enemies)
            e->take_damage(d);
    }

    void print() const {
        for (Enemy* e : enemies)
            e->print();
    }

    void remove_dead() {
        for (int i = 0; i < enemies.size(); ) {
            if (enemies[i]->is_dead()) {
                delete enemies[i];
                enemies.erase(enemies.begin() + i);
            }
            else {
                i++;
            }
        }
    }

    Level() = default;

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    ~Level() {
        for (Enemy* e : enemies)
            delete e;
    }
};

int main()
{
    Level cave;

    cave.add(new Goblin);            // od sada je cave vlasnik neprijatelja
    cave.add(new Bat);
    cave.add(new Ghost);
    cave.add(new Goblin);
    std::cout << cave.size() << '\n';

    cave.explode(10);                // bomba pogodi sve neprijatelje
    cave.print();
    std::cout << "---\n";
    cave.explode(10);
    cave.print();
    std::cout << "---\n";
    cave.remove_dead();
    std::cout << cave.size() << '\n';
    std::cout << "--- kraj ---\n";
    return 0;                        // destruktor klase Level brise preostale neprijatelje
}

/*
Ocekivani ispis:

    4
    Goblin 10
    Bat 5
    Ghost 25
    Goblin 10
    ---
    Bat izbjegne udarac
    Goblin 0
    Bat 5
    Ghost 20
    Goblin 0
    ---
    Goblin nestaje
    Goblin nestaje
    2
    --- kraj ---
    Bat nestaje
    Ghost nestaje
*/
