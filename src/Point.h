#pragma once
#include <concepts>

template<class T>
requires std::is_scalar_v<T>
class Point {
public:
    T x, y;
    Point(T xVal = 0, T yVal = 0) : x(xVal), y(yVal) {}
    
    Point(const Point& other) : x(other.x), y(other.y) {}
    
    Point& operator=(const Point& other) {
        if (this != &other) {
        x = other.x;
        y = other.y;
        }
        return *this;
    }
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};