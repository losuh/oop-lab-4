#include <iostream>
#include <limits>
#include <memory>

#include "point.h"
#include "figure.h"
#include "array.h"
#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"

using ScalarType = double;

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void addSquare(Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    std::cout << "Enter 4 points for square in any order (x y):" << std::endl;

    try {
        Point<ScalarType> points[4];
        for (int i = 0; i < 4; ++i) {
            std::cout << "Point " << (i + 1) << ": ";
            std::cin >> points[i].x >> points[i].y;
        }

        if (!std::cin) {
            clearInput();
            std::cout << "Input error" << std::endl;
            return;
        }

        auto square = std::make_shared<Square<ScalarType>>(
            points[0], points[1], points[2], points[3]
        );

        figures.pushBack(square);
        std::cout << "Square successfully added" << std::endl;
    } catch (const std::exception& err) {
        std::cout << "Error: " << err.what() << std::endl;
        clearInput();
    }
}

void addRectangle(Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    std::cout << "Enter 4 points for rectangle in any order (x y):" << std::endl;

    try {
        Point<ScalarType> points[4];
        for (int i = 0; i < 4; ++i) {
            std::cout << "Point " << (i + 1) << ": ";
            std::cin >> points[i].x >> points[i].y;
        }

        if (!std::cin) {
            clearInput();
            std::cout << "Input error" << std::endl;
            return;
        }

        auto rectangle = std::make_shared<Rectangle<ScalarType>>(
            points[0], points[1], points[2], points[3]
        );

        figures.pushBack(rectangle);
        std::cout << "Rectangle successfully added" << std::endl;
    } catch (const std::exception& err) {
        std::cout << "Error: " << err.what() << std::endl;
        clearInput();
    }
}

void addTrapezoid(Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    std::cout << "Enter 4 points for trapezoid in any order (x y):" << std::endl;

    try {
        Point<ScalarType> points[4];
        for (int i = 0; i < 4; ++i) {
            std::cout << "Point " << (i + 1) << ": ";
            std::cin >> points[i].x >> points[i].y;
        }

        if (!std::cin) {
            clearInput();
            std::cout << "Input error" << std::endl;
            return;
        }

        auto trapezoid = std::make_shared<Trapezoid<ScalarType>>(
            points[0], points[1], points[2], points[3]
        );

        figures.pushBack(trapezoid);
        std::cout << "Trapezoid successfully added" << std::endl;
    } catch (const std::exception& err) {
        std::cout << "Error: " << err.what() << std::endl;
        clearInput();
    }
}

void showFigures(const Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    if (figures.isEmpty()) {
        std::cout << "Array is empty, add figures first" << std::endl;
        return;
    }

    for (size_t i = 0; i < figures.getSize(); ++i) {
        std::cout << "\n[" << i << "] ";
        std::cout << *figures[i] << std::endl;

        Point<ScalarType> center = figures[i]->center();
        std::cout << "Center: (" << center.x << ", " << center.y << ")" << std::endl;
        std::cout << "Area: " << figures[i]->area() << std::endl;
    }
}

void totalArea(const Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    if (figures.isEmpty()) {
        std::cout << "Array is empty" << std::endl;
        return;
    }

    double total = 0.0;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        total += static_cast<double>(*figures[i]);
    }
    std::cout << "Total area: " << total << std::endl;
}

void removeFigure(Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    if (figures.isEmpty()) {
        std::cout << "Array is empty" << std::endl;
        return;
    }

    std::cout << "Enter index (0-" << figures.getSize() - 1 << "): ";
    size_t index;
    std::cin >> index;

    if (!std::cin) {
        clearInput();
        std::cout << "Invalid input" << std::endl;
        return;
    }

    try {
        figures.remove(index);
        std::cout << "Figure removed at index: " << index << std::endl;
    } catch (const std::exception& err) {
        std::cout << "Error: " << err.what() << std::endl;
    }
}

void clearArray(Array<std::shared_ptr<Figure<ScalarType>>>& figures) {
    if (figures.isEmpty()) {
        std::cout << "Array is already empty" << std::endl;
        return;
    }
    figures.clear();
    std::cout << "Array cleared" << std::endl;
}

void demonstrateSquareArray() {
    std::cout << "\n=== Demonstration of Array<std::shared_ptr<Square<double>>> ===" << std::endl;

    Array<std::shared_ptr<Square<double>>> squares;

    auto sq1 = std::make_shared<Square<double>>(
        Point<double>(0, 0), Point<double>(1, 0),
        Point<double>(1, 1), Point<double>(0, 1)
    );

    auto sq2 = std::make_shared<Square<double>>(
        Point<double>(2, 2), Point<double>(4, 2),
        Point<double>(4, 4), Point<double>(2, 4)
    );

    squares.pushBack(sq1);
    squares.pushBack(sq2);

    std::cout << "Added squares: " << squares.getSize() << std::endl;
    for (size_t i = 0; i < squares.getSize(); ++i) {
        std::cout << "Square " << i << " - area: "
                  << squares[i]->area() << std::endl;
    }
}

void demonstrateFigureArray() {
    std::cout << "\n=== Demonstration of Array<std::shared_ptr<Figure<int>>> ===" << std::endl;

    Array<std::shared_ptr<Figure<int>>> figures;

    auto square = std::make_shared<Square<int>>(
        Point<int>(0, 0), Point<int>(2, 0),
        Point<int>(2, 2), Point<int>(0, 2)
    );

    auto rectangle = std::make_shared<Rectangle<int>>(
        Point<int>(3, 3), Point<int>(7, 3),
        Point<int>(7, 5), Point<int>(3, 5)
    );

    figures.pushBack(square);
    figures.pushBack(rectangle);

    std::cout << "Added figures: " << figures.getSize() << std::endl;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        std::cout << "Figure " << i << " - area: " << figures[i]->area()
                  << ", center: " << figures[i]->center() << std::endl;
    }
}

void printMenu() {
    std::cout << "\n========== MENU ==========" << std::endl;
    std::cout << "1. Add square" << std::endl;
    std::cout << "2. Add rectangle" << std::endl;
    std::cout << "3. Add trapezoid" << std::endl;
    std::cout << "4. Show all figures" << std::endl;
    std::cout << "5. Show total area" << std::endl;
    std::cout << "6. Remove figure by index" << std::endl;
    std::cout << "7. Clear all figures" << std::endl;
    std::cout << "8. Show demonstrations" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "==========================" << std::endl;
    std::cout << "Choice: ";
}

int main() {
    Array<std::shared_ptr<Figure<ScalarType>>> figures;

    int choice;
    do {
        printMenu();
        std::cin >> choice;

        if (!std::cin) {
            clearInput();
            std::cout << "Invalid input" << std::endl;
            continue;
        }

        switch (choice) {
            case 1:
                addSquare(figures);
                break;
            case 2:
                addRectangle(figures);
                break;
            case 3:
                addTrapezoid(figures);
                break;
            case 4:
                showFigures(figures);
                break;
            case 5:
                totalArea(figures);
                break;
            case 6:
                removeFigure(figures);
                break;
            case 7:
                clearArray(figures);
                break;
            case 8:
                demonstrateSquareArray();
                demonstrateFigureArray();
                break;
            case 0:
                std::cout << "Exiting program" << std::endl;
                break;
            default:
                std::cout << "Invalid choice" << std::endl;
        }
    } while (choice != 0);

    return 0;
}