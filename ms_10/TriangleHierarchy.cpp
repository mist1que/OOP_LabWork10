#include "TriangleHierarchy.h"

namespace Geometry {

    // --- Triangle ---
    Triangle::Triangle(double _a, double _b, double _c) : a(_a), b(_b), c(_c) {
        if (a <= 0 || b <= 0 || c <= 0)
            throw std::invalid_argument("Sides must be positive");

        if (a + b <= c || a + c <= b || b + c <= a)
            throw std::invalid_argument("Triangle inequality violated");
    }

    double Triangle::getMedianLength(int sideIndex) const {
        // Формула медіани: m_a = 0.5 * sqrt(2b^2 + 2c^2 - a^2)
        double term1, term2, sub;
        switch (sideIndex) {
        case 0: term1 = 2 * b * b; term2 = 2 * c * c; sub = a * a; break;
        case 1: term1 = 2 * a * a; term2 = 2 * c * c; sub = b * b; break;
        case 2: term1 = 2 * a * a; term2 = 2 * b * b; sub = c * c; break;
        default: throw std::out_of_range("Invalid side index");
        }
        return 0.5 * std::sqrt(term1 + term2 - sub);
    }

    double Triangle::getMidlineLength(int sideIndex) const {
        switch (sideIndex) {
        case 0: return a / 2.0;
        case 1: return b / 2.0;
        case 2: return c / 2.0;
        default: throw std::out_of_range("Invalid side index");
        }
    }

    std::tuple<double, double, double> Triangle::getSides() const noexcept {
        return { a, b, c };
    }

    // --- TriangleSides ---
    TriangleSides::TriangleSides(double _a, double _b, double _c) : Triangle(_a, _b, _c) {}

    TriangleSides TriangleSides::createFromMedians(double ma, double mb, double mc) {
        // Відновлення сторін: a = 2/3 * sqrt(2mb^2 + 2mc^2 - ma^2)
        auto calcSide = [](double mt, double m1, double m2) {
            double val = 2 * m1 * m1 + 2 * m2 * m2 - mt * mt;
            if (val <= 0) throw std::invalid_argument("Invalid medians");
            return (2.0 / 3.0) * std::sqrt(val);
            };
        return TriangleSides(calcSide(ma, mb, mc), calcSide(mb, ma, mc), calcSide(mc, ma, mb));
    }

    void TriangleSides::printType() const {
        std::cout << "[Triangle by Sides] " << a << ", " << b << ", " << c << std::endl;
    }

    // --- TriangleVertices ---
    TriangleVertices::TriangleVertices(Point p1, Point p2, Point p3) : Triangle(1, 1, 1) {
        auto dist = [](Point p1, Point p2) {
            return std::sqrt(std::pow(p2.x - p1.x, 2) + std::pow(p2.y - p1.y, 2));
            };
        // Перезаписуємо сторони
        a = dist(p2, p3);
        b = dist(p1, p3);
        c = dist(p1, p2);

        // Повторна перевірка нерівності трикутника
        if (a + b <= c || a + c <= b || b + c <= a)
            throw std::invalid_argument("Points are collinear");
    }

    void TriangleVertices::printType() const {
        std::cout << "[Triangle by Vertices] " << a << ", " << b << ", " << c << std::endl;
    }

    // --- RightTriangle ---
    RightTriangle::RightTriangle(double leg1, double leg2)
        : TriangleSides(leg1, leg2, std::sqrt(leg1* leg1 + leg2 * leg2)) {
    }

    double RightTriangle::getInradius() const {
        return (a + b - c) / 2.0; // r = (a + b - c) / 2
    }

    double RightTriangle::getCircumradius() const {
        return c / 2.0; // R = c / 2
    }

    void RightTriangle::printType() const {
        std::cout << "[Right Triangle] Legs: " << a << ", " << b << " Hyp: " << c << std::endl;
    }
}