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
| Left Shift | Turn diagonal moves on / off |
| M / E / D | Manhattan / Euclidean / Diagonal heuristic |

Manhattan overestimates when diagonal moves are on, so the Diagonal heuristic is used instead. The window title shows the one in use.

# build
Open the `.sln` in Visual Studio and choose **x64**, or use CMake with MinGW-w64 (64-bit):
```
cmake -S . -B build -G Ninja
cmake --build build
```
