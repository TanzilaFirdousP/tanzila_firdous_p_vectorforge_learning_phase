#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <vector>

#include "DistanceMetric.h"

using namespace std;

// Helper function to compare floating-point values
bool approximatelyEqual(double a, double b)
{
    const double EPSILON = 1e-6;
    return fabs(a - b) < EPSILON;
}

int main()
{
    EuclideanMetric euclidean;
    CosineMetric cosine;
    DotProductMetric dot;

    cout << "===== DISTANCE METRIC TESTS =====" << endl;


    // 1. EUCLIDEAN DISTANCE

    cout << "\n1. Euclidean Tests" << endl;

    assert(approximatelyEqual(
        euclidean.calculate({1, 2, 3}, {4, 5, 6}),
        sqrt(27.0)
    ));

    assert(approximatelyEqual(
        euclidean.calculate({1, 2}, {1, 2}),
        0.0
    ));

    assert(approximatelyEqual(
        euclidean.calculate({0, 0}, {3, 4}),
        5.0
    ));

    cout << "Euclidean tests passed!" << endl;


    // 2. COSINE DISTANCE

    cout << "\n2. Cosine Tests" << endl;

    // Identical direction: distance = 0
    assert(approximatelyEqual(
        cosine.calculate({1, 2}, {2, 4}),
        0.0
    ));

    // Perpendicular vectors: distance = 1
    assert(approximatelyEqual(
        cosine.calculate({1, 0}, {0, 1}),
        1.0
    ));

    // Opposite direction: distance = 2
    assert(approximatelyEqual(
        cosine.calculate({1, 0}, {-1, 0}),
        2.0
    ));

    cout << "Cosine tests passed!" << endl;


    // 3. DOT PRODUCT DISTANCE

    cout << "\n3. Dot Product Tests" << endl;

    assert(approximatelyEqual(
        dot.calculate({1, 2, 3}, {4, 5, 6}),
        -32.0
    ));

    assert(approximatelyEqual(
        dot.calculate({1, 0}, {0, 1}),
        0.0
    ));

    assert(approximatelyEqual(
        dot.calculate({1, 0}, {-2, 0}),
        2.0
    ));

    cout << "Dot Product tests passed!" << endl;


    // 4. INVALID DIMENSIONS

    cout << "\n4. Invalid Dimension Tests" << endl;

    bool exceptionCaught = false;

    try {
        euclidean.calculate({1, 2}, {1, 2, 3});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        cosine.calculate({1, 2}, {1});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        dot.calculate({1}, {1, 2});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    cout << "Invalid dimension tests passed!" << endl;


    // 5. EMPTY VECTOR TESTS

    cout << "\n5. Empty Vector Tests" << endl;

    exceptionCaught = false;

    try {
        euclidean.calculate({}, {});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        cosine.calculate({}, {});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        dot.calculate({}, {});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    cout << "Empty vector tests passed!" << endl;


    // 6. ZERO VECTOR IN COSINE

    cout << "\n6. Zero Vector Tests" << endl;

    exceptionCaught = false;

    try {
        cosine.calculate({0, 0}, {1, 2});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    exceptionCaught = false;

    try {
        cosine.calculate({1, 2}, {0, 0});
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    cout << "Zero vector tests passed!" << endl;


    cout << "\n===== ALL DISTANCE TESTS PASSED =====" << endl;

    return 0;
}