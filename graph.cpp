#include "graph.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <iostream>

Graph::Graph() {}

void Graph::addProduct(const std::string& name, const std::string& type, double x, double y, int pref) {
    // check if name already exists
    if (nameToIndex.find(name) != nameToIndex.end()) {
        std::cerr << "Error: There are multiple products with name '" << name << "'.\n";
        return;
    }

    // if name does not already exist, add it to the map and vector
    int id = products.size(); // id of this product is its index in the vector
    Product n {id, name, type, x, y, pref}; // create product with that id
    nameToIndex[name] = products.size(); // record mapping from name to id (index)
    products.push_back(n); //add product to vector
}

void Graph::loadProducts(const std::string& filename) {
    std::ifstream file(filename);
    std::string text;

    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << "\n";
        return;
    }

    // skip header
    getline(file, text);

    getline(file, text);
    std::stringstream ss(text); // declare stringstream
    
    std::string x_str, y_str;
    double x, y; // hold x, y coordinates of locations

    // encode entrance location
    getline(ss, x_str, ',');
    getline(ss, y_str, ',');

    //std::cout << "x: " << x_str << "\n";
    x = std::stod(x_str);
    y = std::stod(y_str);

    addProduct("Entrance", "Entrance", x, y); // add entrance to graph (id = 0)


    while (getline(file, text)) {
        std::stringstream ss(text); // declare stringstream
        std::string name, type;
        
        getline(ss, name, ','); // read until next comma, store in name
        getline(ss, type, ','); // read until next comma, store in type
        getline(ss, x_str, ',');
        getline(ss, y_str, ',');

        x = std::stod(x_str);
        y = std::stod(y_str);
        addProduct(name, type, x, y); // add new product to graph
    }

    // after loading all products, update max distance (for normalizing distances on a scale of 0 to 1)
    updateMaxDistance();
}

double Graph::distance(int id1, int id2) const {
    const auto& p1 = products[id1];
    const auto& p2 = products[id2];
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;

    return std::sqrt(dx*dx + dy*dy);
}

const std::vector<Product>& Graph::getProducts() const {
    return products;
}

void Graph::applyPreferences(const Customer& c) { // loads preferences to each product in vector
    for (size_t i = 1; i < products.size(); i ++) { // skips the entrance (id 0)
        products[i].preference = c.getPreference(products[i].type);
    }
}

int Graph::numProducts() const {
    return products.size() - 1;
}

void Graph::updateMaxDistance() {
    maxDistance = 0.0; // reset before computing
    int n = products.size();

    // check all pairs of products, INCLUDING the entrance
    for(int i = 0; i < n; i ++) {
        for(int j = i + 1; j < n; j ++) {
            double d = distance(i, j);
            if(d > maxDistance) maxDistance = d;
        }
    }
}

// computes the upper bound of the total path length by multiplying the maximum distance
// with the number of products + 1 (since each path starts and ends at the entrance)
double Graph::maxDistanceSum() const {
    // products.size() = number of products + 1 because the products vector includes the entrance
    return maxDistance * (products.size()); 
}

// computes the upper bound of the total sum of preferences by 
// multiplying the maximum preference (10) with the number of products
int Graph::maxPreferenceSum() const {
    return (products.size() - 1) * 10;
}



