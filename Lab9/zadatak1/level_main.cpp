// Program za testiranje: zadatak 1
// Klase Enemy, Goblin, Bat, Ghost i Level te funkciju spawn napisite iznad funkcije main.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Enemy{
protected:
    string name;
    int health;

public:
    Enemy(const string& n, int h) : name(n), health(h) {}

    virtual ~Enemy()=default;

    virtual void hit(int damage){
        health-=damage;
    }

    bool is_alive() const {
        return health > 0;
    }

    virtual void print() const {
        cout << name << " (" << health << ")\n";
    }
};

class Goblin : public Enemy{
public:
    Goblin() : Enemy("Goblin", 20){}

    ~Goblin(){
        cout << "Goblin nestaje\n";
    }
};

class Bat : public Enemy {
private:
    int hits = 0;

public:
    Bat() : Enemy("Bat", 15) {}

    void hit(int damage) override {
        hits++;

        if (hits % 2 == 0) {
            health -= damage;
        }
    }

    ~Bat() {
        cout << "Bat nestaje\n";
    }
};

class Ghost : public Enemy {
public:
    Ghost() : Enemy("Ghost", 30) {}

    void hit(int damage) override {
        health -= damage / 2;
    }

    ~Ghost() {
        cout << "Ghost nestaje\n";
    }
};

unique_ptr<Enemy> spawn(const string& type) {
    if (type == "goblin")
        return make_unique<Goblin>();

    if (type == "bat")
        return make_unique<Bat>();

    if (type == "ghost")
        return make_unique<Ghost>();

    throw invalid_argument(
        "nepoznat neprijatelj: " + type
    );
}

class Level {
private:
    vector<unique_ptr<Enemy>> enemies;

public:
    void add(unique_ptr<Enemy> enemy) {
        enemies.push_back(move(enemy));
    }

    void print() const {
        for (const auto& enemy : enemies) {
            enemy->print();
        }
    }

    void explode(int damage) {
        for (auto it = enemies.begin(); it != enemies.end();) {
            (*it)->hit(damage);

            if (!(*it)->is_alive()) {
                it = enemies.erase(it);
            } else {
                ++it;
            }
        }
    }
};

int main() {
    Level level;
    level.add(spawn("goblin"));
    level.add(spawn("bat"));

    auto ghost = spawn("ghost");
    level.add(std::move(ghost));
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    try {
        level.add(spawn("dragon"));
    }
    catch (const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
    }

    // Level copy = level;     // ne smije se prevesti

    std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/
