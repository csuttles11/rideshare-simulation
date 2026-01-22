#ifndef DRIVER_H
#define DRIVER_H

struct Driver {
    int id;
    double x, y;
    bool available;
    double available_at;

    Driver(int id_, double x_, double y_)
        : id(id_), x(x_), y(y_), available(true), available_at(0.0) {}

    Driver(int id_, double x_, double y_, bool available_, double available_at_)
        : id(id_), x(x_), y(y_),
          available(available_), available_at(available_at_) {}
};

#endif
