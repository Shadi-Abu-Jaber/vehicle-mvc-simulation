#ifndef ADVANCE_OOP_HW3_GEOMETRY_H
#define ADVANCE_OOP_HW3_GEOMETRY_H

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

double to_radians(double theta_d);

typedef struct Point {
    double x;
    double y;

    Point();

    Point(double x, double y);

    bool operator==(const Point &rhs) const;

    void print() const;
} Point;

#endif