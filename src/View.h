#ifndef ADVANCE_OOP_HW3_VIEW_H
#define ADVANCE_OOP_HW3_VIEW_H

#include "Geometry.h"
#include <vector>
#include <string>

class View {
private:
    int size;
    double scale;
    Point origin;
    vector<vector<string>> map;

    static constexpr int MIN_SIZE = 6;
    static constexpr int MAX_SIZE = 30;
    static constexpr int DEFAULT_SIZE = 25;
    static constexpr double DEFAULT_SCALE = 2.0;

public:
    View();

    void show();

    void update();

    void setDefault();

    void setSize(int newSize);

    void setScale(double newScale);

    void setOrigin(double x, double y);
};

#endif //ADVANCE_OOP_HW3_VIEW_H
