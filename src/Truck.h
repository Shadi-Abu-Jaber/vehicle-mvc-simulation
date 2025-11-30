#ifndef ADVANCE_OOP_HW3_TRUCK_H
#define ADVANCE_OOP_HW3_TRUCK_H

#include "Geometry.h"
#include "Vehicle.h"
#include <string>
#include <memory>
#include <vector>

class Truck : public Vehicle {
private:
    struct Stop {
        std::string warehouseName;
        double arrivalTime;
        int crates;
        double departureTime;
    };

    std::vector<Stop> route;
    size_t currentStopIndex;
    int cratesCarried;

public:
    Truck(const std::string &name, const std::string &fileName);

    void update() override;

    void status() const override;

    void offRoad();

private:
    void loadRoute(const std::string &fileName);

    void calculateSpeed();

    static double timeToDouble(const string &timeStr);
};


#endif //ADVANCE_OOP_HW3_TRUCK_H
