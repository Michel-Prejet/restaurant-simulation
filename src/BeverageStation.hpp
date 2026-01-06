#ifndef RESTAURANT_SIMULATOR_3_BEVERAGESTATION_HPP
#define RESTAURANT_SIMULATOR_3_BEVERAGESTATION_HPP

#include "BeverageItem.hpp"
#include "EventStation.hpp"

// Represents a beverage station in a restaurant simulation. Inherits queue operations from EventStation, and provides
// an implementation of a method to obtain the time of the next event.
class BeverageStation final : public EventStation {
public:
    int next_event_time(const int curr_time) const override {
        // Determines the time stamp at which the next event will be dequeued from this beverage station.
        const std::shared_ptr<Event> event = front();
        const std::shared_ptr<BeverageItem> bev = std::dynamic_pointer_cast<BeverageItem>(event->get_item());

        const int time_left = bev->get_processing_time() - event->get_station_time(curr_time);

        return time_left > 0 ? curr_time + time_left : curr_time;
    }
};

#endif //RESTAURANT_SIMULATOR_3_BEVERAGESTATION_HPP