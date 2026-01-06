#ifndef RESTAURANT_SIMULATOR_3_ARRIVALQUEUE_HPP
#define RESTAURANT_SIMULATOR_3_ARRIVALQUEUE_HPP
#include "EventStation.hpp"

// Represents an arrival queue in a restaurant simulation. Inherits queue operations from EventStation, and provides
// an implementation of a method to obtain the time of the next event.
class ArrivalQueue final : public EventStation {
public:
    int next_event_time(const int curr_time) const override {
        // Determines the time stamp at which the next event will be dequeued from this arrival queue.
        return front()->get_arrival_time();
    }
};

#endif //RESTAURANT_SIMULATOR_3_ARRIVALQUEUE_HPP