#pragma once
#include "Figure.h"

template<class T>
class Rhombus : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;

public:
    Rhombus(T x, T y, T diag1, T diag2) {
        T hd1 = diag1 / 2, hd2 = diag2 / 2;
        p1 = std::make_unique<Point<T>>(x, y - hd2);
        p2 = std::make_unique<Point<T>>(x + hd1, y);
        p3 = std::make_unique<Point<T>>(x, y + hd2);
        p4 = std::make_unique<Point<T>>(x - hd1, y);
    }
    
    Point<T> getCenter() const override {
        return Point<T>((p1->x + p2->x + p3->x + p4->x) / 4, 
                       (p1->y + p2->y + p3->y + p4->y) / 4);
    }
    
    double area() const override {
        T diag1 = p2->x - p4->x;
        T diag2 = p3->y - p1->y;
        return static_cast<double>(diag1 * diag2 / 2);
    }
    
    void printVertices() const override {
        std::cout << "Rhombus vertices: (" << p1->x << "," << p1->y << "), ("
                  << p2->x << "," << p2->y << "), (" << p3->x << "," << p3->y
                  << "), (" << p4->x << "," << p4->y << ")\n";
    }
    
    bool operator==(const Rhombus& other) const {
        return *p1 == *other.p1 && *p2 == *other.p2 && 
               *p3 == *other.p3 && *p4 == *other.p4;
    }
};