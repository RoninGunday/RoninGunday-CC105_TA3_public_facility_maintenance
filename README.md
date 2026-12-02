# Smart City Infrastructure and Resource Management System
**CC105 Data Structure - Terminal Assessment 3 - Group 3: Public Facility Maintenance**

A C++17 console application that helps a municipal facilities coordinator find
assets (air conditioners, water pumps, electrical panels), prioritize service
requests, and plan routes. Supports UN SDG 9 (Industry, Innovation and Infrastructure)
by keeping public facilities maintained and repaired quickly.

## Data structures used
| Structure | File | Purpose |
|---|---|---|
| Binary Search Tree | `src/BST.*` | Index assets by ID, in-order listing |
| Hash table (separate chaining) | `src/HashTable.*` | Look up assets by ID, handles collisions |
| Binary max-heap | `src/Heap.*` | Dispatch requests: highest urgency first, earlier arrival breaks ties |
| Graph (adjacency list) + queue | `src/Graph.*` | BFS shortest route (fewest road links) |
| Insertion sort | `src/AssetStore.cpp` | Asset report sorted by name, ID as tie-breaker |

## Requirements
- C++17 compiler (g++ 9 or newer, tested with g++ -std=c++17)

## Build
From the project root folder:

```
g++ -std=c++17 -Wall -Wextra -o smartcity src/main.cpp src/Asset.cpp src/AssetStore.cpp src/BST.cpp src/HashTable.cpp src/Heap.cpp src/Graph.cpp src/Utils.cpp
```

## Run
Run from the project root so the program can find the `data` folder.

- Windows: `.\smartcity.exe`
- Linux / macOS: `./smartcity`

Dataset path: `data/` (`assets.txt`, `requests.txt`, `locations.txt`, `links.txt`).
To use another folder: `./smartcity path/to/folder`

## Memory check (optional)
```
g++ -std=c++17 -g -fsanitize=address -o smartcity_asan src/main.cpp src/Asset.cpp src/AssetStore.cpp src/BST.cpp src/HashTable.cpp src/Heap.cpp src/Graph.cpp src/Utils.cpp
```

## Memory ownership
- `AssetStore` creates every `Asset` with `new` and deletes them in its destructor.
- `BST` and `HashTable` own only their own nodes (freed in their destructors); they just point to assets.
- Everything else lives on the stack in `main()` and is cleaned up automatically.

## Demo data (Group 3)
- Locations: A Facilities Office, B Main Library, C Sports Center, D Civic Hall, E Community Center, F Archive Building, G Closed Annex
- Road links: A-B, A-C, B-D, C-D, D-E, E-F (G is isolated)
- 11 assets; IDs 103 and 113 collide in the hash table
- 6 requests; R2 and R4 both urgency 5 (R2 first); R5 is at isolated location G
- BFS check: A to F = A -> B -> D -> E -> F (4 links); A to G = unreachable

## Group members
(Add names and contributions here)
