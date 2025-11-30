#include "StateTrooper.h"
#include "Model.h"
#include "Warehouse.h"
#include <limits>
#include <algorithm>

StateTrooper::StateTrooper(const string &name, const string &warehouseName)
        : Vehicle(name, Point(0, 0)), startWarehouse(warehouseName) {
    speed = TROOPER_SPEED;
    auto warehouse = Model::getInstance().getWarehouse(warehouseName);
    if (warehouse) {
        position = warehouse->getLocation();
        visitedWarehouses.emplace_back(warehouseName);
        nextWarehouse = findNextWarehouse();
        setDestination(nextWarehouse);
    }
}

void StateTrooper::update() {
    if (state == VehicleState::MovingTo) {
        move();

        // check if arrived at warehouse
        auto warehouse = Model::getInstance().getWarehouse(nextWarehouse);
        if (warehouse && position == warehouse->getLocation()) {
            if (warehouse->getName() == startWarehouse) {
                state = VehicleState::Stopped;
                return;
            }
            visitedWarehouses.push_back(nextWarehouse);
            string warehouseName = findNextWarehouse();
            setDestination(warehouseName);

        }
    } else if (state == VehicleState::MovingOnCourse) {
        move();
    }
}

void StateTrooper::status() const {
    cout << "State_trooper " << name << " at ";
    position.print();
    cout << ", ";

    if (state == VehicleState::Stopped) {
        cout << "Stopped";
    } else if (state == VehicleState::Parked) {
        cout << "Parked";
    } else if (state == VehicleState::MovingTo) {
        cout << "Heading to " << nextWarehouse;
    } else if (state == VehicleState::MovingOnCourse) {
        cout << "Heading on course " << course << " deg";
    }
    cout << ", speed " << speed << " km/h" << endl;
}

void StateTrooper::setDestination(const string &warehouseName) {
    auto warehouse = Model::getInstance().getWarehouse(warehouseName);
    if (warehouse) {
        nextWarehouse = warehouseName;
        Vehicle::setDestination(warehouse->getLocation());
    }
}

string StateTrooper::findNextWarehouse() {
    auto warehouses = Model::getInstance().getWarehouses();
    string closestWarehouse;
    double minDistance = numeric_limits<double>::max();

    for (const auto &wh: warehouses) {
        if (!hasVisited(wh->getName())) {
            double dist = getDistanceTo(wh->getLocation());
            if (dist < minDistance || (dist == minDistance && wh->getName() < closestWarehouse)) {
                minDistance = dist;
                closestWarehouse = wh->getName();
            }
        }
    }

    // if all warehouses visited, reset and go back to start
    if (closestWarehouse.empty() && visitedWarehouses.size() > 1) {
        visitedWarehouses.clear();
        visitedWarehouses.push_back(nextWarehouse);
        return startWarehouse;
    }
    return closestWarehouse;
}

bool StateTrooper::hasVisited(const string &warehouseName) const {
    return find(visitedWarehouses.begin(), visitedWarehouses.end(), warehouseName) != visitedWarehouses.end();
}
