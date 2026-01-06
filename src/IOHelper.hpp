#ifndef RESTAURANT_SIMULATOR_3_IOHELPER_HPP
#define RESTAURANT_SIMULATOR_3_IOHELPER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sstream>

#include "Item.hpp"
#include "FoodItem.hpp"
#include "BeverageItem.hpp"
#include "Event.hpp"
#include "Menu.hpp"

// Provides helper methods for file I/O in the simulation.

static std::vector<std::string> split(const std::string &line) {
    // Converts a CSV line into a vector of strings contains the comma-separated fields.
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream input(line);

    while (getline(input,token, ',')) {
        tokens.push_back(token);
    }

    return tokens;
}

static bool empty_or_blank(std::string line) {
    // Determines whether a given string is empty or only whitespace.
    for (int i = 0; i < line.size(); i++) {
        if (line.at(i) == ' ') {
            line.erase(i, 1);
        }
    }

    return line.empty();
}

static std::shared_ptr<Item> create_menu_item_from_line(const std::string &line) {
    // Creates a menu item from a given CSV line. Assumes that the line contains 3 fields (beverage) or
    // 6 fields (food). The first two fields should be the item name and price, in that order. The
    // remaining fields should be the beverage processing time (for beverages) or the prep time,
    // grill time, fry time, and cold time (for food).
    static constexpr int NUM_TOKENS_BEVERAGE = 3;
    static constexpr int NUM_ITEMS_FOOD = 6;
    static constexpr int NAME_INDEX = 0;
    static constexpr int PRICE_INDEX = 1;
    static constexpr int PREP_TIME_INDEX = 2;
    static constexpr int BEV_PROCESS_TIME_INDEX = 2;
    static constexpr int GRILL_TIME_INDEX = 3;
    static constexpr int FRY_TIME_INDEX = 4;
    static constexpr int COLD_TIME_INDEX = 5;

    std::shared_ptr<Item> result;
    const std::vector<std::string> tokens = split(line);

    if (tokens.size() == NUM_TOKENS_BEVERAGE) {
        result = std::make_shared<BeverageItem>(tokens.at(NAME_INDEX),
            std::stod(tokens.at(PRICE_INDEX)),
            std::stoi(tokens.at(BEV_PROCESS_TIME_INDEX)));
    } else if (tokens.size() == NUM_ITEMS_FOOD) {
        result = std::make_shared<FoodItem>(tokens.at(NAME_INDEX),
            std::stod(tokens.at(PRICE_INDEX)),
            std::stoi(tokens.at(PREP_TIME_INDEX)),
            std::stoi(tokens.at(GRILL_TIME_INDEX)),
            std::stoi(tokens.at(FRY_TIME_INDEX)),
            std::stoi(tokens.at(COLD_TIME_INDEX)));
    } else {
        std::cerr << "There should be either 3 or 6 tokens to construct a menu item.\n";
    }

    return result;
}

static std::shared_ptr<Event> create_event_from_line(const std::string &line, const Menu &menu) {
    // Creates an event from a given CSV line. Assumes that the line contains 3 fields: the arrival time,
    // expiry time, and item name, in that order. The item name should correspond to an item
    // in the given menu.
    static constexpr int NUM_TOKENS = 3;
    static constexpr int ARRIVAL_TIME_INDEX = 0;
    static constexpr int EXPIRY_TIME_INDEX = 1;
    static constexpr int NAME_INDEX = 2;

    std::shared_ptr<Event> result;
    std::vector<std::string> tokens = split(line);

    if (tokens.size() == NUM_TOKENS) {
        const std::shared_ptr<Item> item = menu.search(tokens.at(NAME_INDEX));

        if (item != nullptr) {
            result = std::make_shared<Event>(item,
                std::stoi(tokens.at(ARRIVAL_TIME_INDEX)), std::stoi(tokens.at(EXPIRY_TIME_INDEX)));
        } else {
            std::cerr << "Item name should correspond to a menu item.\n";
        }
    } else {
        std::cerr << "There should be exactly 3 tokens to construct an event.\n";
    }

    return result;
}

#endif //RESTAURANT_SIMULATOR_3_IOHELPER_HPP