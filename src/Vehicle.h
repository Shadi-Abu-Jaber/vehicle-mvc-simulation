#ifndef ADVANCE_OOP_HW3_VEHICLE_H
#define ADVANCE_OOP_HW3_VEHICLE_H

#include "Geometry.h"
#include <string>

enum class VehicleState {
    Stopped,
    Parked,
    OffRoad,
    MovingTo,
    MovingOnCourse
};

class Vehicle {
protected:
    std::string name;
    Point position;
    double speed;
    VehicleState state;
    Point destination;
    double course;

public:
    Vehicle(std::string name, const Point &position);

    virtual ~Vehicle() = default;

    virtual void update() = 0;

    virtual void status() const = 0;

    virtual void stop();

    void setDestination(const Point &dest);

    void setCourse(double degrees, double vehicleSpeed);

    const std::string &getName() const { return name; }

    const Point &getPosition() const { return position; }

    void move();

    double getDistanceTo(const Point &p) const;
};

#endif //ADVANCE_OOP_HW3_VEHICLE_H
