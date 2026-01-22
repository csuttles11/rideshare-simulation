#include "dispatch.h"
#include <cmath>
#include <limits>

static double distance(double x1, double y1, double x2, double y2) {
    return std::sqrt((x1 - x2) * (x1 - x2) +
                     (y1 - y2) * (y1 - y2));
}

Driver* dispatchDriver(
    Rider& rider,
    std::vector<Driver>& drivers,
    double maxPickupDistance
) {
    Driver* bestDriver = nullptr;
    double bestDistance = std::numeric_limits<double>::max();

    for (auto& driver : drivers) {
        if (!driver.available) continue;

        double dist = distance(
            rider.pickupX, rider.pickupY,
            driver.x, driver.y
        );

        if (dist > maxPickupDistance) continue;

        if (dist < bestDistance) {
            bestDistance = dist;
            bestDriver = &driver;
        }
    }

    return bestDriver;
}
