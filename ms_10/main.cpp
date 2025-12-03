#include <iostream>
#include <vector>
#include <memory>
#include "TriangleHierarchy.h"

int main() {
    using namespace Geometry;
    std::cout << "=== Lab 10 Variant 12 ===\n";

    try {
        // 1. За сторонами
        TriangleSides t1(3, 4, 5);
        t1.printType();
        std::cout << "Median to a: " << t1.getMedianLength(0) << "\n";
        std::cout << "Midline parallel to c: " << t1.getMidlineLength(2) << "\n";

        // 2. За вершинами
        TriangleVertices t2({ 0, 0 }, { 3, 0 }, { 0, 4 });
        t2.printType();

        // 3. За медіанами (відновлюємо трикутник 3,4,5)
        // Медіани: ~4.27, ~3.60, 2.5
        auto t3 = TriangleSides::createFromMedians(4.272, 3.606, 2.5);
        std::cout << "Created from medians: ";
        t3.printType();

        // 4. Прямокутний трикутник
        RightTriangle tr(6, 8);
        tr.printType();
        std::cout << "Inradius: " << tr.getInradius() << "\n";
        std::cout << "Circumradius: " << tr.getCircumradius() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}