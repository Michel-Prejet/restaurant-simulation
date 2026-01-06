#ifndef RESTAURANT_SIMULATOR_3_STATION_HPP
#define RESTAURANT_SIMULATOR_3_STATION_HPP

#include <memory>
#include <list>

#include "Event.hpp"

// Abstract type representing a queue of events in a restaurant simulation. Implements standard queue operations.
class EventStation {
    std::list<std::shared_ptr<Event>> events;
public:
    EventStation() {}

    void add(const std::shared_ptr<Event> &event) {
        // Adds an event to the back of the queue.
        events.push_back(event);
    }

    std::shared_ptr<Event> next() {
        // Removes the event at the front of the queue and returns it. Takes no action and
        // returns nullptr if the queue is empty.
        std::shared_ptr<Event> next = nullptr;
        if (!empty()) {
            next = events.front();
            events.pop_front();
        }
        return next;
    }

    std::shared_ptr<Event> front() const {
        // Returns the event at the front of queue, or nullptr if the queue is empty.
        std::shared_ptr<Event> front = nullptr;
        if (!empty()) {
            front = events.front();
        }
        return front;
    }

    bool empty() const {
        return events.empty();
    }

    virtual int next_event_time(const int curr_time) const = 0;
    // Returns the time stamp at which the next event should be dequeued from this event station.

    virtual ~EventStation() {}
};

#endif //RESTAURANT_SIMULATOR_3_STATION_HPP