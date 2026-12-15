#pragma once
#include "animal.h"
using namespace std;

class Spider : public Animal {
public:
    int legs() const override {
        return 8;
    }
};

class Tarantula : public Spider {
public:
    string type() const override {
        return "tarantula";
    }
};
