#ifndef RESTAURANT_SIMULATOR_3_ORDEREVENT_HPP
#define RESTAURANT_SIMULATOR_3_ORDEREVENT_HPP

#include <memory>

#include "Order.hpp"

// Represents an event in the simulation which wraps and order and stores an optional station arrival time
// (specifically meant for the serve station).
class OrderEvent final {
    std::shared_ptr<Order> order;
    int arrival_at_serve;
public:
    OrderEvent(const std::shared_ptr<Order> &order, const int arrival_at_serve)
    : order(order), arrival_at_serve(arrival_at_serve) {}

    std::shared_ptr<Order> get_order() const {
        return order;
    }

    int get_time_at_serve(const int curr_time) const {
        // Returns the time elapsed since this order arrived at the serve station, assuming that
        // the station arrival was correctly set.
        return curr_time - arrival_at_serve;
    }

    void set_serve_arrival(const int curr_time) {
        // Sets the serve station arrival time for this order to a given value.
        arrival_at_serve = curr_time;
    }
};

#endif //RESTAURANT_SIMULATOR_3_ORDEREVENT_HPP