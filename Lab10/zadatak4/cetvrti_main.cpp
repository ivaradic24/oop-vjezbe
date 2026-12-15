#include <iostream>
#include <fstream>
#include <vector>
#include <iterator>
#include <algorithm>
#include <numeric>

int main() {
    std::ifstream input("bodovi.txt");

    if (!input) {
        std::cerr << "Ne mogu otvoriti bodovi.txt\\n";
        return 1;
    }

    std::vector<int> bodovi{
        std::istream_iterator<int>(input),
        std::istream_iterator<int>()
    };

    if (!std::all_of(bodovi.begin(), bodovi.end(),
        [](int x) {
            return x >= 0 && x <= 100;
        })) {
        std::cout << "Neispravni bodovi!\\n";
        return 0;
    }

    if (bodovi.empty()) {
        std::cout << "Nema bodova.\\n";
        return 0;
    }

    double prosjek = std::accumulate(
        bodovi.begin(), bodovi.end(), 0.0
    ) / bodovi.size();

    int prolaz = static_cast<int>(std::count_if(
        bodovi.begin(), bodovi.end(),
        [](int x) {
            return x >= 50;
        }
    ));

    int najbolji = *std::max_element(
        bodovi.begin(), bodovi.end()
    );

    std::cout << "studenata: " << bodovi.size() << '\n';
    std::cout << "prosjek: " << prosjek << '\n';
    std::cout << "prolaz: " << prolaz << '\n';
    std::cout << "najbolji: " << najbolji << '\n';

    std::ofstream output("prolaz.txt");
    std::copy_if(
        bodovi.begin(), bodovi.end(),
        std::ostream_iterator<int>(output, "\\n"),
        [](int x) {
            return x >= 50;
        }
    );
}

