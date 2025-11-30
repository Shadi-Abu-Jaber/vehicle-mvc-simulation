#ifndef ADVANCE_OOP_HW3_STATETROOPER_H
#define ADVANCE_OOP_HW3_STATETROOPER_H

#include "Geometry.h"
#include "Vehicle.h"
#include <string>
#include <memory>
#include <vector>

class StateTrooper : public Vehicle {
private:
    std::vector<std::string> visitedWarehouses;
    std::string nextWarehouse;
    std::string startWarehouse;
    static constexpr double TROOPER_SPEED = 90.0;

public:
    StateTrooper(const std::string &name, const std::string &warehouseName);

    void update() override;

    void status() const override;

    void setDestination(const std::string &warehouseName);

private:
    std::string findNextWarehouse();

    bool hasVisited(const std::string &warehouseName) const;
};


#endif //ADVANCE_OOP_HW3_STATETROOPER_H
