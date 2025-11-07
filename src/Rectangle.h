#pragma once
#include "Figure.h"

template<class T>
class Rectangle : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;

public:
    Rectangle(T x, T y, T width, T height) {
        T hw = width / 2, hh = height / 2;
        p1 = std::make_unique<Point<T>>(x - hw, y - hh);
        p2 = std::make_unique<Point<T>>(x + hw, y - hh);
        p3 = std::make_unique<Point<T>>(x + hw, y + hh);
        p4 = std::make_unique<Point<T>>(x - hw, y + hh);
    }
    
    Point<T> getCenter() const override {
        return Point<T>((p1->x + p3->x) / 2, (p1->y + p3->y) / 2);
    }
    
    double area() const override {
        T width = p2->x - p1->x;
        T height = p4->y - p1->y;
        return static_cast<double>(width * height);
    }
    
    void printVertices() const override {
        std::cout << "Rectangle vertices: (" << p1->x << "," << p1->y << "), ("
                  << p2->x << "," << p2->y << "), (" << p3->x << "," << p3->y
                  << "), (" << p4->x << "," << p4->y << ")\n";
    }
    
    bool operator==(const Rectangle& other) const {
        return *p1 == *other.p1 && *p2 == *other.p2 && 
               *p3 == *other.p3 && *p4 == *other.p4;
    }
};