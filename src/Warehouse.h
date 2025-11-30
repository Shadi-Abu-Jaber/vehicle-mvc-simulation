#ifndef ADVANCE_OOP_HW3_WAREHOUSE_H
#define ADVANCE_OOP_HW3_WAREHOUSE_H

#include "Geometry.h"
#include <string>

class Warehouse {
private:
    std::string name;
    Point location;
    int inventory;

public:
    Warehouse(std::string name, const Point &location, int initialInventory);

    const std::string &getName() const { return name; }

    const Point &getLocation() const { return location; }

    void addCrates(int amount);

    int removeCrates(int amount);

    void status() const;
};


#endif //ADVANCE_OOP_HW3_WAREHOUSE_H
