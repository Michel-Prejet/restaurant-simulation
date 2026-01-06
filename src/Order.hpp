#ifndef RESTAURANT_SIMULATOR_3_ORDER_HPP
#define RESTAURANT_SIMULATOR_3_ORDER_HPP

#include <vector>
#include <memory>

#include "Event.hpp"
#include "Item.hpp"

// Represents an order in a restaurant consisting of a vector of events as well as an aggregate price, an
// arrival time (order number), and an expiry time.
class Order final {
    std::vector<std::shared_ptr<Event>> events;
    int price;
    int arrival_time;
    int expiry_time;
public:
    Order(const std::shared_ptr<Event> &event) {
        // Constructs an order initially consisting of a single event. The price, arrival time, and expiry times
        // are set according to that of the wrapped item.
        events.push_back(event);
        price = event->get_item()->get_price();
        arrival_time = event->get_arrival_time();
        expiry_time = event->get_expiry_time();
    }

    int get_order_number() const {
        // Returns the arrival time for this order.
        return arrival_time;
    }

    int get_price() const {
        return price;
    }

    int get_num_items() const {
        return events.size();
    }

    void add_event(const std::shared_ptr<Event> &event) {
        // Adds a given event to this order. Adds the contained item's price to this order's price, and
        // replaces this order's expiry time with the item's expiry time if the item's expiry time smaller.
        events.push_back(event);

        price += event->get_item()->get_price();

        if (event->get_expiry_time() < expiry_time) {
            expiry_time = event->get_expiry_time();
        }
    }

    bool is_expired(const int curr_time) const {
        return curr_time >= expiry_time;
    }

    bool all_done_cooking() const {
        // Determines whether all events in this order have their 'done cooking' status set to true.
        bool at_serve = true;

        for (const auto &event : events) {
            if (!event->is_done_cooking()) {
                at_serve = false;
            }
        }

        return at_serve;
    }

    int get_wait_time(const int curr_time) const {
        // Returns the amount of time that this order has existed in the simulation by subtracting the order
        // number (arrival time) from the given time.
        return curr_time - arrival_time;
    }

    std::shared_ptr<Event> get_last_ready(const int curr_time) const {
        // Returns the event in this order that last finished cooking. Assumes that all events are done
        // cooking.
        std::shared_ptr<Event> last_ready = nullptr;

        if (all_done_cooking()) {
            int i = 0;
            last_ready = events.at(i);
            while (i < events.size() - 1) {
                i++;
                if (events.at(i)->get_station_time(curr_time) < last_ready->get_station_time(curr_time)) {
                    last_ready = events.at(i);
                }
            }
        }

        return last_ready;
    }

    void print_done(const int curr_time) const {
        // Prints a string representation of this order indicating its completion. Includes the order number
        // (arrival time), total wait time, and total bill.
        std::cout << "Order " << std::to_string(arrival_time) << " DONE @"
            << std::to_string(curr_time) << " wait=" << std::to_string(get_wait_time(curr_time)) << " bill $"
            << std::to_string(price) << ": ";

        print_item_list(curr_time);
    }

    void print_expired(const int curr_time) const {
        // Prints a string representation of this order indicating its expiry. Includes the order number
        // (arrival time), total wait time, and total loss.
        std::cout << "Order " << std::to_string(arrival_time) << " EXPIRED @"
            << std::to_string(curr_time) << " wait=" << std::to_string(get_wait_time(curr_time)) << " lost $"
            << std::to_string(price) << ": ";

        print_item_list(curr_time);
    }
private:
    void print_item_list(const int curr_time) const {
        std::cout << "\n";
        for (const auto &event : events) {
            std::cout <<  "\t";
            event->print(curr_time);
        }
    }
};

#endif //RESTAURANT_SIMULATOR_3_ORDER_HPP