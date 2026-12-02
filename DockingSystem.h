#pragma once
#include "FlightController.h"
#include <QString>
class DockingSystem {
public:
    static constexpr float targetZ=7.7f;
    bool attempt(FlightController& ship);
    QString status(const FlightController& ship) const;
    float distance(const FlightController& ship) const;
};
