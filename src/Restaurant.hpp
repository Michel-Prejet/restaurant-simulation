#ifndef RESTAURANT_SIMULATOR_3_RESTAURANT_HPP
#define RESTAURANT_SIMULATOR_3_RESTAURANT_HPP

#include <string>
#include <fstream>

#include "ArrivalQueue.hpp"
#include "BeverageStation.hpp"
#include "ColdStation.hpp"
#include "Menu.hpp"
#include "EventStation.hpp"
#include "FryStation.hpp"
#include "GrillStation.hpp"
#include "OrderStation.hpp"
#include "IOHelper.hpp"
#include "OrderList.hpp"
#include "PrepStation.hpp"

// Implements simulation logic. Stores the menu, all stations, the current time, the total earnings, the total
// wait time, and the total losses.
class Restaurant final {
    int time;
    int earnings;
    int losses;
    int wait;

    Menu menu;
    OrderList orders;
    ArrivalQueue arrival;
    PrepStation prep;
    GrillStation grill;
    FryStation fry;
    ColdStation cold;
    BeverageStation beverage;
    OrderStation serve;
public:
    Restaurant(const std::string &menu_file, const std::string &event_file) {
        // Constructs a new Restaurant with an initial value of 0 for the time, earnings, losses, and wait time.
        // Populates the menu and arrival queue by reading from the files with the given names.
        time = 0;
        earnings = 0;
        losses = 0;
        wait = 0;
        read_menu_from_file(menu_file);
        read_events_from_file(event_file);
    }

    void run_simulation() {
        // Runs the restaurant simulation. Prints the menu, then while at least one station is not empty,
        // gets the next time stamp and processes the corresponding event, printing each event to the console.
        // Prints a summary of the simulation at the end.
        menu.print();

        while (!all_stations_empty()) {
            time = get_next_time_stamp();
            const std::shared_ptr<Event> next = get_event_for_time_stamp_unless_serve();

            if (next == nullptr) {
                if (time == serve.next_time_stamp(time)) {
                    process_serve();
                }
            } else {
                process_event(next);
            }
        }

        std::cout << "\n";
        std::cout << "Total earned: $" << std::to_string(earnings) << "\n";
        std::cout << "Total wait: " << std::to_string(wait) << "\n";
        std::cout << "Loss due to expiration: $" << std::to_string(losses) << "\n";
    }
private:
    void read_menu_from_file(const std::string &file) {
        // Populates the menu for this restaurant by reading and parsing CSV lines from a given file.
        std::string line;
        std::ifstream input(file);

        while (getline(input, line)) {
            if (!empty_or_blank(line)) {
                menu.add_item(create_menu_item_from_line(line));
            }
        }
    }

    void read_events_from_file(const std::string &file) {
        // Populates the arrival queue for this restaurant by reading and parsing CSV lines from a given
        // file.
        std::string line;
        std::ifstream input(file);

        while (getline(input, line)) {
            if (!empty_or_blank(line)) {
                std::shared_ptr<Event> event = create_event_from_line(line, menu);
                arrival.add(event);
                orders.add_event(event);
            }
        }
    }

    bool all_stations_empty() const {
        // Determines whether all stations in the restaurant are empty.
        return arrival.empty() && prep.empty() && grill.empty() && fry.empty() && cold.empty()
        && beverage.empty() && serve.empty();
    }

    int get_next_time_stamp() const {
        // Checks the next time stamp for all stations, and returns the smallest value, or INT_MAX if all
        // stations are empty.
        int min_time = INT_MAX;

        if (!arrival.empty() && arrival.next_event_time(time) < min_time) {
            min_time = arrival.next_event_time(time);
        }
        if (!prep.empty() && prep.next_event_time(time) < min_time) {
            min_time = prep.next_event_time(time);
        }
        if (!grill.empty() && grill.next_event_time(time) < min_time) {
            min_time = grill.next_event_time(time);
        }
        if (!fry.empty() && fry.next_event_time(time) < min_time) {
            min_time = fry.next_event_time(time);
        }
        if (!cold.empty() && cold.next_event_time(time) < min_time) {
            min_time = cold.next_event_time(time);
        }
        if (!beverage.empty() && beverage.next_event_time(time) < min_time) {
            min_time = beverage.next_event_time(time);
        }
        if (!serve.empty() && serve.next_time_stamp(time) < min_time) {
            min_time = serve.next_time_stamp(time);
        }

        return min_time;
    }

    std::shared_ptr<Event> get_event_for_time_stamp_unless_serve() const {
        // Checks the front of each station and returns the event corresponding to the current time stamp,
        // or nullptr if the current time stamp does not correspond to the front of any station.
        std::shared_ptr<Event> result = nullptr;

        if (!arrival.empty() && arrival.next_event_time(time) == time) {
            result = arrival.front();
        }
        if (!prep.empty() && prep.next_event_time(time) == time) {
            result = prep.front();
        }
        if (!grill.empty() && grill.next_event_time(time) == time) {
            result = grill.front();
        }
        if (!fry.empty() && fry.next_event_time(time) == time) {
            result = fry.front();
        }
        if (!cold.empty() && cold.next_event_time(time) == time) {
            result = cold.front();
        }
        if (!beverage.empty() && beverage.next_event_time(time) == time) {
            result = beverage.front();
        }

        return result;
    }

    void process_event(const std::shared_ptr<Event> &event) {
        // Processes a given event. Checks which station it comes from, then delegates
        // logic accordingly.
        if (!arrival.empty() && event.get() == arrival.front().get()) {
            process_arrival();
        } else if (!prep.empty() && event.get() == prep.front().get()) {
            process_prep();
        } else if (!grill.empty() && event.get() == grill.front().get()) {
            process_grill();
        } else if (!fry.empty() && event.get() == fry.front().get()) {
            process_fry();
        } else if (!cold.empty() && event.get() == cold.front().get()) {
            process_cold();
        } else if (!beverage.empty() && event.get() == beverage.front().get()) {
            process_beverage();
        }
    }

    void process_arrival() {
        // Removes the next event from the arrival queue, prints it, then sets its station arrival time
        // to the current time and adds it to the prep or beverage station.
        if (!arrival.empty()) {
            const std::shared_ptr<Event> next = arrival.next();

            print_state("arrival");
            next->print(time);

            next->set_station_arrival(time);

            if (dynamic_cast<FoodItem*>(next->get_item().get())) {
                prep.add(next);
            } else if (dynamic_cast<BeverageItem*>(next->get_item().get())) {
                beverage.add(next);
            }
        }
    }

    void process_prep() {
        // Removes the next event from the prep station, prints it, then adds it to the correct cooking
        // station and sets its station arrival time to the current time. Sets the station arrival time of the
        // next event in the queue to the current time.
        if (!prep.empty()) {
            const std::shared_ptr<Event> next = prep.next();

            print_state("prep");
            next->print(time);

            if (const std::shared_ptr<FoodItem> food = std::dynamic_pointer_cast<FoodItem>(next->get_item())) {
                if (food->get_grill_time() > 0) {
                    grill.add(next);
                } else if (food->get_fry_time() > 0) {
                    fry.add(next);
                } else if (food->get_cold_time() > 0) {
                    cold.add(next);
                }
                next->set_station_arrival(time);
            }

            if (!prep.empty()) {
                prep.front()->set_station_arrival(time);
            }
        }
    }

    void process_grill() {
        // Removes the next event from the grill station, prints it, sets its 'done cooking' status to true,
        // then sets its station arrival time to the current time. Adds the corresponding order to the serve
        // station if all items in the order are ready. Sets the station arrival time of the next event in the
        // queue to the current time.
        if (!grill.empty()) {
            const std::shared_ptr<Event> next = grill.next();

            print_state("grill");
            next->print(time);

            print_state("up");
            next->print(time);

            next->set_as_done_cooking();
            next->set_station_arrival(time);

            add_to_serve_if_ready(orders.search(next->get_arrival_time()));

            if (!grill.empty()) {
                grill.front()->set_station_arrival(time);
            }
        }
    }

    void process_fry() {
        // Removes the next event from the fry station, prints it, sets its 'done cooking' status to true,
        // then sets its station arrival time to the current time. Adds the corresponding order to the serve
        // station if all items in the order are ready. Sets the station arrival time of the next event in the
        // queue to the current time.
        if (!fry.empty()) {
            const std::shared_ptr<Event> next = fry.next();

            print_state("fry");
            next->print(time);

            print_state("up");
            next->print(time);

            next->set_as_done_cooking();
            next->set_station_arrival(time);

            add_to_serve_if_ready(orders.search(next->get_arrival_time()));

            if (!fry.empty()) {
                fry.front()->set_station_arrival(time);
            }
        }
    }

    void process_cold() {
        // Removes the next event from the cold station, prints it, sets its 'done cooking' status to true,
        // then sets its station arrival time to the current time. Adds the corresponding order to the serve
        // station if all items in the order are ready. Sets the station arrival time of the next event in the
        // queue to the current time.
        if (!cold.empty()) {
            const std::shared_ptr<Event> next = cold.next();

            print_state("cold");
            next->print(time);

            print_state("up");
            next->print(time);

            next->set_as_done_cooking();
            next->set_station_arrival(time);

            add_to_serve_if_ready(orders.search(next->get_arrival_time()));

            if (!cold.empty()) {
                cold.front()->set_station_arrival(time);
            }
        }
    }

    void process_beverage() {
        // Removes the next event from the beverage station, prints it, sets its 'done cooking' status to true,
        // then sets its station arrival time to the current time. Adds the corresponding order to the serve
        // station if all items in the order are ready. Sets the station arrival time of the next event in the
        // queue to the current time.
        if (!beverage.empty()) {
            const std::shared_ptr<Event> next = beverage.next();

            print_state("beverage");
            next->print(time);

            print_state("up");
            next->print(time);

            next->set_as_done_cooking();
            next->set_station_arrival(time);

            add_to_serve_if_ready(orders.search(next->get_arrival_time()));

            if (!beverage.empty()) {
                beverage.front()->set_station_arrival(time);
            }
        }
    }

    void add_to_serve_if_ready(const std::shared_ptr<Order> &order) {
        // Adds a given order to the serve station if all of its items are done cooking.
        if (order->all_done_cooking()) {
            serve.add(std::make_shared<OrderEvent>(order, time));
        }
    }

    void process_serve() {
        // Removes the next order from the serve station and prints the last item in the order that was done
        // cooking. Prints a summary message and updates the earnings, losses, and wait time depending on whether
        // the order is expired. Sets the station arrival time of the next event in the queue to the current
        // time.
        if (!serve.empty()) {
            const std::shared_ptr<OrderEvent> next = serve.next();
            const std::shared_ptr<Order> order = next->get_order();

            const std::shared_ptr<Event> last_ready = order->get_last_ready(time);
            print_state("serve");
            last_ready->print(time);

            if (order->is_expired(time)) {
                order->print_expired(time);
                losses += order->get_price();
            } else {
                order->print_done(time);
                earnings += order->get_price();
            }

            wait += order->get_wait_time(time);

            if (!serve.empty()) {
                serve.front()->set_serve_arrival(time);
            }
        }
    }

    void print_state(const std::string &event) const {
        std::cout << "t=" << std::to_string(time) << " " << event << ": ";
    }
};

#endif //RESTAURANT_SIMULATOR_3_RESTAURANT_HPP