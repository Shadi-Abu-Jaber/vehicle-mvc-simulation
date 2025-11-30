#include "Chopper.h"
#include "StateTrooper.h"
#include "Vehicle.h"
#include "Truck.h"
#include "Model.h"

Chopper::Chopper(const string &name, const Point &position)
        : Vehicle(name, position), attackRange(2.0) {
    state = VehicleState::Stopped;
}

void Chopper::update() {
    if (state == VehicleState::MovingTo || state == VehicleState::MovingOnCourse) {
        move();
    }

    if (!attackTarget.empty()) {
        executeAttack();
        attackTarget.clear();
    }
}

void Chopper::increaseRange() {
    if (attackRange < MAX_RANGE) {
        attackRange += 1.0;
    }
}

void Chopper::decreaseRange() {
    if (attackRange > 2.0) {
        attackRange -= 1.0;
    }
}

void Chopper::status() const {
    cout << "Chopper " << name << " at ";
    position.print();
    cout << ", ";

    if (state == VehicleState::Stopped) {
        cout << "Stopped";
    } else if (state == VehicleState::MovingTo) {
        cout << "Heading to position";
    } else if (state == VehicleState::MovingOnCourse) {
        cout << "Heading on course " << course << " deg, speed " << speed << " km/h";
    }
    cout << endl;
}

void Chopper::setCourse(double degrees, double spd) {
    if (spd > MAX_SPEED) {
        spd = MAX_SPEED;
    }
    Vehicle::setCourse(degrees, spd);
}

void Chopper::setPosition(const Point &dest, double spd) {
    if (spd > MAX_SPEED) {
        spd = MAX_SPEED;
    }
    speed = spd;
    setDestination(dest);
}

void Chopper::attack(const string &truckName) {
    attackTarget = truckName;
}

bool Chopper::executeAttack() {
    auto truck = Model::getInstance().getTruck(attackTarget);
    if (!truck) return false;

    double distance = getDistanceTo(truck->getPosition());
    if (distance > attackRange) {
        decreaseRange();
        state = VehicleState::Stopped;
        return false;
    }

    auto vehicles = Model::getInstance().getVehicles();
    for (const auto &vehicle: vehicles) {
        if (auto trooper = dynamic_pointer_cast<StateTrooper>(vehicle)) {
            if (getDistanceTo(trooper->getPosition()) <= 10.0) {
                decreaseRange();
                state = VehicleState::Stopped;
                return false;
            }
        }
    }

    truck->offRoad();
    state = VehicleState::Stopped;
    increaseRange();
    return true;
}
