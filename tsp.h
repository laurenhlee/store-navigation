#ifndef TSP_H
#define TSP_H

#include "graph.h"
#include <vector>

// struct that stores the result of a TSP algorithm
struct TSPResult {
    std::vector<int> bestRoute; // sequence of product IDs in the best route, excluding the entrance
    double distance; // total eucliden distance
    double preference; // total preference
    double score; // total score (alpha * normalized total distance - beta * normalized total preference)
};

class TSP {
public:
    TSP(const Graph& g, double alpha, double beta);
    /*
        Each of these three algorithms have two common competing goals to:
          1) minimize total travel distance (weighed by alpha)
          2) maximize preference values (weighed by beta)
        We enforce that the customer visits at least one product.

        Detailed explanation of each algorithm in tsp.cpp file
    */
    TSPResult bruteForce(); 
    TSPResult nearestNeighbor();
    TSPResult twoOpt();

private:
    const Graph& graph;
    double alpha; // weight for distance
    double beta;  // weight for preference
};

#endif