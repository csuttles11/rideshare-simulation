#ifndef EVENT_H
#define EVENT_H

enum class EventType {

    REQUEST,
    COMPLETE,
    TIMEOUT

};

struct Event{

    double time;
    EventType type;
    int riderID;
    int driverID;

    Event(double t, EventType et, int rID = -1, int dID = -1)
    : time(t), type(et), riderID(rID), driverID(dID) {}
};

struct EventCompare {

    bool operator()(const Event& a, const Event& b){
        return a.time > b.time;
    }

};

#endif