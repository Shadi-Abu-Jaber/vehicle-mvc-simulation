#ifndef ADVANCE_OOP_HW3_CHOPPER_H
#define ADVANCE_OOP_HW3_CHOPPER_H

#include "Geometry.h"
#include "Vehicle.h"
#include <string>
#include <memory>
#include <vector>

class Chopper : public Vehicle {
private:
    double attackRange;
    std::string attackTarget;
    static constexpr double MAX_SPEED = 170.0;
    static constexpr double MAX_RANGE = 20.0;

public:
    Chopper(const std::string &name, const Point &position);

    void update() override;

    void status() const override;

    void setCourse(double degrees, double speed);

    void setPosition(const Point &dest, double speed);

    void attack(const std::string &truckName);

    void increaseRange();

    void decreaseRange();

private:
    bool executeAttack();
};


#endif //ADVANCE_OOP_HW3_CHOPPER_H
