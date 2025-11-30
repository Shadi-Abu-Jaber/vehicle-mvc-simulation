#include "Controller.h"
#include "Model.h"
#include "View.h"
#include "Chopper.h"
#include "StateTrooper.h"
#include "SimulationException.h"
#include <sstream>

using namespace std;

Controller::Controller() : viewPtr(nullptr) {}

Controller::~Controller() {
    Model::destroy();
}

void Controller::run(int argc, char *argv[]) {
    try {
        string warehouseFile;
        vector<string> truckFiles;

        for (int i = 1; i < argc; i++) {
            string arg = argv[i];
            if (arg == "-w" && i + 1 < argc) {
                warehouseFile = argv[++i];
            } else if (arg == "-t") {
                while (i + 1 < argc) {
                    truckFiles.emplace_back(argv[++i]);
                }
            }
        }

        if (warehouseFile.empty() || truckFiles.empty()) {
            throw UsageException(argv[0]);
        }

        Model &model = Model::getInstance();
        model.init(warehouseFile, truckFiles);

        viewPtr = std::make_shared<View>();
        model.attach(viewPtr);

        while (true) {
            cout << "Time " << model.getTime() << ": Enter command: ";
            processCommand();
        }

    } catch (const exception &e) {
        cerr << "ERROR: " << e.what() << endl;
        exit(1);
    }
}

void Controller::processCommand() {
    string line;
    getline(cin, line);
    if (line.empty()) return;

    try {
        istringstream iss(line);
        string firstWord;
        iss >> firstWord;

        if (firstWord == "exit") {
            exit(0);
        } else if (firstWord == "default") {
            viewPtr->setDefault();
        } else if (firstWord == "size") {
            int s;
            if (!(iss >> s)) throw InvalidArgumentException("an integer");
            viewPtr->setSize(s);
        } else if (firstWord == "zoom") {
            double z;
            if (!(iss >> z)) throw InvalidArgumentException("a double");
            viewPtr->setScale(z);
        } else if (firstWord == "pan") {
            double x, y;
            if (!(iss >> x >> y)) throw InvalidArgumentException("two doubles");
            viewPtr->setOrigin(x, y);
        } else if (firstWord == "show") {
            viewPtr->show();
        } else if (firstWord == "status") {
            Model::getInstance().status();
        } else if (firstWord == "go") {
            Model::getInstance().go();
        } else if (firstWord == "create") {
            string name, type;
            if (!(iss >> name >> type)) throw InvalidCommandException("create");

            if (type == "Chopper") {
                char ch;
                double x, y;
                if (!(iss >> ch >> x >> ch >> y >> ch)) {
                    throw InvalidArgumentException("(x, y)");
                }
                Model::getInstance().createChopper(name, x, y);
            } else if (type == "State_trooper") {
                string warehouse;
                if (!(iss >> warehouse)) throw MissingArgumentException("warehouse name");
                Model::getInstance().createStateTrooper(name, warehouse);
            } else {
                throw InvalidArgumentException("vehicle type (Chopper or State_trooper)");
            }
        } else {
            vehicleCommand(iss, firstWord);
        }
    } catch (const exception &e) {
        cout << e.what() << endl;
    }
}

void Controller::vehicleCommand(istringstream &iss, string &firstWord) {
    Model &model = Model::getInstance();
    auto vehicle = model.getVehicle(firstWord);
    if (vehicle) {
        string command;
        if (!(iss >> command)) return;

        if (command == "stop") {
            vehicle->stop();
        } else if (command == "course") {
            double angle, speed = 90.0;
            if (!(iss >> angle)) throw InvalidArgumentException("angle");

            if (auto chopper = dynamic_pointer_cast<Chopper>(vehicle)) {
                if (!(iss >> speed)) throw InvalidArgumentException("speed for Chopper");
                chopper->setCourse(angle, speed);
            } else {
                vehicle->setCourse(angle, speed);
            }
        } else if (command == "position") {
            double x, y, speed = 90.0;
            if (!(iss >> x >> y)) throw InvalidArgumentException("coordinates");

            if (auto chopper = dynamic_pointer_cast<Chopper>(vehicle)) {
                if (!(iss >> speed)) throw InvalidArgumentException("speed for Chopper");
                chopper->setPosition(Point(x, y), speed);
            } else {
                vehicle->setDestination(Point(x, y));
            }
        } else if (command == "destination") {
            if (auto trooper = dynamic_pointer_cast<StateTrooper>(vehicle)) {
                string warehouse;
                if (!(iss >> warehouse)) throw MissingArgumentException("warehouse name");
                trooper->setDestination(warehouse);
            } else {
                throw InvalidOperationException(vehicle->getName(), "destination");
            }
        } else if (command == "attack") {
            if (auto chopper = dynamic_pointer_cast<Chopper>(vehicle)) {
                string truck;
                if (!(iss >> truck)) throw MissingArgumentException("truck name");
                chopper->attack(truck);
            } else {
                throw InvalidOperationException(vehicle->getName(), "attack");
            }
        } else {
            throw InvalidCommandException(command);
        }
        model.notify();

    } else {
        throw InvalidCommandException();
    }
}
