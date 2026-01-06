#ifndef RESTAURANT_SIMULATOR_3_BEVERAGEITEM_HPP
#define RESTAURANT_SIMULATOR_3_BEVERAGEITEM_HPP

#include <memory>
#include <string>

#include "Item.hpp"

// Represents a beverage item in a restaurant with a beverage processing time.
class BeverageItem final : public Item {
    int processing_time;
public:
    BeverageItem(const std::string &name, const int price, const int processing_time) :
        Item(name, price), processing_time(processing_time) {}

    int get_processing_time() const {
        return processing_time;
    }

    bool equals(const std::shared_ptr<Item> &other) const override {
        // Determines whether an item is equal to this instance. The item is considered equal if it is
        // an instance of BeverageItem with the same name, price, and processing time.
        const std::shared_ptr<BeverageItem> other_bev = std::dynamic_pointer_cast<BeverageItem>(other);

        return other_bev && Item::equals(other) && processing_time == other_bev->get_processing_time();
    }

    void print() const override {
        // Prints a string representation of this beverage item for a menu, which includes its name, price,
        // and beverage processing time.
        std::cout << " * [ MenuItem " << get_name() << " $" + std::to_string(get_price()) << " stations: beverage:"
            << std::to_string(processing_time) << " ]\n";
    }
};

#endif //RESTAURANT_SIMULATOR_3_BEVERAGEITEM_HPP