#include "View.h"
#include "Model.h"
#include "Vehicle.h"
#include "Warehouse.h"
#include <iostream>
#include <iomanip>
#include "SimulationException.h"

using namespace std;

View::View() : size(DEFAULT_SIZE), scale(DEFAULT_SCALE), origin(-10.0, -10.0), map(size, vector<string>(size, ". ")) {}

void View::show() {
    cout << "Display size: " << size << ", scale: " << scale << ", origin: ";
    origin.print();
    cout << endl;

    for (int row = 0; row < size; row++) {
        // y-axis labels
        if (row % 3 == 0) {
            double y = origin.y + (size - 1 - row) * scale;
            cout << setw(4) << static_cast<int>(y);
        } else {
            cout << "    ";
        }
        cout << " ";

        for (int col = 0; col < size; col++) {
            cout << map[row][col];
        }
        cout << endl;
    }

    // x-axis labels
    for (int col = 0; col < size; col += 3) {
        double x = origin.x + col * scale;
        cout << setw(6) << static_cast<int>(x);
    }
    cout << endl;
}

void View::update() {
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            map[row][col] = ". ";
        }
    }

    auto placeObject = [&](const Point &location, const string &name) {
        int col = static_cast<int>((location.x - origin.x) / scale);
        int row = size - 1 - static_cast<int>((location.y - origin.y) / scale);

        if (row >= 0 && row < size && col >= 0 && col < size) {
            map[row][col] = name.substr(0, 2);
        }
    };

    Model &model = Model::getInstance();

    for (const auto &vehicle: model.getVehicles()) {
        placeObject(vehicle->getPosition(), vehicle->getName());
    }

    for (const auto &warehouse: model.getWarehouses()) {
        placeObject(warehouse->getLocation(), warehouse->getName());
    }
}

void View::setDefault() {
    scale = DEFAULT_SCALE;
    origin = Point(-10.0, -10.0);
    setSize(DEFAULT_SIZE);
}

void View::setSize(int newSize) {
    if (newSize < MIN_SIZE) {
        throw InvalidSizeException( true);
    }
    if (newSize > MAX_SIZE) {
        throw InvalidSizeException( false);
    }
    size = newSize;
    map = vector<vector<string>>(size, vector<string>(size, ". "));
    update();

}

void View::setScale(double newScale) {
    if (newScale <= 0) {
        throw InvalidScaleException();
    }
    scale = newScale;
    update();

}

void View::setOrigin(double x, double y) {
    origin.x = x;
    origin.y = y;
    update();
}
