#ifndef RESTAURANT_SIMULATOR_3_ITEM_HPP
#define RESTAURANT_SIMULATOR_3_ITEM_HPP

#include <string>

// Represents an item of an abstract type in a restaurant with a name and price.
class Item {
    std::string name;
    int price;
public:
    Item(const std::string &name, const int price) : name(name), price(price) {}

    const std::string &get_name() const {
        return name;
    }

    int get_price() const {
        return price;
    }

    virtual bool equals(const std::shared_ptr<Item> &other) const {
        // Determines whether another item is equal to this instance. Two items are considered equal
        // if they have the same name and price.
        return name == other->get_name() && price == other->get_price();
    }

    virtual void print() const = 0;

    virtual ~Item() {}
};

#endif //RESTAURANT_SIMULATOR_3_ITEM_HPP