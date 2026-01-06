#ifndef RESTAURANT_SIMULATOR_3_FOODITEM_HPP
#define RESTAURANT_SIMULATOR_3_FOODITEM_HPP

#include <iostream>
#include <memory>

#include "Item.hpp"

// Represents a food item in a restaurant with prep, grill, fry, and cold times.
class FoodItem final : public Item {
    int prep_time;
    int grill_time;
    int fry_time;
    int cold_time;
public:
    FoodItem(const std::string &name, const int price, const int prep_time, const int grill_time, const int fry_time,
        const int cold_time)
        : Item(name, price), prep_time(prep_time), grill_time(grill_time), fry_time(fry_time), cold_time(cold_time) {}

    int get_prep_time() const {
        return prep_time;
    }

    int get_grill_time() const {
        return grill_time;
    }

    int get_fry_time() const {
        return fry_time;
    }

    int get_cold_time() const {
        return cold_time;
    }

    bool equals(const std::shared_ptr<Item> &other) const override {
        // Determines whether an item is equal to this instance. The item is considered equal if it is an instance
        // of FoodItem with the same name, price, and prep, grill, fry, and cold times.
        const std::shared_ptr<FoodItem> other_food = std::dynamic_pointer_cast<FoodItem>(other);

        return other && Item::equals(other)
        && prep_time == other_food->prep_time
        && grill_time == other_food->grill_time
        && fry_time == other_food->fry_time
        && cold_time == other_food->cold_time;
    }

    void print() const override {
        // Prints a string representation of this food item for a menu, which includes its name, price,
        // and the time it spends at each station.
        std::cout << " * [ MenuItem " << get_name() << " $" + std::to_string(get_price()) << " stations: prep:"
           << std::to_string(prep_time) << " grill:" << std::to_string(grill_time) << " fry:"
           << std::to_string(fry_time) << " cold:" << std::to_string(cold_time) << " ]\n";
    }
};

#endif //RESTAURANT_SIMULATOR_3_FOODITEM_HPP