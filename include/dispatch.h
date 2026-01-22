#ifndef DISPATCH_H
#define DISPATCH_H

#include <vector>
#include "driver.h"
#include "rider.h"


Driver* dispatchDriver(

    Rider& rider,
    std::vector<Driver> &drivers,
    double maxPickupDistance


);

#endif