#pragma once
#include "Figure.h"

template<class T>
class Square : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;

public:
    Square(T x, T y, T side) {
        T half = side / 2;
        p1 = std::make_unique<Point<T>>(x - half, y - half);
        p2 = std::make_unique<Point<T>>(x + half, y - half);
        p3 = std::make_unique<Point<T>>(x + half, y + half);
        p4 = std::make_unique<Point<T>>(x - half, y + half);
    }
    
    Point<T> getCenter() const override {
        return Point<T>((p1->x + p3->x) / 2, (p1->y + p3->y) / 2);
    }
    
    double area() const override {
        T side = p2->x - p1->x;
        return static_cast<double>(side * side);
    }
    
    void printVertices() const override {
        std::cout << "Square vertices: (" << p1->x << "," << p1->y << "), ("
                  << p2->x << "," << p2->y << "), (" << p3->x << "," << p3->y
                  << "), (" << p4->x << "," << p4->y << ")\n";
    }
    
    bool operator==(const Square& other) const {
        return *p1 == *other.p1 && *p2 == *other.p2 && 
               *p3 == *other.p3 && *p4 == *other.p4;
    }
};