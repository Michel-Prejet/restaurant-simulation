#ifndef RESTAURANT_SIMULATOR_3_ORDERSTATION_HPP
#define RESTAURANT_SIMULATOR_3_ORDERSTATION_HPP

#include <memory>
#include <list>

#include "OrderEvent.hpp"

// Represent an order station in a restaurant simulation. Implements standard queue operations.
class OrderStation final {
    std::list<std::shared_ptr<OrderEvent>> orders;
public:
    OrderStation() {}

    void add(const std::shared_ptr<OrderEvent> &order) {
        // Adds an order event to the back of the queue.
        orders.push_back(order);
    }

    std::shared_ptr<OrderEvent> next() {
        // Removes and returns the order event at the front of queue. Returns nullptr if the queue is empty.
        std::shared_ptr<OrderEvent> next = nullptr;
        if (!empty()) {
            next = orders.front();
            orders.pop_front();
        }
        return next;
    }

    std::shared_ptr<OrderEvent> front() const {
        // Returns the order event at the front of the queue. Returns nullptr if the queue is empty.
        std::shared_ptr<OrderEvent> front = nullptr;
        if (!empty()) {
            front = orders.front();
        }
        return front;
    }

    bool empty() const {
        return orders.empty();
    }

    int next_time_stamp(const int curr_time) const {
        // Determines the time stamp at which the next order event should be dequeued.
        const std::shared_ptr<OrderEvent> next = orders.front();

        const int time_diff = next->get_order()->get_num_items() - next->get_time_at_serve(curr_time);

        return time_diff > 0 ? curr_time + time_diff : curr_time;
    }
};

#endif //RESTAURANT_SIMULATOR_3_ORDERSTATION_HPP