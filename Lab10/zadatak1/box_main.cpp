// Program za testiranje: zadatak 1
// Klasu Box<T> napisite iznad strukture Song.
#include <iostream>
#include <stdexcept>
#include <string>

struct Song {
    std::string title;
    std::string artist;
};

std::ostream& operator<<(std::ostream& out, const Song& s) {
    return out << s.title << " (" << s.artist << ")";
}

template <typename T>
class Box {
private:
    std::optional<T> value;

public:
    Box() = default;

    Box(const T& v) : value(v) {}

    bool is_empty() const {
        return !value.has_value();
    }

    void set(const T& v) {
        value = v;
    }

    void clear() {
        value.reset();
    }

    T& get() {
        if (is_empty())
            throw std::logic_error("kutija je prazna");
        return *value;
    }

    const T& get() const {
        if (is_empty())
            throw std::logic_error("kutija je prazna");
        return *value;
    }

    T get_or(const T& fallback) const {
        if (is_empty())
            return fallback;
        return *value;
    }
};

int main() {
    // objekt predstavlja rezultat zadnje partije, prazan dok igrac ne odigra prvu
    Box<int> score;
    std::cout << std::boolalpha << score.is_empty() << '\n';
    std::cout << score.get_or(0) << '\n';
    score.set(120);
    std::cout << score.is_empty() << ' ' << score.get() << ' ' << score.get_or(0) << '\n';

    // objekt predstavlja pjesmu koja trenutno svira
    Box<Song> current(Song{"B.Y.O.B.", "SOAD"});
    std::cout << current.get() << '\n';
    current.set(Song{"Kalopsia", "QOTSA"});
    std::cout << current.get() << '\n';
    current.clear();
    std::cout << current.is_empty() << '\n';
    try {
        std::cout << current.get() << '\n';
    } catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
true
0
false 120 120
B.Y.O.B. (SOAD)
Kalopsia (QOTSA)
true
greska: kutija je prazna
*/
