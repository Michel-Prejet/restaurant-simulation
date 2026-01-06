#ifndef RESTAURANT_SIMULATOR_3_PREPSTATION_HPP
#define RESTAURANT_SIMULATOR_3_PREPSTATION_HPP

#include "EventStation.hpp"
#include "FoodItem.hpp"

// Represents a prep station in a restaurant simulation. Inherits queue operations from EventStation, and provides
// an implementation of a method to obtain the time of the next event.
class PrepStation final : public EventStation {
public:
    int next_event_time(const int curr_time) const override {
        // Determines the time stamp at which the next event will be dequeued from this prep station.
        const std::shared_ptr<Event> event = front();
        const std::shared_ptr<FoodItem> food = std::dynamic_pointer_cast<FoodItem>(event->get_item());

        const int time_left = food->get_prep_time() - event->get_station_time(curr_time);

        return time_left > 0 ? curr_time + time_left : curr_time;
    }
};

#endif //RESTAURANT_SIMULATOR_3_PREPSTATION_HPP