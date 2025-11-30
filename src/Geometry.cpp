#include "Geometry.h"
#include <cmath>

const double pi = 2. * atan2(1., 0.);

double to_radians(double theta_d) {
    return theta_d * pi / 180.0;
}

Point::Point() {
    x = 0.0;
    y = 0.0;
}

Point::Point(double x, double y) : x(x), y(y) {}

bool Point::operator==(const Point &rhs) const {
    return x == rhs.x && y == rhs.y;
}

void Point::print() const {
    cout << setprecision(2) << fixed << "(" << x << ", " << y << ")";
}
