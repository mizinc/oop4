#include <iostream>
#include <memory>
#include "Point.h"
#include "Figure.h"
#include "Square.h"
#include "Rectangle.h"
#include "Trapezoid.h"
#include "Rhombus.h"
#include "Array.h"

int main() {
    Array<std::shared_ptr<Figure<int>>> figures;
    
    figures.push_back(std::make_shared<Square<int>>(0, 0, 5));
    figures.push_back(std::make_shared<Rectangle<int>>(2, 2, 6, 4));
    figures.push_back(std::make_shared<Trapezoid<int>>(1, 1, 4, 6, 3));
    figures.push_back(std::make_shared<Rhombus<int>>(3, 3, 8, 6));
    
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i << ":\n";
        figures[i]->printVertices();
        Point<int> center = figures[i]->getCenter();
        std::cout << "Center: (" << center.x << "," << center.y << ")\n";
        std::cout << "Area: " << figures[i]->area() << "\n\n";
    }
    
    std::cout << "Total area: " << figures.totalArea() << "\n";
    
    figures.erase(1);
    std::cout << "After erasing index 1:\n";
    
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i << " area: " << figures[i]->area() << "\n";
    }
    
    Array<Square<int>> squares;
    squares.push_back(Square<int>(0, 0, 5));
    squares.push_back(Square<int>(2, 2, 3));
    
    Array<std::shared_ptr<Figure<double>>> doubleFigs;
    doubleFigs.push_back(std::make_shared<Square<double>>(1.5, 2.5, 4.0));
    
    return 0;
}