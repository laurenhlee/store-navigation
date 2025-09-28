# Project Overview
This project is a **shopping route optimizer** based on the Traveling Salesperson Problem (TSP). It computes efficient routes through a store by balancing two factors:
 - **Walking istance minimization** (weighed by _alpha_)
 - **Customer preference maximization** (weighed by _beta_, based on product types)


Unlike the classic TSP, this program does not require visiting every product. It guarantees visiting at least one product, then selects a subset of products that maximize the overall score. It implements **brute-force, nearest neighbor, and 2-opt local search heuristics** and outputs a receipt-style shopping route report with step-by-step product stops.

## Inputs
The program takes three command line arguments:
1. Store directory file (.csv)
2. Customer preference file (.csv)
3. Output file (path where results are written)

### Store Directory CSV

Format:
- First line: header (ignored)
- Second line: entrance coordinates (x, y)
- Remaining lines: product name, product type, x coordinate, y coordinate

All coordinates must lie on the first quadrant of the xy-plane.

Example `store.csv`:
```
# this is a store containing eight products.
0,0
Syrup,Lipstick,1,1
Sugarplumfairy,Lipstick,1,2
Applemist,Skincare,9,13
Marshmallow,Lotion,10,7.5
Sand,Foundation,11,5.5
Gigi,Perfume,16,5
Cloudylake,Perfume,15,9
Secretgarden,Perfume,15.5,3
```
### Customer Preference CSV

Format:
- First line: header (ignored)
- Remaining lines: product type, preference rating (integer 1-10)

Example `customer.csv`:
```
# preference ratings for product types
Lotion,10
Mascara,7
Perfume,9
Shampoo,4
Skincare,5
```
Notes:
- If a product type appears in the store but not in preferences, assign `0`.
- If a preference exists for a product type not in the store, ignore it.

### Alpha & Beta (via stdin)

The program also takes **alpha** and **beta** as inputs through the terminal. These double values must sum to 1.0.
- **alpha**: weight for distance minimization
- **beta**: weight for preference maximization

The higher the alpha, the more the program prioritizes minimizing distance; the higher the beta, the more it prioritizes collecting preferred products.

Scoring formula:
```
Score = alpha * normalized total distance - beta * normalized total preference
```
(lower scores = better routes)

## Normalizing scores
Without normalization, large store dimensions overwhelm preference values (e.g., in a 1000×1000 store, walking distance dominates and almost no products are chosen unless alpha ≈ 0).

To fix this:
- Max distance estimate: maximum pairwise distance between any two products * number of product steps
- Max preference estimate: maximum preference value (10) * number of products

Normalized score formula:
```
Score = alpha * (total distance / max total distance) - beta * (total preference / max total preference)
```

## TSP Algorithms
1. Brute Force
  - Considers all subsets of products (using _bitmasking_ to represent which products are included).
  - For each subset, tries every visiting order (permutation).
  - Exponential runtime O(2^n * n!), feasible only for small n (≤ 8).
2. Nearest Neighbor
  - Greedy algorithm:
    1. Start at entrance.
    2. Pick the product with most negative incremental score (improvement)
    3. Stop if no product improves the score, or all are visited.
    4. Return to entrance.
3. 2-Opt Local Search
  - Starts from the nearest neighbor route.
  - Tries swapping segments of the path ("2-opt swaps")
  - Accepts swaps if they improve score, repeats until no improvement.
  - Can only rearrange products already chosen by nearest neighbor.

## Outputs
The program writes a report to the output file, including:
- Comparison table of all methods
- Total distance & preference score of each method
- Step-by-step route (entrance → products → entrance)

### Output Example
report.txt
```
=====================================
         SHOPPING ROUTE REPORT        
=====================================

Alpha (distance weight):   0.30
Beta  (preference weight): 0.70
→ You care more about PREFERENCE than distance.

--- Comparison of Methods ---
Method                Distance     Preference
------------------------------------------
Brute Force              47.27          42.00
Nearest Neighbor         51.64          42.00
2-Opt                    47.27          42.00

········································

>> Brute Force Method
Total distance:   47.27
Total preference: 42.00
Route:
   Entrance (0.00,0.00)
      ↓
   Marshmallow (10.00,7.50)
      ↓
   Applemist (9.00,13.00)
      ↓
   Cloudylake (15.00,9.00)
      ↓
   Gigi (16.00,5.00)
      ↓
   Secretgarden (15.50,3.00)
      ↓
   Entrance (0.00,0.00)

········································

>> Nearest Neighbor Method
Total distance:   51.64
Total preference: 42.00
Route:
   Entrance (0.00,0.00)
      ↓
   Marshmallow (10.00,7.50)
      ↓
   Cloudylake (15.00,9.00)
      ↓
   Gigi (16.00,5.00)
      ↓
   Secretgarden (15.50,3.00)
      ↓
   Applemist (9.00,13.00)
      ↓
   Entrance (0.00,0.00)

········································

>> 2-opt Improvement Method
Total distance:   47.27
Total preference: 42.00
Route:
   Entrance (0.00,0.00)
      ↓
   Secretgarden (15.50,3.00)
      ↓
   Gigi (16.00,5.00)
      ↓
   Cloudylake (15.00,9.00)
      ↓
   Applemist (9.00,13.00)
      ↓
   Marshmallow (10.00,7.50)
      ↓
   Entrance (0.00,0.00)

········································

=====================================
 End of report. Happy shopping! 🛒 
=====================================

```

## Usage
```
./navigate <store_csv> <preferences_csv> <output_file>
```
Example:
```
./navigate store.csv customer.csv report.txt
```

## Requirements
- C++17 compiler
- Input CSV files:
  - `store.csv`: `name,type,x,y`
  - `preferences.csv` :`type,preference`
 
## Challenges & Improvements
- **Subset brute force**: Switched from “all product permutations” to subsets + permutations with bitmasking.
- **Enforcing first product visit**: Prevented early stopping at the entrance for high-alpha runs.
- **Normalization**: Balanced large store coordinates with fixed preference range weighting.
- **Readable reports**: Added receipt-style headers, arrows, and a comparison table.

## Future Improvements
- Option to force visiting all products (mode flag)
- Multi-customer optimization (e.g. family shopping lists)
- Implement advanced heuristics (k-opt, simulated annealing) for larger stores
- Visual plotting of store layout and best route


