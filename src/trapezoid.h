#pragma once
#include "figure.h"
#include <cmath>
#include <memory>
#include <algorithm>
#include <vector>

template<Scalar T>
class Trapezoid : public Figure<T> {
private:
    std::unique_ptr<Point<T>> points_[4];

    double distance(const Point<T>& p1, const Point<T>& p2) const {
        T dx = p1.x - p2.x;
        T dy = p1.y - p2.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    bool areParallel(const Point<T>& p1, const Point<T>& p2,
                    const Point<T>& p3, const Point<T>& p4) const {
        T vec1_x = p2.x - p1.x;
        T vec1_y = p2.y - p1.y;
        T vec2_x = p4.x - p3.x;
        T vec2_y = p4.y - p3.y;

        return std::abs(vec1_x * vec2_y - vec1_y * vec2_x) < 1e-6;
    }

    void validateAndOrderPoints(Point<T>& p1, Point<T>& p2, Point<T>& p3, Point<T>& p4) {
        std::vector<Point<T>> points = {p1, p2, p3, p4};
        std::vector<std::pair<int, int>> sides = {{0,1}, {1,2}, {2,3}, {3,0}};

        bool foundParallel = false;

        for (auto& side1 : sides) {
            for (auto& side2 : sides) {
                if (side1.first == side2.first || side1.second == side2.second) continue;

                if (areParallel(points[side1.first], points[side1.second],
                               points[side2.first], points[side2.second])) {
                    foundParallel = true;
                    if (side1.first != 0) {
                        std::rotate(points.begin(), points.begin() + side1.first, points.end());
                    }
                    break;
                }
            }
            if (foundParallel) break;
        }

        if (!foundParallel) {
            throw std::invalid_argument("Points do not form a valid trapezoid (no parallel sides)");
        }

        p1 = points[0];
        p2 = points[1];
        p3 = points[2];
        p4 = points[3];
    }

public:
    Trapezoid(const Point<T>& p1, const Point<T>& p2,
              const Point<T>& p3, const Point<T>& p4) {
        Point<T> temp1 = p1, temp2 = p2, temp3 = p3, temp4 = p4;
        validateAndOrderPoints(temp1, temp2, temp3, temp4);

        points_[0] = std::make_unique<Point<T>>(temp1);
        points_[1] = std::make_unique<Point<T>>(temp2);
        points_[2] = std::make_unique<Point<T>>(temp3);
        points_[3] = std::make_unique<Point<T>>(temp4);
    }

    Point<T> center() const override {
        T center_x = (points_[0]->x + points_[1]->x + points_[2]->x + points_[3]->x) / 4;
        T center_y = (points_[0]->y + points_[1]->y + points_[2]->y + points_[3]->y) / 4;
        return Point<T>(center_x, center_y);
    }

    double area() const override {
        double base1 = distance(*points_[0], *points_[1]);
        double base2 = distance(*points_[2], *points_[3]);

        Point<T> A = *points_[0];
        Point<T> B = *points_[1];
        Point<T> C = *points_[2];

        T AB_x = B.x - A.x;
        T AB_y = B.y - A.y;

        T AC_x = C.x - A.x;
        T AC_y = C.y - A.y;

        double cross_product = std::abs(AB_x * AC_y - AB_y * AC_x);
        double AB_length = distance(A, B);
        double height = cross_product / AB_length;

        return (base1 + base2) * height / 2.0;
    }

    void print(std::ostream& os) const override {
        os << "Trapezoid: ";
        for (int i = 0; i < 4; ++i) {
            os << *points_[i];
            if (i < 3) os << " ";
        }
    }

    bool operator==(const Figure<T>& other) const override {
        const Trapezoid* otherTrap = dynamic_cast<const Trapezoid*>(&other);
        if (!otherTrap) return false;

        return std::abs(area() - otherTrap->area()) < 1e-6 &&
               center() == otherTrap->center();
    }
};