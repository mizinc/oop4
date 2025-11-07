#pragma once
#include "Point.h"
#include <memory>

template<class T>
class Figure {
public:
    virtual ~Figure() = default;
    virtual Point<T> getCenter() const = 0;
    virtual double area() const = 0;
    virtual void printVertices() const = 0;
    virtual operator double() const { return area(); }
};