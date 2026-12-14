#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Handles invalid character movement.
class InvalidMoveException : public std::runtime_error {
public:
    explicit InvalidMoveException(const std::string& message)
        : std::runtime_error(message) {}
};

// Handles invalid attacks, abilities, and item actions.
class InvalidActionException : public std::runtime_error {
public:
    explicit InvalidActionException(const std::string& message)
        : std::runtime_error(message) {}
};

#endif