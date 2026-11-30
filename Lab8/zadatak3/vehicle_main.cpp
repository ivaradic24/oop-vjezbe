// Vjezba 8, zadatak 3: napisite klase Vehicle, Car i Truck iznad main.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ovdje napisite klase

class Vehicle {
protected:
    string name;
    double kilometers;
    double base_consumption;

public:
    Vehicle(const string& n, double km, double c)
        : name(n), kilometers(km), base_consumption(c) {}

    virtual double consumption() const {
        return base_consumption;
    }

    double fuel() const {
        return kilometers * consumption() / 100;
    }

    virtual void print() const {
        cout << name << ": " << fuel() << " l";
    }

    virtual ~Vehicle() {}
};

class Car : public Vehicle {
    bool eco;

public:
    Car(const string& n, double km, double c, bool e)
        : Vehicle(n, km, c), eco(e) {}

    double consumption() const override {
        if (eco)
            return base_consumption * 0.8;

        return Vehicle::consumption();
    }
};

class Truck : public Vehicle {
    double load;

public:
    Truck(const string& n, double km, double c, double l)
        : Vehicle(n, km, c), load(l) {}

    double consumption() const override {
        return Vehicle::consumption() + 2 * load;
    }

    void print() const override {
        Vehicle::print();
        cout << " (teret " << load << " t)";
    }
};

int main()
{
    // Car: ime, kilometri, osnovna potrosnja (l/100 km), eco nacin
    Car clio("Clio", 200, 6.0, false);
    Car yaris("Yaris", 200, 6.0, true);
    // Truck: ime, kilometri, osnovna potrosnja (l/100 km), teret u tonama
    Truck iveco("Iveco", 300, 20.0, 5);

    std::vector<Vehicle*> fleet = {&clio, &yaris, &iveco};

    double total = 0;
    for (Vehicle* v : fleet) {
        v->print();
        std::cout << '\n';
        total += v->fuel();
    }
    std::cout << "ukupno: " << total << " l\n";
    return 0;
}

/*
Ocekivani ispis:

    Clio: 12 l
    Yaris: 9.6 l
    Iveco: 90 l (teret 5 t)
    ukupno: 111.6 l
*/
