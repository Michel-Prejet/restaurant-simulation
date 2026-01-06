#ifndef RESTAURANT_SIMULATOR_3_EVENT_HPP
#define RESTAURANT_SIMULATOR_3_EVENT_HPP

#include <iostream>
#include <memory>
#include <optional>

#include "Item.hpp"

// Represents an event in the simulation which wraps an item and stores an arrival time, expiry time, a
// 'done cooking' status, and an optional station arrival time.
class Event final {
    std::shared_ptr<Item> item;
    int arrival_time;
    int expiry_time;
    std::optional<int> station_arrival;
    bool done_cooking;
public:
    Event(const std::shared_ptr<Item> &item, const int arrival_time, const int expiry_time)
    : item(item), arrival_time(arrival_time), expiry_time(expiry_time), done_cooking(false) {}

    const std::shared_ptr<Item> &get_item() const {
        return item;
    }

    int get_arrival_time() const {
        return arrival_time;
    }

    int get_expiry_time() const {
        return expiry_time;
    }

    int get_station_time(const int curr_time) const {
        // Returns the time that this event has spent at the current station (since its station time was last reset),
        // or 0 if the station arrival time was never set.
        return station_arrival ? curr_time - station_arrival.value() : 0;
    }

    bool is_done_cooking() const {
        return done_cooking;
    }

    void set_station_arrival(const int curr_time) {
        // Sets the station arrival time for this event to a given time.
        station_arrival = curr_time;
    }

    void set_station_departure() {
        // Resets the station arrival time for this event.
        station_arrival.reset();
    }

    void set_as_done_cooking() {
        done_cooking = true;
    }

    void print(const int curr_time) const {
        // Prints a string representation of this event for the simulation log, including its arrival time, expiry
        // time, and the time it has spent at the current station.
        std::cout << "[Event " << std::to_string(arrival_time) << " stationTime="
        << std::to_string(get_station_time(curr_time)) << " expiry@" << std::to_string(expiry_time) << " for:"
        << item->get_name() << "]\n";
    }
};

#endif //RESTAURANT_SIMULATOR_3_EVENT_HPP