#ifndef ADVANCE_OOP_HW3_MODEL_H
#define ADVANCE_OOP_HW3_MODEL_H


#include <memory>
#include <vector>
#include <map>
#include <string>

class Vehicle;

class Warehouse;

class Truck;

class StateTrooper;

class Chopper;

class View;

class Model {
private:
    static std::unique_ptr<Model> instance;

    std::vector<std::shared_ptr<Warehouse>> warehouses;
    std::vector<std::shared_ptr<Vehicle>> vehicles;
    std::map<std::string, std::shared_ptr<Vehicle>> vehicleMap;
    std::map<std::string, std::shared_ptr<Warehouse>> warehouseMap;

    int currentTime;
    std::shared_ptr<View> viewPtr;

    Model();

public:
    Model(const Model &) = delete;

    Model &operator=(const Model &) = delete;

    static Model &getInstance();

    static void destroy() { instance.reset(); }

    void init(const std::string &warehouseFile, const std::vector<std::string> &truckFiles);

    void attach(std::shared_ptr<View> view);

    void notify();

    void go();

    int getTime() const { return currentTime; }

    void createChopper(const std::string &name, double x, double y);

    void createStateTrooper(const std::string &name, const std::string &warehouseName);

    std::shared_ptr<Vehicle> getVehicle(const std::string &name);

    std::shared_ptr<Warehouse> getWarehouse(const std::string &name);

    std::shared_ptr<Truck> getTruck(const std::string &name);

    const std::vector<std::shared_ptr<Vehicle>> &getVehicles() const { return vehicles; }

    const std::vector<std::shared_ptr<Warehouse>> &getWarehouses() const { return warehouses; }

    void status() const;

private:
    void loadWarehouses(const std::string &filename);

    void createTruck(const std::string &filename);
};


#endif //ADVANCE_OOP_HW3_MODEL_H
