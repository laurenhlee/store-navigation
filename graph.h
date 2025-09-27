#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <unordered_map>
#include "customer.h"

struct Product {
    int id; // indexed by order in which they were written on the input file
    std::string name; // product name
    std::string type; // product type
    double x, y; // coordinates
    
    /*
    preference variable: stores preference (integer value from 1 to 10) after loading preferences from input
      if product type is present in input file, assign the preference level to this variable.
      if product type is not present, preference will be set to 0. (the preference of the entrance is also 0)
    */
    int preference;
};

class Graph {
public:
    Graph();

    // load products from csv file
    void loadProducts(const std::string& filename);

    // get euclidean distance between two products
    double distance(int id1, int id2) const;
    
    // get product vector
    const std::vector<Product>& getProducts() const;

    void applyPreferences(const Customer& customer);

    int numProducts() const;

    double maxDistanceSum() const;

    int maxPreferenceSum() const;


private:
    std::vector<Product> products;
    std::unordered_map<std::string, int> nameToIndex;

    // store the maximum pairwise distance between two products, after all products are loaded
    double maxDistance = 0.0;
    void updateMaxDistance();
    
    // add single product
    void addProduct(const std::string& name, const std::string& type, double x, double y, int pref=0);
};

#endif
