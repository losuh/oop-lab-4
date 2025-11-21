#include <gtest/gtest.h>
#include <memory>
#include <cmath>

#include "../src/point.h"
#include "../src/square.h"
#include "../src/rectangle.h"
#include "../src/trapezoid.h"
#include "../src/array.h"
#include "../src/figure.h"

TEST(PointTest, ConstructionAndEquality) {
    Point<int> p1(1, 2);
    Point<int> p2(1, 2);
    Point<int> p3(3, 4);

    EXPECT_EQ(p1.x, 1);
    EXPECT_EQ(p1.y, 2);
    EXPECT_EQ(p1, p2);
    EXPECT_NE(p1, p3);
}

TEST(PointTest, CopyAndAssignment) {
    Point<double> p1(1.5, 2.5);
    Point<double> p2 = p1; // copy constructor
    Point<double> p3;
    p3 = p1; // assignment operator

    EXPECT_EQ(p1, p2);
    EXPECT_EQ(p1, p3);
}

TEST(SquareTest, ValidSquare) {
    // Create a valid square
    auto square = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );

    EXPECT_NEAR(square->area(), 1.0, 1e-6);

    Point<double> center = square->center();
    EXPECT_NEAR(center.x, 0.5, 1e-6);
    EXPECT_NEAR(center.y, 0.5, 1e-6);
}

TEST(SquareTest, LargerSquare) {
    auto square = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(2, 0),
        Point<double>(2, 2),
        Point<double>(0, 2)
    );

    EXPECT_NEAR(square->area(), 4.0, 1e-6);

    Point<double> center = square->center();
    EXPECT_NEAR(center.x, 1.0, 1e-6);
    EXPECT_NEAR(center.y, 1.0, 1e-6);
}

TEST(SquareTest, Equality) {
    auto square1 = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );

    auto square2 = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );

    EXPECT_TRUE(*square1 == *square2);
}

TEST(RectangleTest, ValidRectangle) {
    auto rectangle = std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(4, 0),
        Point<double>(4, 2),
        Point<double>(0, 2)
    );

    EXPECT_NEAR(rectangle->area(), 8.0, 1e-6);

    Point<double> center = rectangle->center();
    EXPECT_NEAR(center.x, 2.0, 1e-6);
    EXPECT_NEAR(center.y, 1.0, 1e-6);
}

TEST(RectangleTest, SquareRectangle) {
    // A square is also a rectangle
    auto rectangle = std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(3, 0),
        Point<double>(3, 3),
        Point<double>(0, 3)
    );

    EXPECT_NEAR(rectangle->area(), 9.0, 1e-6);
}

TEST(TrapezoidTest, ValidTrapezoid) {
    auto trapezoid = std::make_shared<Trapezoid<double>>(
        Point<double>(0, 0),
        Point<double>(4, 0),
        Point<double>(3, 2),
        Point<double>(1, 2)
    );

    double area = trapezoid->area();
    EXPECT_GT(area, 0.0);
    // Правильная площадь для этой трапеции: ((4 + 2) * 2) / 2 = 6
    EXPECT_NEAR(area, 6.0, 0.1);

    Point<double> center = trapezoid->center();
    EXPECT_NEAR(center.x, 2.0, 0.1);
    EXPECT_NEAR(center.y, 1.0, 0.1);
}

TEST(TrapezoidTest, SymmetricTrapezoid) {
    auto trapezoid = std::make_shared<Trapezoid<double>>(
        Point<double>(0, 0),
        Point<double>(4, 0),
        Point<double>(3, 3),
        Point<double>(1, 3)
    );

    double area = trapezoid->area();
    EXPECT_GT(area, 0.0);
    // Площадь: ((4 + 2) * 3) / 2 = 9
    EXPECT_NEAR(area, 9.0, 0.1);
}

TEST(TrapezoidTest, SimpleTrapezoid) {
    // Простая трапеция для легкой проверки
    auto trapezoid = std::make_shared<Trapezoid<double>>(
        Point<double>(0, 0),
        Point<double>(2, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );

    double area = trapezoid->area();
    EXPECT_GT(area, 0.0);
    // Площадь: ((2 + 1) * 1) / 2 = 1.5
    EXPECT_NEAR(area, 1.5, 0.1);
}

TEST(ArrayTest, BasicIntOperations) {
    Array<int> arr;

    EXPECT_TRUE(arr.isEmpty());
    EXPECT_EQ(arr.getSize(), 0);

    arr.pushBack(10);
    arr.pushBack(20);
    arr.pushBack(30);

    EXPECT_FALSE(arr.isEmpty());
    EXPECT_EQ(arr.getSize(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

    arr.remove(1);
    EXPECT_EQ(arr.getSize(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 30);

    arr.clear();
    EXPECT_TRUE(arr.isEmpty());
    EXPECT_EQ(arr.getSize(), 0);
}

TEST(ArrayTest, CopyAndMove) {
    Array<int> arr1;
    arr1.pushBack(1);
    arr1.pushBack(2);
    arr1.pushBack(3);

    // Test copy constructor
    Array<int> arr2 = arr1;
    EXPECT_EQ(arr2.getSize(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);

    // Test assignment operator
    Array<int> arr3;
    arr3 = arr1;
    EXPECT_EQ(arr3.getSize(), 3);
    EXPECT_EQ(arr3[0], 1);
    EXPECT_EQ(arr3[1], 2);
    EXPECT_EQ(arr3[2], 3);
}

TEST(FigureArrayTest, PolymorphismAndAreaCalculation) {
    Array<std::shared_ptr<Figure<double>>> figures;

    auto square = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );

    auto rectangle = std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(2, 0),
        Point<double>(2, 1),
        Point<double>(0, 1)
    );

    figures.pushBack(square);
    figures.pushBack(rectangle);

    EXPECT_EQ(figures.getSize(), 2);

    // Test area calculation
    EXPECT_NEAR(figures[0]->area(), 1.0, 1e-6);
    EXPECT_NEAR(figures[1]->area(), 2.0, 1e-6);

    // Test center calculation
    Point<double> center1 = figures[0]->center();
    Point<double> center2 = figures[1]->center();

    EXPECT_NEAR(center1.x, 0.5, 1e-6);
    EXPECT_NEAR(center1.y, 0.5, 1e-6);
    EXPECT_NEAR(center2.x, 1.0, 1e-6);
    EXPECT_NEAR(center2.y, 0.5, 1e-6);
}

TEST(FigureArrayTest, DoubleConversion) {
    auto square = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(2, 0),
        Point<double>(2, 2),
        Point<double>(0, 2)
    );

    // Test explicit conversion to double (area)
    double area = static_cast<double>(*square);
    EXPECT_NEAR(area, 4.0, 1e-6);

    // Test with multiple figures
    Array<std::shared_ptr<Figure<double>>> figures;
    figures.pushBack(square);

    auto rectangle = std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(3, 0),
        Point<double>(3, 1),
        Point<double>(0, 1)
    );
    figures.pushBack(rectangle);

    double totalArea = 0.0;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        totalArea += static_cast<double>(*figures[i]);
    }

    EXPECT_NEAR(totalArea, 7.0, 1e-6); // 4 + 3
}

TEST(FigureArrayTest, OutputStream) {
    auto square = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );

    // Test that output stream doesn't crash
    testing::internal::CaptureStdout();
    std::cout << *square;
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_FALSE(output.empty());
}

TEST(ArrayTest, ResizeBehavior) {
    Array<int> arr;

    // Add more elements than initial capacity to trigger resize
    for (int i = 0; i < 20; ++i) {
        arr.pushBack(i);
    }

    EXPECT_EQ(arr.getSize(), 20);
    EXPECT_GE(arr.getCapacity(), 20);

    for (int i = 0; i < 20; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

TEST(ArrayTest, OutOfBoundsAccess) {
    Array<int> arr;
    arr.pushBack(1);

    EXPECT_THROW(arr[1], std::out_of_range);
    EXPECT_THROW(arr[100], std::out_of_range);

    const Array<int>& const_arr = arr;
    EXPECT_THROW(const_arr[1], std::out_of_range);
}

TEST(ArrayTest, RemoveInvalidIndex) {
    Array<int> arr;
    arr.pushBack(1);

    EXPECT_THROW(arr.remove(1), std::out_of_range);
    EXPECT_THROW(arr.remove(100), std::out_of_range);
}