#include <iostream>
#include "counter.h"
#include "animal.h"
using namespace std;

void Counter::add(const Animal& animal) {
    cout << "dodan: " << animal.type() << '\n';
    total += animal.legs();
}

int Counter::total_legs() const {
    return total;
}
