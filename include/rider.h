#ifndef RIDER_H
#define RIDER_H

enum class RiderState {
    WAITING,
    ASSIGNED,
    COMPLETED,
    TIMED_OUT
};

struct Rider {
    int id;
    double requestTime;
    double pickupX;
    double pickupY;
    double maxWait;
    RiderState state;

    Rider(int id_, double time_, double x_, double y_, double wait_)
        : id(id_),
          requestTime(time_),
          pickupX(x_),
          pickupY(y_),
          maxWait(wait_),
          state(RiderState::WAITING) {}
};

#endif

