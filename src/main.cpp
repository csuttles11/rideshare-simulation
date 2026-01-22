#include <iostream>
#include <vector>
#include <queue>

#include "driver.h"
#include "rider.h"
#include "dispatch.h"
#include "event.h"

using namespace std;


struct Metrics {
    int totalRiders = 0;
    int completedRides = 0;
    int timedOutRiders = 0;
    double totalWaitTime = 0.0;
    double totalDriverBusyTime = 0.0;
};

int main() {
    vector<Driver> drivers = {
        Driver(1, 0, 0),
        Driver(2, 5, 5),
        Driver(3, 10, 10)
    };

    vector<Rider> riders = {
        Rider(1, 0.0, 2, 1, 5.0),
        Rider(2, 1.0, 6, 6, 4.0),
        Rider(3, 2.0, 20, 20, 3.0)
    };

    Metrics metrics;
    metrics.totalRiders = riders.size();

    priority_queue<Event, vector<Event>, EventCompare> eventQueue;


    for (const auto& r : riders) {
        eventQueue.emplace(r.requestTime, EventType::REQUEST, r.id);
    }

    double currentTime = 0.0;

    while (!eventQueue.empty()) {
        Event ev = eventQueue.top();
        eventQueue.pop();
        currentTime = ev.time;

        if (ev.type == EventType::REQUEST) {
            Rider& rider = riders[ev.riderID - 1];

            if (rider.state != RiderState::WAITING)
                continue;

            Driver* driver = dispatchDriver(rider, drivers, 10.0);

            if (driver) {
                rider.state = RiderState::ASSIGNED;

                double waitTime = currentTime - rider.requestTime;
                metrics.totalWaitTime += waitTime;

                driver->available = false;
                double rideDuration = 5.0;
                driver->available_at = currentTime + rideDuration;

                metrics.totalDriverBusyTime += rideDuration;

                eventQueue.emplace(
                    driver->available_at,
                    EventType::COMPLETE,
                    rider.id,
                    driver->id
                );
            }
            else if (currentTime - rider.requestTime > rider.maxWait) {
                rider.state = RiderState::TIMED_OUT;
                metrics.timedOutRiders++;
            }
        }
        else if (ev.type == EventType::COMPLETE) {
            Driver& driver = drivers[ev.driverID - 1];
            Rider& rider = riders[ev.riderID - 1];

            driver.available = true;
            driver.x = rider.pickupX;
            driver.y = rider.pickupY;

            rider.state = RiderState::COMPLETED;
            metrics.completedRides++;
        }
    }


    cout << "\nSimulation Results:\n";
    cout << "Total Riders: " << metrics.totalRiders << "\n";
    cout << "Completed Rides: " << metrics.completedRides << "\n";
    cout << "Timed Out Riders: " << metrics.timedOutRiders << "\n";

    if (metrics.completedRides > 0) {
        cout << "Average Wait Time: "
             << metrics.totalWaitTime / metrics.completedRides
             << "\n";
    }

    return 0;
}
