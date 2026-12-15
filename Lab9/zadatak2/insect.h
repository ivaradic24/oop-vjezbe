#pragma once
#include "animal.h"
using namespace std;

class Insect : public Animal {
public:
    int legs() const override {
        return 6;
    }
};

class Cockroach : public Insect {
public:
    string type() const override {
        return "zohar";
    }
};
