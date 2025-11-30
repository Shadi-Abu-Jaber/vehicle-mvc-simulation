#include "Vehicle.h"
#include "Truck.h"
#include "Model.h"

using namespace std;

Vehicle::Vehicle(string name, const Point &position)
        : name(std::move(name)), position(position), speed(0.0), state(VehicleState::Stopped), course(0.0) {}

void Vehicle::stop() {
    state = VehicleState::Stopped;
    speed = 0;
}

void Vehicle::setDestination(const Point &dest) {
    destination = dest;
    state = VehicleState::MovingTo;
}

void Vehicle::setCourse(double degrees, double vehicleSpeed) {
    course = degrees;
    speed = vehicleSpeed;
    state = VehicleState::MovingOnCourse;
}

void Vehicle::move() {
    // speed is in km/h, but position units are in 100km So we need to convert
    double speedInUnits = speed / 100;

    if (state == VehicleState::MovingTo) {
        double dx = destination.x - position.x;
        double dy = destination.y - position.y;
        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance <= speedInUnits) {
            // reached destination
            position = destination;
            if (dynamic_cast<Truck *>(this)) {
                state = VehicleState::Parked;
            }
        } else {
            // move to destination
            double ratio = speedInUnits / distance;
            position.x += dx * ratio;
            position.y += dy * ratio;
        }
    } else if (state == VehicleState::MovingOnCourse) {
        double radians = to_radians(course);
        position.x += speedInUnits * sin(radians);
        position.y += speedInUnits * cos(radians);
    }
}

double Vehicle::getDistanceTo(const Point &p) const {
    double dx = p.x - position.x;
    double dy = p.y - position.y;
    return sqrt(dx * dx + dy * dy);
}
