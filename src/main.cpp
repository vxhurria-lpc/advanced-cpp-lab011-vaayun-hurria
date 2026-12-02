#include <iostream>

#include "project/map.h"

int main() {
    Map map;
    map.insert("zebra", 9);
    map.insert("apple", 1);
    map.insert("mango", 3);

    map.update("mango", 30);
    map.erase("zebra");

    std::cout << "Size: " << map.size() << "\n";
    std::cout << "Keys (sorted): ";
    for (const auto& key : map.keys()) {
        std::cout << key << " ";
    }
    std::cout << "\nmango = " << map.at("mango") << "\n";
    return 0;
}