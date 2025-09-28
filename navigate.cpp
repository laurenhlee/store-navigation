#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "graph.h"
#include "tsp.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Error: usage: " << argv[0] << " <store file> <preferences file> <output file>\n";
        exit(1);
    }

    std::string storeFile = argv[1];
    std::string prefFile = argv[2];
    std::string outFile  = argv[3];

    Graph graph;
    graph.loadProducts(storeFile); // loads products from file

    Customer customer;
    customer.loadPreferences(prefFile); // loads preferences from file
    graph.applyPreferences(customer); // applies preferences to each product

    double alpha, beta;
    std::cout << "Enter importance ratio [distance weight alpha] [space] [preference weight beta]: ";
    std::cin >> alpha >> beta;

    while(alpha + beta != 1.0) {
        std::cout << "Importance ratio must sum to 1.0. \nPlease re-enter [alpha] [beta]: ";
        std::cin >> alpha >> beta;
    }

    std::ofstream fout(outFile);
    if(!fout.is_open()) {
        std::cerr << "Error: could not open output file " << outFile << "\n";
        exit(1);
    }

    fout << "=====================================\n";
    fout << "         SHOPPING ROUTE REPORT        \n";
    fout << "=====================================\n\n";

    fout << std::fixed << std::setprecision(2);

    // customer summary
    fout << "Alpha (distance weight):   " << alpha << "\n";
    fout << "Beta  (preference weight): " << beta  << "\n";
    if (alpha > beta)
        fout << "→ You care more about DISTANCE than preference.\n\n";
    else if (beta > alpha)
        fout << "→ You care more about PREFERENCE than distance.\n\n";
    else
        fout << "→ You care equally about distance and preference.\n\n";
    
    // collect results
    TSP tsp(graph, alpha, beta);
    bool didBrute = false;
    TSPResult bf, nn, opt;

    const auto& products = graph.getProducts(); // store products vector for printing out route


    if(graph.numProducts() <= 8) {
        bf = tsp.bruteForce();
        didBrute = true;
    }

    nn = tsp.nearestNeighbor();
    opt = tsp.twoOpt();

    // comparison table
    fout << "--- Comparison of Methods ---\n";
    fout << std::left << std::setw(18) << "Method"
         << std::right << std::setw(12) << "Distance"
         << std::setw(15) << "Preference" << "\n";
    fout << "------------------------------------------\n";

    if(didBrute) {
        fout << std::left << std::setw(18) << "Brute Force"
             << std::right << std::setw(12) << bf.distance
             << std::setw(15) << bf.preference << "\n";
    }

    fout << std::left << std::setw(18) << "Nearest Neighbor"
         << std::right << std::setw(12) << nn.distance
         << std::setw(15) << nn.preference << "\n";

    fout << std::left << std::setw(18) << "2-Opt"
         << std::right << std::setw(12) << opt.distance
         << std::setw(15) << opt.preference << "\n";

    
    // print detailed routes
    fout << "\n········································\n\n";
    if(didBrute) {
        fout << ">> Brute Force Method\n";
        fout << "Total distance:   " << bf.distance << "\n";
        fout << "Total preference: " << bf.preference << "\n";
        fout << "Route:\n";

        for (size_t i = 0; i < bf.bestRoute.size(); i++) {
            int idx = bf.bestRoute[i];
            const Product p = products[idx];

            fout << "   " << p.name
                 << " (" << p.x << "," << p.y << ")";
            if (i != bf.bestRoute.size() - 1)
                fout << "\n      ↓\n";
        }
        fout << "\n\n········································\n\n";
    }

    fout << ">> Nearest Neighbor Method\n";
    fout << "Total distance:   " << nn.distance << "\n";
    fout << "Total preference: " << nn.preference << "\n";
    fout << "Route:\n";

    for (size_t i = 0; i < nn.bestRoute.size(); i++) {
        int idx = nn.bestRoute[i];
        const Product p = products[idx];

        fout << "   " << p.name
             << " (" << p.x << "," << p.y << ")";
        if (i != nn.bestRoute.size() - 1)
            fout << "\n      ↓\n";
    }
    fout << "\n\n········································\n\n";

    fout << ">> 2-opt Improvement Method\n";
        fout << "Total distance:   " << opt.distance << "\n";
        fout << "Total preference: " << opt.preference << "\n";
        fout << "Route:\n";

        for (size_t i = 0; i < opt.bestRoute.size(); i++) {
            int idx = opt.bestRoute[i];
            const Product p = products[idx];

            fout << "   " << p.name
                 << " (" << p.x << "," << p.y << ")";
            if (i != opt.bestRoute.size() - 1)
                fout << "\n      ↓\n";
        }
    fout << "\n\n········································\n\n";

    fout << "=====================================\n";
    fout << " End of report. Happy shopping! 🛒 \n";
    fout << "=====================================\n";

    fout.close();

    std::cout << "Results written to " << outFile << "\n";
    return 0;
}
