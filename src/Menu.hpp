#ifndef RESTAURANT_SIMULATOR_3_MENU_HPP
#define RESTAURANT_SIMULATOR_3_MENU_HPP

#include <iostream>
#include <vector>
#include <memory>

#include "Item.hpp"

// Represents a menu consisting of all items used in the restaurant simulation.
class Menu final {
    std::vector<std::shared_ptr<Item>> items;
public:
    Menu() {}

    void add_item(const std::shared_ptr<Item> &item) {
        // Adds a given item to this menu. Takes no action if the item was already added.
        if (search(item) == nullptr) {
            items.push_back(item);
        }
    }

    std::shared_ptr<Item> search(const std::string &name) const {
        // Searches for and returns the item in this menu with a given name. Returns nullptr if
        // no such item was found.
        std::shared_ptr<Item> result = nullptr;

        int i = 0;
        while (i < items.size() && result == nullptr) {
            if (items.at(i)->get_name() == name) {
                result = items.at(i);
            }
            i++;
        }

        return result;
    }

    std::shared_ptr<Item> search(const std::shared_ptr<Item> &item) const {
        // Searches for and returns the item in this menu matching a given item. Returns nullptr if
        // no such item was found.
        std::shared_ptr<Item> result = nullptr;

        int i = 0;
        while (i < items.size() && result == nullptr) {
            if (items.at(i)->equals(item)) {
                result = items.at(i);
            }
            i++;
        }

        return result;
    }

    void print() const {
        // Prints all items in this menu in an indented list.
        for (const auto &curr : items) {
            curr->print();
        }
        std::cout << std::endl;
    }
};

#endif //RESTAURANT_SIMULATOR_3_MENU_HPP