#include "tsp.h"
#include <algorithm>
#include <limits>

TSP::TSP(const Graph& g, double a, double b) : graph(g), alpha(a), beta(b) {}

/*
    Brute Force TSP (only for a small number of products)
    -----------------------------------------------------
    This function computes all possible subsets of the products in the store, 
    ignoring the entrance at ID 0. For each subset, it tries every possible 
    visiting order, and computes a score for each route.

    Note: this approach is exponential in time, (O(2^n * n!)), so it only works for small n.
    We enforce that the function is only called for n <= 8 in the main function.
*/
TSPResult TSP::bruteForce() {
    const std::vector<Product>& products = graph.getProducts();
    int n = products.size();

    double bestScore = std::numeric_limits<double>::infinity(); // initialize best score to the max value
    std::vector<int> bestRoute; // stores sequence of product IDs of the best route 
    double bestDistance = std::numeric_limits<double>::infinity(); // stores the total euclidean distance of the best route
    double bestPreference = 0.0; // stores the sum of all preference values in the best route

    // upper bounds for normalization
    double maxDistSum = graph.maxDistanceSum(); 
    double maxPrefSum = graph.maxPreferenceSum();

    // considers all subsets of product IDs {1,2,...,n-1}, excluding the entrance at ID 0
    // subsets are represented as bitmasks over [1...(n-1)]
    // example (n=3): the bitmask [100] represents the subset that only contains ID 3
    int totalSubsets = 1 << (n-1); // contains 2^(n-1), which is the number of all subsets
    for(int mask = 1; mask < totalSubsets; mask ++) { // loops through all possible masks, excluding 0 (which wouldn't visit any products)
        // collect all product IDs in this subset
        std::vector<int> productIDs;
        for(int j = 1; j < n; j ++) { 
            if(mask & (1 << (j-1))) { // if current mask includes product j, add j to productIDs
                productIDs.push_back(j);
            }
        }
        // at this point, productIDs is sorted because j increases sequentially

        // try every possible visiting order of this subset
        do {
            double distance = 0.0; // stores total euclidean distance
            double preference = 0.0; // stores total preference sum

            int prev = 0; // always start at entrance (ID 0)

            // visit each product in the current order, update distance and preference
            for(int id : productIDs) {
                distance += graph.distance(prev, id);
                preference += products[id].preference;
                prev = id;
            }

            // return to entrance
            distance += graph.distance(prev, 0);

            double score = alpha * distance / maxDistSum - beta * preference / maxPrefSum; // compute score; lower is better

            // update best solution if this one is better
            if(score < bestScore) {
                bestScore = score;
                bestDistance = distance;
                bestPreference = preference;

                bestRoute.clear();
                bestRoute.push_back(0); // start at entrance
                bestRoute.insert(bestRoute.end(), productIDs.begin(), productIDs.end()); // copy current route
                bestRoute.push_back(0); // return to entrance
            }
        } while(std::next_permutation(productIDs.begin(), productIDs.end()));
    }

    return {bestRoute, bestDistance, bestPreference, bestScore};
}

/*
    Nearest Neighbor Heuristic TSP
    ------------------------------
    This function takes a greedy approach, following the following algorithm:
      1. Start at entrance (ID 0).
      2. At each step, choose the product that has the most negative "incremental score" from the current path.
         (incremental score = alpha * added normalized distance - beta * added normalized preference)
      3. Stop when there are no unvisited products that improve the score 
         (i.e. if all incremental scores > 0), or when all products have been visited.
      4. Return to entrance (ID 0).

      Runtime: O(n^2)
*/
TSPResult TSP::nearestNeighbor() {
    const std::vector<Product>& products = graph.getProducts();
    int n = products.size();

    std::vector<bool> visited(n, false); // contains IDs and whether or not they've been visited
    std::vector<int> bestRoute; // contains the current route; we add a product on each step

    bestRoute.push_back(0); // start at entrance
    visited[0] = true;

    double bestDistance = 0.0; // stores the total euclidean distance of the current (best) route
    double preference = 0.0; // stores sum of all preference values of products in current (best) route

    // upper bounds for normalization
    double maxDistSum = graph.maxDistanceSum();
    double maxPrefSum = graph.maxPreferenceSum();

    int current = 0; // current ID = 0 (entrance)

    // pick the best starting step 
    // (might increase score, but that's ok because customer must visit at least one product)
    int firstStep = -1;
    double bestFirstScore = std::numeric_limits<double>::infinity();

    for(int i = 1; i < n; i ++) {
        double addedDist = graph.distance(0, i);
        double addedPref = products[i].preference;
        double delta = alpha * addedDist / maxDistSum - beta * addedPref / maxPrefSum;

        if(delta < bestFirstScore) {
            bestFirstScore = delta;
            firstStep = i;
        }
    }
    // at this point, firstStep != -1
    
    // add the first product to route
    bestDistance += graph.distance(0, firstStep); // add euclidean distance from entrance to first step
    preference += products[firstStep].preference;
    bestRoute.push_back(firstStep);
    visited[firstStep] = true;
    current = firstStep;

    // keep greedily adding if score improves (improves = decreases)
    while(true) {
        int bestStep = -1; // stores ID of the product that minimizes the "incremental score"
        double bestDelta = 0; // next step must improve score, so delta < 0

        // check all unvisited products
        for(int i = 1; i < n; i ++) {
            if(visited[i]) continue;

            double addedDist = graph.distance(current, i);
            double addedPref = products[i].preference;
            double delta = alpha * addedDist / maxDistSum - beta * addedPref / maxPrefSum;

            if(delta < bestDelta) { // improvement
                bestDelta = delta;
                bestStep = i;
            }
        }

        // if no step improves the current score, stop visiting more products
        if(bestStep == -1) break;

        // take best step
        bestDistance += graph.distance(current, bestStep);

        preference += products[bestStep].preference;
        bestRoute.push_back(bestStep);
        visited[bestStep] = true;
        current = bestStep;
    }

    // return to entrance
    bestDistance += graph.distance(current, 0);
    bestRoute.push_back(0);

    double bestScore = alpha * bestDistance / maxDistSum - beta * preference / maxPrefSum;
    return {bestRoute, bestDistance, preference, bestScore};
}

/*
    2-Opt Local Search Heuristic
    ----------------------------
    This algorithm attempts to improve an existing feasible route by iteratively
    performing "2-opt swaps":
      1. Start with the nearest neighbor solution as an initial route.
      2. For every pair of edges (i-1,i) and (j,j+1), try reversing the segment 
         between i and j to produce a new route.
      3. If a strictly better route is found, adopt it and repeat. 
         Stop when no further improvement is possible.

    Runtime: O(n^2) per improvement pass.
    
    Note: The starting route is restricted by nearest neighbor, so 2-opt can only 
    rearrange products that NN already chose to visit.
*/
TSPResult TSP::twoOpt() {
    const std::vector<Product>& products = graph.getProducts();
    //int n = products.size();

    // start from a feasible initial route (nearest neighbor)
    TSPResult nnResult = nearestNeighbor();
    std::vector<int> bestRoute = nnResult.bestRoute;

    // baseline metrics for this route
    double bestScore = nnResult.score; // initial score
    double bestDistance = nnResult.distance; // euclidean distance of best route
    double bestPreference = nnResult.preference; // total preference of best route

    // upper bounds for normalization
    double maxDistSum = graph.maxDistanceSum();
    double maxPrefSum = graph.maxPreferenceSum();
    
    bool improved = true;

    // keep trying to improve the route until no improvement is found
    while(improved) {
        improved = false;

        // try all possible 2-opt swaps: choose two edges (i-1,i) and (j,j+1)
        // and reverse the segment between i and j.
        for(size_t i = 1; i < bestRoute.size() - 2; i ++) { // start at 1 because we don't want to swap out entrance
            for(size_t j = i + 1; j < bestRoute.size() - 1; j ++) {
                // create a candidate route by reversing between i and j
                std::vector<int> newRoute = bestRoute;
                std::reverse(newRoute.begin() + i, newRoute.begin() + j + 1);

                // evaluate the candidate route
                double totalDist = 0.0; // euclidean distance sum
                double totalPref = 0.0; // preference sum

                // walk through consecutive paths
                for(size_t k = 0; k < newRoute.size() - 1; k ++) {
                    totalDist   += graph.distance(newRoute[k], newRoute[k+1]);
                    if(k != 0 && k)
                        totalPref += products[newRoute[k]].preference;
                }
                // last step back to entracne is already in newRoute

                double newScore = alpha * totalDist / maxDistSum - beta * totalPref / maxPrefSum;

                // if the new route is strictly better, adopt it
                if(newScore < bestScore) {
                    bestRoute = newRoute;
                    bestScore = newScore;
                    bestDistance = totalDist;
                    bestPreference = totalPref;
                    improved = true;
                }
            }
        }
    }

    return {bestRoute, bestDistance, bestPreference, bestScore};
}
