#pragma once
#include "figure.h"
#include <cmath>
#include <memory>
#include <algorithm>
#include <vector>

template<Scalar T>
class Rectangle : public Figure<T> {
private:
    std::unique_ptr<Point<T>> points_[4];

    double distance(const Point<T>& p1, const Point<T>& p2) const {
        T dx = p1.x - p2.x;
        T dy = p1.y - p2.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    void validateAndOrderPoints(Point<T>& p1, Point<T>& p2, Point<T>& p3, Point<T>& p4) {
        std::vector<Point<T>> points = {p1, p2, p3, p4};

        T center_x = (p1.x + p2.x + p3.x + p4.x) / 4;
        T center_y = (p1.y + p2.y + p3.y + p4.y) / 4;
        Point<T> center(center_x, center_y);

        std::sort(points.begin(), points.end(), [&center](const Point<T>& a, const Point<T>& b) {
            double angle_a = std::atan2(a.y - center.y, a.x - center.x);
            double angle_b = std::atan2(b.y - center.y, b.x - center.x);
            return angle_a < angle_b;
        });

        double d1 = distance(points[0], points[1]);
        double d2 = distance(points[1], points[2]);
        double d3 = distance(points[2], points[3]);
        double d4 = distance(points[3], points[0]);
        double diag1 = distance(points[0], points[2]);
        double diag2 = distance(points[1], points[3]);

        if (!(std::abs(d1 - d3) < 1e-6 && std::abs(d2 - d4) < 1e-6 &&
              std::abs(diag1 - diag2) < 1e-6)) {
            throw std::invalid_argument("Points do not form a valid rectangle");
        }

        p1 = points[0];
        p2 = points[1];
        p3 = points[2];
        p4 = points[3];
    }

public:
    Rectangle(const Point<T>& p1, const Point<T>& p2,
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
        double width = distance(*points_[0], *points_[1]);
        double height = distance(*points_[1], *points_[2]);
        return width * height;
    }

    void print(std::ostream& os) const override {
        os << "Rectangle: ";
        for (int i = 0; i < 4; ++i) {
            os << *points_[i];
            if (i < 3) os << " ";
        }
    }

    bool operator==(const Figure<T>& other) const override {
        const Rectangle* otherRect = dynamic_cast<const Rectangle*>(&other);
        if (!otherRect) return false;

        return std::abs(area() - otherRect->area()) < 1e-6 &&
               center() == otherRect->center();
    }
};