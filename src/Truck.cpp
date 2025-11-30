#include "Truck.h"
#include "Vehicle.h"
#include "Model.h"
#include "Warehouse.h"
#include <fstream>
#include <sstream>
#include "SimulationException.h"


Truck::Truck(const string &name, const string &fileName)
        : Vehicle(name, Point(0, 0)), currentStopIndex(0), cratesCarried(0) {
    loadRoute(fileName);

    if (!route.empty()) {
        double startTime = route[0].departureTime;

        // if departure time is 0, start moving immediately
        if (startTime == 0) {
            auto nextWarehouse = Model::getInstance().getWarehouse(route[1].warehouseName);
            if (nextWarehouse) {
                setDestination(nextWarehouse->getLocation());
                calculateSpeed();
            }
        } else {
            state = VehicleState::Parked;
        }
    }
}

void Truck::loadRoute(const string &fileName) {
    ifstream file(fileName);
    if (!file.is_open()) {
        throw FileOpenException(fileName);
    }

    string line;
    int lineNumber = 0;
    try {
        // first line
        getline(file, line);
        lineNumber++;

        istringstream iss1(line);
        string warehouseName;
        string timeStr;

        if (!getline(iss1, warehouseName, ',')) {
            throw FileException("Missing warehouse name at line " + to_string(lineNumber));
        }

        if (!getline(iss1, timeStr)) {
            throw FileException("Missing departure time at line " + to_string(lineNumber));
        }

        if (timeStr.length() < 5 || timeStr[2] != ':') {
            throw FileException("Invalid time format at line " + to_string(lineNumber));
        }

        Stop origin;
        origin.warehouseName = warehouseName;
        origin.departureTime = timeToDouble(timeStr);
        origin.arrivalTime = origin.departureTime;
        origin.crates = 0;
        route.push_back(origin);

        // other lines
        while (getline(file, line)) {
            lineNumber++;
            if (line.empty()) continue;

            istringstream iss(line);
            Stop stop;

            if (!getline(iss, stop.warehouseName, ',')) {
                throw FileException( "Missing warehouse name at line " + to_string(lineNumber));
            }

            if (!getline(iss, timeStr, ',')) {
                throw FileException( "Missing arrival time at line " + to_string(lineNumber));
            }
            stop.arrivalTime = timeToDouble(timeStr);

            if (!(iss >> stop.crates)) {
                throw FileException( "Invalid crates number at line " + to_string(lineNumber));
            }

            if (stop.crates < 0) {
                throw FileException( "Negative crates number at line " + to_string(lineNumber));
            }
            iss.ignore();

            if (!getline(iss, timeStr)) {
                throw FileException("Missing departure time at line " + to_string(lineNumber));
            }
            stop.departureTime = timeToDouble(timeStr);
            cratesCarried += stop.crates;
            route.push_back(stop);
        }
        auto warehouse = Model::getInstance().getWarehouse(origin.warehouseName);
        if (!warehouse) {
            throw WarehouseNotFoundException(origin.warehouseName);
        }

        position = warehouse->getLocation();
        warehouse->removeCrates(cratesCarried);

        for (size_t i = 1; i < route.size(); ++i) {
            if (!Model::getInstance().getWarehouse(route[i].warehouseName)) {
                throw WarehouseNotFoundException(route[i].warehouseName);
            }
        }

    } catch (const std::exception &e) {
        file.close();
        throw;
    }

    file.close();
}

double Truck::timeToDouble(const string &timeStr) {
    return stod(timeStr.substr(0, 2)) + stod(timeStr.substr(3, 2)) / 60.0;
}

void Truck::update() {
    if (state == VehicleState::OffRoad) return;

    if (state == VehicleState::MovingTo) {
        move();

        // check if we arrived at destination
        if (currentStopIndex < route.size() - 1) {
            const Stop &nextStop = route[currentStopIndex + 1];
            auto targetWarehouse = Model::getInstance().getWarehouse(nextStop.warehouseName);
            if (targetWarehouse && state == VehicleState::Parked) {
                targetWarehouse->addCrates(nextStop.crates);
                cratesCarried -= nextStop.crates;
                currentStopIndex++;
            }
        }
    }

    // check if we need to depart from curr stop
    if (state == VehicleState::Parked && currentStopIndex < route.size() - 1) {
        const Stop &currentStop = route[currentStopIndex];

        double currTime = Model::getInstance().getTime();
        if (currTime >= currentStop.departureTime) {
            const Stop &nextStop = route[currentStopIndex + 1];
            auto nextWarehouse = Model::getInstance().getWarehouse(nextStop.warehouseName);
            if (nextWarehouse) {
                setDestination(nextWarehouse->getLocation());
                calculateSpeed();
            }
        }
    }
}

void Truck::status() const {
    cout << "Truck " << name << " at ";
    position.print();
    cout << ", ";

    if (state == VehicleState::Stopped) {
        cout << "Stopped";
    } else if (state == VehicleState::Parked) {
        cout << "Parked";
    } else if (state == VehicleState::OffRoad) {
        cout << "Off road";
    } else if (state == VehicleState::MovingTo && currentStopIndex < route.size() - 1) {
        cout << "Heading to " << route[currentStopIndex + 1].warehouseName;
    }
    cout << ", Crates: " << cratesCarried << endl;
}

void Truck::offRoad() {
    state = VehicleState::OffRoad;
    speed = 0.0;
    cratesCarried = 0;
}

void Truck::calculateSpeed() {
    if (currentStopIndex < route.size() - 1) {
        const Stop &nextStop = route[currentStopIndex + 1];

        double currTime = Model::getInstance().getTime();
        double travelTime = nextStop.arrivalTime - currTime;
        if (travelTime > 0) {
            auto nextWarehouse = Model::getInstance().getWarehouse(nextStop.warehouseName);
            if (nextWarehouse) {
                double distance = getDistanceTo(nextWarehouse->getLocation());
                // distance is in coordinate units 100 km
                // speed should be in km/h
                speed = (distance * 100.0) / travelTime;
            }
        }
    }
}
