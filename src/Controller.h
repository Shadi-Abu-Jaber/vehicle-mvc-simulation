#ifndef ADVANCE_OOP_HW3_CONTROLLER_H
#define ADVANCE_OOP_HW3_CONTROLLER_H

#include "View.h"
#include <memory>
#include <string>
#include <vector>


class Controller {
private:
    std::shared_ptr<View> viewPtr;

public:
    Controller();

    ~Controller();

    void run(int argc, char *argv[]);

private:
    void processCommand();

    static void vehicleCommand(istringstream &iss, string &firstWord);
};

#endif //ADVANCE_OOP_HW3_CONTROLLER_H