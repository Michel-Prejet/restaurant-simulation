#include <string>

#include "Restaurant.hpp"

int main() {
    const std::string MENU_FILE = "data/menu.txt";
        const std::string EVENTS_FILE = "data/events-A1.txt";

    Restaurant r(MENU_FILE, EVENTS_FILE);
    r.run_simulation();
}
