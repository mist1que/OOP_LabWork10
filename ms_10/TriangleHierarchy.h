#pragma once
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <tuple>

namespace Geometry {

    struct Point { double x, y; };

    // Абстрактний базовий клас
    class Triangle {
    protected:
        double a, b, c; // Сторони

    public:
        Triangle(double _a, double _b, double _c);
        virtual ~Triangle() = default;

        // Обчислення довжини медіани до сторони (index: 0=a, 1=b, 2=c)
        double getMedianLength(int sideIndex) const;

        // Обчислення середньої лінії паралельної стороні
        double getMidlineLength(int sideIndex) const;

        std::tuple<double, double, double> getSides() const noexcept;

        virtual void printType() const = 0; // Чисто віртуальна функція
    };

    // Реалізація 1: За сторонами + Створення через медіани
    class TriangleSides : public Triangle {
    public:
        TriangleSides(double _a, double _b, double _c);

        // Статичний метод для створення трикутника за медіанами
        static TriangleSides createFromMedians(double ma, double mb, double mc);

        void printType() const override;
    };

    // Реалізація 2: За вершинами
    class TriangleVertices : public Triangle {
    public:
        TriangleVertices(Point p1, Point p2, Point p3);
        void printType() const override;
    };

    // Реалізація 3: Прямокутний трикутник (спадкоємець TriangleSides)
    class RightTriangle : public TriangleSides {
    public:
        RightTriangle(double leg1, double leg2); // Катети

        double getInradius() const;     // Радіус вписаного кола
        double getCircumradius() const; // Радіус описаного кола

        void printType() const override;
    };

}