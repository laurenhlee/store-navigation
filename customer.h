#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <vector>
#include <string>
#include <unordered_map>

class Customer {
public:
    Customer();
    void loadPreferences(const std::string& filename);
    int getPreference(const std::string& name) const;
    
private:
    std::unordered_map<std::string, int> preferences;
    void addPreference(std::string type, int pref);
};

#endif
