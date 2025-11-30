#include "Model.h"
#include "Warehouse.h"
#include "View.h"
#include "StateTrooper.h"
#include "Chopper.h"
#include "Truck.h"
#include <fstream>
#include <sstream>
#include "SimulationException.h"

using namespace std;

std::unique_ptr<Model> Model::instance = nullptr;

Model::Model() : currentTime(0), viewPtr(nullptr) {
    auto frankfurt = make_shared<Warehouse>("Frankfurt", Point(40.0, 10.0), 100000);
    warehouses.push_back(frankfurt);
    warehouseMap["Frankfurt"] = frankfurt;
}

Model &Model::getInstance() {
    if (!instance) {
        instance = std::unique_ptr<Model>(new Model());
    }
    return *instance;
}

void Model::init(const string &warehouseFile, const vector<string> &truckFiles) {
    loadWarehouses(warehouseFile);

    for (const auto &truckFile: truckFiles) {
        createTruck(truckFile);
    }
    notify();
}

void Model::loadWarehouses(const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw FileOpenException(filename);
    }

    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        lineNumber++;
        if (line.empty()) continue;

        istringstream iss(line);
        string name;
        double x, y;
        int inventory;
        char ch;

        if (!getline(iss, name, ',')) {
            throw FileException("Missing warehouse name at line " + to_string(lineNumber));
        }
        if (!(iss >> ch) || ch != '(') {
            throw FileException("Expected '(' at line " + to_string(lineNumber));
        }

        if (!(iss >> x >> ch >> y >> ch >> ch >> inventory)) {
            throw FileException("Invalid coordinate/inventory format at line " + to_string(lineNumber));
        }

        if (ch != ',') {
            throw FileException("Expected '),' after coordinates at line " + to_string(lineNumber));
        }

        if (warehouseMap.find(name) != warehouseMap.end()) {
            throw DuplicateNameException("warehouse",name);
        }

        if (inventory < 0) {
            throw FileException("Negative inventory at line " + to_string(lineNumber));
        }

        auto warehouse = make_shared<Warehouse>(name, Point(x, y), inventory);
        warehouses.push_back(warehouse);
        warehouseMap[name] = warehouse;
    }
    file.close();
}

void Model::createTruck(const string &filename) {
    size_t lastDot = filename.find_last_of('.');
    string truckName = filename.substr(0, lastDot);

    if (vehicleMap.find(truckName) != vehicleMap.end()) {
        throw DuplicateNameException("Vehicle",truckName);
    }

    auto truck = make_shared<Truck>(truckName, filename);
    vehicles.push_back(truck);
    vehicleMap[truckName] = truck;
}

void Model::createChopper(const string &name, double x, double y) {
    if (vehicleMap.find(name) != vehicleMap.end()) {
        throw DuplicateNameException("Vehicle",name);
    }

    auto chopper = make_shared<Chopper>(name, Point(x, y));
    vehicles.push_back(chopper);
    vehicleMap[name] = chopper;
    notify();
}

void Model::createStateTrooper(const string &name, const string &warehouseName) {
    if (vehicleMap.find(name) != vehicleMap.end()) {
        throw DuplicateNameException("Vehicle",name);
    }

    if (warehouseMap.find(warehouseName) == warehouseMap.end()) {
        throw WarehouseNotFoundException(warehouseName);
    }

    auto trooper = make_shared<StateTrooper>(name, warehouseName);
    vehicles.push_back(trooper);
    vehicleMap[name] = trooper;
    notify();
}

void Model::go() {
    currentTime++;

    for (auto &vehicle: vehicles) {
        vehicle->update();
    }
    notify();
}

void Model::notify() {
    if (viewPtr) {
        viewPtr->update();
    }
}

shared_ptr<Vehicle> Model::getVehicle(const string &name) {
    auto it = vehicleMap.find(name);
    if (it != vehicleMap.end()) {
        return it->second;
    }
    return nullptr;
}

shared_ptr<Warehouse> Model::getWarehouse(const string &name) {
    auto it = warehouseMap.find(name);
    if (it != warehouseMap.end()) {
        return it->second;
    }
    return nullptr;
}

shared_ptr<Truck> Model::getTruck(const string &name) {
    auto vehicle = getVehicle(name);
    if (vehicle) {
        return dynamic_pointer_cast<Truck>(vehicle);
    }
    return nullptr;
}

void Model::status() const {
    for (const auto &warehouse: warehouses) {
        warehouse->status();
    }

    for (const auto &vehicle: vehicles) {
        vehicle->status();
    }
}

void Model::attach(std::shared_ptr<View> view) {
    viewPtr = std::move(view);
    notify();
}
