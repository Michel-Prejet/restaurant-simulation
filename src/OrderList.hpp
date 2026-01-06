#ifndef RESTAURANT_SIMULATOR_3_ORDERLIST_HPP
#define RESTAURANT_SIMULATOR_3_ORDERLIST_HPP

#include <vector>
#include <memory>

#include "Order.hpp"

// Represents a list of orders in a restaurant with custom operations.
class OrderList final {
    std::vector<std::shared_ptr<Order>> orders;
public:
    OrderList() {}

    void add_event(const std::shared_ptr<Event> &event) {
        // Adds the order wrapped in a given event to this order list. If an order already exists with
        // the same arrival time, adds it to that order. Otherwise, adds it to a new order.
        const std::shared_ptr<Order> existing_order = search(event->get_arrival_time());

        if (existing_order == nullptr) {
            orders.push_back(std::make_shared<Order>(event));
        } else {
            existing_order->add_event(event);
        }
    }

    std::shared_ptr<Order> search(const int order_num) const {
        // Searches for and returns an order with a given order number (arrival time) from this order list.
        // Returns nullptr if no such order was found.
        std::shared_ptr<Order> result = nullptr;

        int i = 0;
        while (i < orders.size() && result == nullptr) {
            if (orders.at(i)->get_order_number() == order_num) {
                result = orders.at(i);
            }
            i++;
        }

        return result;
    }

    void remove(const int order_num) {
        // Removes an order with a given order number (arrival time) from this order list. Takes no action if
        // no such order exists.
        bool removed = false;

        int i = 0;
        while (i < orders.size() && !removed) {
            if (orders.at(i)->get_order_number() == order_num) {
                orders.erase(orders.begin() + i);
                removed = true;
            }
            i++;
        }
    }
};

#endif //RESTAURANT_SIMULATOR_3_ORDERLIST_HPP