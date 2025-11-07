#pragma once
#include "Figure.h"

template<class T>
class Trapezoid : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;

public:
    Trapezoid(T x, T y, T topBase, T bottomBase, T height) {
        T thb = topBase / 2, bhb = bottomBase / 2;
        p1 = std::make_unique<Point<T>>(x - bhb, y - height/2);
        p2 = std::make_unique<Point<T>>(x + bhb, y - height/2);
        p3 = std::make_unique<Point<T>>(x + thb, y + height/2);
        p4 = std::make_unique<Point<T>>(x - thb, y + height/2);
    }
    
    Point<T> getCenter() const override {
        return Point<T>((p1->x + p2->x + p3->x + p4->x) / 4, 
                       (p1->y + p2->y + p3->y + p4->y) / 4);
    }
    
    double area() const override {
        T topBase = p3->x - p4->x;
        T bottomBase = p2->x - p1->x;
        T height = p4->y - p1->y;
        return static_cast<double>((topBase + bottomBase) * height / 2);
    }
    
    void printVertices() const override {
        std::cout << "Trapezoid vertices: (" << p1->x << "," << p1->y << "), ("
                  << p2->x << "," << p2->y << "), (" << p3->x << "," << p3->y
                  << "), (" << p4->x << "," << p4->y << ")\n";
    }
    
    bool operator==(const Trapezoid& other) const {
        return *p1 == *other.p1 && *p2 == *other.p2 && 
               *p3 == *other.p3 && *p4 == *other.p4;
    }
};