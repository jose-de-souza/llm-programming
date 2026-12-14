#!/usr/bin/env python3
"""Dijkstra 1959: shortest paths, the algorithm inside every GPS.

A small road map (distances in km, roughly the real Portuguese ones),
and the exact algorithm from the 3-page 1959 paper. Run with --trace to
watch the frontier expand like a ripple.

    python3 dijkstra.py
    python3 dijkstra.py --trace
    python3 dijkstra.py Faro Braga
"""

import heapq
import sys

# The "web" of roads: each entry is  city: [(neighbour, km), ...]
ROADS = {
    "Lisboa":  [("Setubal", 50), ("Evora", 130), ("Leiria", 130), ("Santarem", 80)],
    "Setubal": [("Lisboa", 50), ("Evora", 100), ("Beja", 140)],
    "Evora":   [("Lisboa", 130), ("Setubal", 100), ("Beja", 80), ("Santarem", 120)],
    "Beja":    [("Evora", 80), ("Setubal", 140), ("Faro", 150)],
    "Faro":    [("Beja", 150)],
    "Santarem":[("Lisboa", 80), ("Evora", 120), ("Leiria", 70)],
    "Leiria":  [("Lisboa", 130), ("Santarem", 70), ("Coimbra", 70)],
    "Coimbra": [("Leiria", 70), ("Aveiro", 60), ("Viseu", 90)],
    "Aveiro":  [("Coimbra", 60), ("Porto", 70)],
    "Viseu":   [("Coimbra", 90), ("Porto", 130), ("Braga", 170)],
    "Porto":   [("Aveiro", 70), ("Viseu", 130), ("Braga", 50)],
    "Braga":   [("Porto", 50), ("Viseu", 170)],
}


def dijkstra(start, trace=False):
    """Return (shortest known distance, previous city) for every city.

    The idea, as in the 1959 paper: grow a region of cities whose
    shortest distance is SETTLED, always absorbing next the unsettled
    city that is currently nearest. Nothing can ever undercut that city
    later (any other route would have to pass through something even
    farther), so greed is provably safe here.
    """
    dist = {city: float("inf") for city in ROADS}
    prev = {city: None for city in ROADS}
    dist[start] = 0
    # The frontier: candidates for the next nearest city.
    frontier = [(0, start)]           # a heap: pop gives the smallest
    settled = set()

    while frontier:
        d, city = heapq.heappop(frontier)
        if city in settled:
            continue                   # stale entry, already settled closer
        settled.add(city)
        if trace:
            print(f"  settle {city:<9} at {d:>4} km   "
                  f"(settled {len(settled):>2}/{len(ROADS)})")
        # Relax: does going through `city` improve any neighbour?
        for neighbour, km in ROADS[city]:
            alt = d + km
            if alt < dist[neighbour]:
                dist[neighbour] = alt
                prev[neighbour] = city
                heapq.heappush(frontier, (alt, neighbour))
    return dist, prev


def path_to(prev, target):
    out = []
    while target is not None:
        out.append(target)
        target = prev[target]
    return " → ".join(reversed(out))


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    trace = "--trace" in sys.argv
    start = args[0] if args else "Lisboa"
    goal = args[1] if len(args) > 1 else None
    if start not in ROADS or (goal and goal not in ROADS):
        sys.exit(f"Unknown city. Choose from: {', '.join(sorted(ROADS))}")

    print(f"Shortest roads from {start}:")
    dist, prev = dijkstra(start, trace)
    if goal:
        print(f"\n{start} → {goal}: {dist[goal]} km via {path_to(prev, goal)}")
    else:
        print()
        for city in sorted(ROADS, key=dist.get):
            if city != start:
                print(f"  {city:<9} {dist[city]:>4} km   {path_to(prev, city)}")
    print("\nThings to try: add a motorway (edge) Lisboa-Coimbra 200 km and see")
    print("which routes change; delete Porto and watch Braga reroute; --trace")
    print("shows the settling order — always nearest-first, never revisited.")
