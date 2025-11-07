#include <gtest/gtest.h>
#include "Point.h"
#include "Square.h"
#include "Rectangle.h"
#include "Trapezoid.h"
#include "Rhombus.h"
#include "Array.h"

TEST(PointTest, DefaultConstructor) {
    Point<int> p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point<double> p(3.5, 2.1);
    EXPECT_DOUBLE_EQ(p.x, 3.5);
    EXPECT_DOUBLE_EQ(p.y, 2.1);
}

TEST(PointTest, CopyConstructor) {
    Point<int> p1(5, 10);
    Point<int> p2 = p1;
    EXPECT_EQ(p2.x, 5);
    EXPECT_EQ(p2.y, 10);
}

TEST(PointTest, AssignmentOperator) {
    Point<int> p1(7, 3);
    Point<int> p2;
    p2 = p1;
    EXPECT_EQ(p2.x, 7);
    EXPECT_EQ(p2.y, 3);
}

TEST(PointTest, EqualityOperator) {
    Point<int> p1(4, 8);
    Point<int> p2(4, 8);
    Point<int> p3(4, 7);
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(SquareTest, AreaCalculation) {
    Square<int> sq(0, 0, 4);
    EXPECT_DOUBLE_EQ(sq.area(), 16.0);
}

TEST(SquareTest, CenterCalculation) {
    Square<int> sq(2, 2, 4);
    Point<int> center = sq.getCenter();
    EXPECT_EQ(center.x, 2);
    EXPECT_EQ(center.y, 2);
}

TEST(SquareTest, DoubleConversion) {
    Square<int> sq(0, 0, 5);
    double area = static_cast<double>(sq);
    EXPECT_DOUBLE_EQ(area, 25.0);
}

TEST(RectangleTest, AreaCalculation) {
    Rectangle<int> rect(0, 0, 6, 4);
    EXPECT_DOUBLE_EQ(rect.area(), 24.0);
}

TEST(RectangleTest, CenterCalculation) {
    Rectangle<int> rect(3, 3, 8, 6);
    Point<int> center = rect.getCenter();
    EXPECT_EQ(center.x, 3);
    EXPECT_EQ(center.y, 3);
}

TEST(TrapezoidTest, AreaCalculation) {
    Trapezoid<int> trap(0, 0, 4, 6, 3);
    EXPECT_DOUBLE_EQ(trap.area(), 15.0);
}

TEST(RhombusTest, AreaCalculation) {
    Rhombus<int> rhomb(0, 0, 8, 6);
    EXPECT_DOUBLE_EQ(rhomb.area(), 24.0);
}

TEST(ArrayTest, DefaultConstructor) {
    Array<std::shared_ptr<Figure<int>>> arr;
    EXPECT_EQ(arr.size(), 0);
    EXPECT_GE(arr.capacity(), 10);
}

TEST(ArrayTest, PushBack) {
    Array<std::shared_ptr<Figure<int>>> arr;
    arr.push_back(std::make_shared<Square<int>>(0, 0, 5));
    EXPECT_EQ(arr.size(), 1);
}

TEST(ArrayTest, IndexOperator) {
    Array<std::shared_ptr<Figure<int>>> arr;
    auto square = std::make_shared<Square<int>>(0, 0, 5);
    arr.push_back(square);
    EXPECT_DOUBLE_EQ(arr[0]->area(), 25.0);
}

TEST(ArrayTest, EraseElement) {
    Array<std::shared_ptr<Figure<int>>> arr;
    arr.push_back(std::make_shared<Square<int>>(0, 0, 5));
    arr.push_back(std::make_shared<Rectangle<int>>(0, 0, 6, 4));
    EXPECT_EQ(arr.size(), 2);
    arr.erase(0);
    EXPECT_EQ(arr.size(), 1);
    EXPECT_DOUBLE_EQ(arr[0]->area(), 24.0);
}

TEST(ArrayTest, TotalAreaCalculation) {
    Array<std::shared_ptr<Figure<int>>> arr;
    arr.push_back(std::make_shared<Square<int>>(0, 0, 5));
    arr.push_back(std::make_shared<Rectangle<int>>(0, 0, 6, 4));
    double total = arr.totalArea();
    EXPECT_DOUBLE_EQ(total, 25.0 + 24.0);
}

TEST(ArrayTest, ResizeOperation) {
    Array<int> arr(2);
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    EXPECT_GE(arr.capacity(), 3);
    EXPECT_EQ(arr.size(), 3);
}

TEST(FigureTypesTest, DifferentScalarTypes) {
    Square<double> sqDouble(1.5, 2.5, 3.5);
    Square<int> sqInt(1, 2, 3);
    
    EXPECT_DOUBLE_EQ(sqDouble.area(), 12.25);
    EXPECT_DOUBLE_EQ(sqInt.area(), 9.0);
}

TEST(FigureTypesTest, MoveSemantics) {
    Array<Square<int>> squares;
    squares.push_back(Square<int>(0, 0, 5));
    squares.push_back(Square<int>(2, 2, 3));
    
    EXPECT_EQ(squares.size(), 2);
    EXPECT_DOUBLE_EQ(squares[0].area(), 25.0);
    EXPECT_DOUBLE_EQ(squares[1].area(), 9.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}