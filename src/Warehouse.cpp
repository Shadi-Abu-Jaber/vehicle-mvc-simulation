#include "Warehouse.h"

using namespace std;

Warehouse::Warehouse(string name, const Point &location, int initialInventory)
        : name(std::move(name)), location(location), inventory(initialInventory) {}

void Warehouse::addCrates(int amount) {
    inventory += amount;
}

int Warehouse::removeCrates(int amount) {
    int actualRemoved = min(amount, inventory);
    inventory -= actualRemoved;
    return actualRemoved;
}

void Warehouse::status() const {
    cout << "Warehouse " << name << " at position ";
    location.print();
    cout << ", Inventory: " << inventory << endl;
}
