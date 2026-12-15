#pragma once
#include <string>
using namespace std;

class Animal {
public:
    virtual int legs() const = 0;
    virtual string type() const = 0;

    virtual ~Animal() = default;
};
