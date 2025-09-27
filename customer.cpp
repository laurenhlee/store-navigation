#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include "customer.h"

Customer::Customer() {}

void Customer::loadPreferences(const std::string& filename) {
    std::ifstream file(filename);
    std::string text;

    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << "\n";
        return;
    }

    // skip header
    getline(file, text);

    while (getline(file, text)) {
        std::stringstream ss(text);
        std::string type;
        int preference;

        getline(ss, type, ','); // read until next comma, store in type
        ss >> preference; // store preference

        if(preference < 0 || preference > 10) {
            std::cerr << "Error: preference must be an integer value from 1 to 10.\n";
            return;
        }

        addPreference(type, preference); // add type and preference to graph
    }
}

int Customer::getPreference(const std::string& name) const {
    // look for product type in preferences map
    auto it = preferences.find(name);
        if (it != preferences.end()) {
            return it->second; // user specified preference value for this type
        } else {
            return 0; // user doesn't care about this type
        }
}

void Customer::addPreference(std::string type, int pref) {
    // check if type already exists
    if (preferences.find(type) != preferences.end()) {
        std::cerr << "Error: There are multiple preferences listed for product type '" << type << "'.\n";
        return;
    }

    // if type does not already exist, add it to the map
    preferences[type] = pref;
}