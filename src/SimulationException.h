#ifndef ADVANCE_OOP_HW3_SIMULATIONEXCEPTION_H
#define ADVANCE_OOP_HW3_SIMULATIONEXCEPTION_H

#include <exception>

class SimulationException : public std::exception {
protected:
    std::string message;

public:
    explicit SimulationException(std::string msg) : message(std::move(msg)) {}

    const char *what() const noexcept override { return message.c_str(); }
};

class FileException : public SimulationException {
public:
    explicit FileException(const std::string &msg)
            : SimulationException("File Error: " + msg) {}
};

class FileOpenException : public FileException {
public:
    explicit FileOpenException(const std::string &filename)
            : FileException("Cannot open file: " + filename) {}
};

class DuplicateNameException : public SimulationException {
public:
    explicit DuplicateNameException(const std::string &type, const std::string &name)
            : SimulationException(type + " with name " + name + " already exists") {}
};

class WarehouseNotFoundException : public SimulationException {
public:
    explicit WarehouseNotFoundException(const std::string &name)
            : SimulationException("Warehouse " + name + " does not exist") {}
};

class InvalidCommandException : public SimulationException {
public:
    InvalidCommandException() : SimulationException("Unknown command") {}

    explicit InvalidCommandException(const std::string &command)
            : SimulationException("Invalid command: " + command) {}
};

class InvalidArgumentException : public SimulationException {
public:
    explicit InvalidArgumentException(const std::string &expected)
            : SimulationException("ERROR: Expected " + expected) {}
};

class MissingArgumentException : public SimulationException {
public:
    explicit MissingArgumentException(const std::string &argument)
            : SimulationException("Missing argument: " + argument) {}
};

class InvalidSizeException : public SimulationException {
public:
    explicit InvalidSizeException(bool tooSmall)
            : SimulationException("New map size is " + std::string(tooSmall ? "too small" : "too big")) {}
};

class InvalidScaleException : public SimulationException {
public:
    InvalidScaleException()
            : SimulationException("New map scale must be positive") {}
};

class UsageException : public SimulationException {
public:
    explicit UsageException(const std::string &msg)
            : SimulationException("Usage: " + msg + " -w <warehouse_file> -t <truck_file1> [<truck_file2> ...]") {}
};

class InvalidOperationException : public SimulationException {
public:
    explicit InvalidOperationException(const std::string &vehicleType, const std::string &operation)
            : SimulationException(operation + " is not available for " + vehicleType) {}
};

#endif //ADVANCE_OOP_HW3_SIMULATIONEXCEPTION_H
