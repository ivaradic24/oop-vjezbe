#pragma once
#include "animal.h"
using namespace std;

class Bird : public Animal {
public:
    int legs() const override {
        return 2;
    }
};

class Sparrow : public Bird {
public:
    string type() const override {
        return "vrabac";
    }
};
