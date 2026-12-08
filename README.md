# overview
A* Algorithm Pathfinding Simulator: This interactive tool lets you simulate the A* algorithm as it searches for the shortest path between two points. See how the algorithm uses heuristics to make decisions about which path to follow, and experiment with different starting points and barriers to see how it affects the outcome. With this tool, you can gain a deeper understanding of the A* algorithm and how it works.
<p align="center">
  <img src="https://user-images.githubusercontent.com/102887305/234057844-564db5d0-4a05-4a0c-bb89-f3e5b4167cac.gif" alt="Sublime's custom image"/>
</p>


# controls
| Input | Action |
|---|---|
| Left click | Place the start, then the end |
| Left click / drag | Draw walls (once start and end are placed) |
| Right click / drag | Erase |
| Space | Run the search |
| C | Clear the grid |
| Buttons below the grid | Choose the algorithm |
| D / E | Diagonal / Euclidean heuristic (A* and Greedy only) |

Diagonal moves are always on.

# algorithms
| Algorithm | Shortest path? | How it searches |
|---|---|---|
| A* | Yes | Distance so far + estimated distance left |
| BFS | Not always | Level by level, finds the fewest steps |
| DFS | No | Follows one route until stuck, then backtracks |
| Dijkstra | Yes | Distance so far, in all directions |
| Greedy Best-First | No | Estimated distance left only |

Switching algorithm keeps the maze, so you can compare them on the same one.

# build
Open the `.sln` in Visual Studio and choose **x64**, or use CMake with MinGW-w64 (64-bit):
```
cmake -S . -B build -G Ninja
cmake --build build
```
