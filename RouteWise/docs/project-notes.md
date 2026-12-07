# Academic project notes

## Abstract
RouteWise is a campus navigation prototype that uses graph theory to solve weighted pathfinding problems. It represents campus facilities as vertices and walkable connections as edges with distance and travel-time weights. Dijkstra's algorithm computes shortest, fastest and stair-avoiding routes under normal and simulated maintenance conditions. An offline visualization displays the selected route, its metrics and alternative optimization modes.

## Problem statement
Visitors and students may need to choose routes according to distance, time or physical constraints. A graph-based model demonstrates how differing objective functions and unavailable edges affect path selection.

## Objectives and methodology
1. Model the sample campus with 12 vertices and 23 undirected weighted edges.
2. Filter edges for closures and stair avoidance.
3. Compute optimal paths with a min-priority queue and predecessor reconstruction.
4. Generate all 864 route results, serialize them and display them in a browser.
5. Verify optimality with an independent Floyd–Warshall oracle and test user interactions.

## Example demonstration
Start at Main Gate (0), choose Innovation Lab (4), compare Shortest and Fastest, then switch to Step-free. Select maintenance closure to exclude the Library–Engineering Hall connection. Export the route summary. Explain that the data and closure are simulated.

## Viva questions
- Why Dijkstra instead of BFS? BFS minimizes edge count, not nonuniform weights.
- Why must weights be nonnegative? Dijkstra settles distances greedily; negative weights can invalidate settled distances.
- What is a priority queue? A container that retrieves the item with minimum key here.
- How is a route reconstructed? Follow predecessor links from the target to the source and reverse them.
- How does step-free routing work? It filters marked stair edges before graph search.
- How are closures simulated? The maintenance-marked edge is omitted when the scenario is active.
- How is optimality tested? Floyd–Warshall independently computes optimal costs for all pairs; the tests also validate actual paths and totals.
- Why precompute? The small static network allows an offline interactive UI without a backend. For large or dynamic networks, compute routes on demand.
- Is this a real navigation system? No, the graph is fictional and the accessibility flag is only a simplified demonstration.

## Personalization ideas
Replace the sample network with a documented campus survey, implement validated file input, add your own test cases, compare A* with Dijkstra and record a demonstration. Do not claim original authorship or real-world performance measurements without doing the relevant work. Follow your institution's AI-use and academic integrity policy.
