#pragma once
#include "Node.h"
#include "heuristicFunction.h"
#include <unordered_map>
#include <functional>
#include <limits>
#include <queue>
#include <stack>
#include <vector>

typedef void (*DrawFunction)(SDL_Renderer*, Grid<Node>&);

class PathFinder {
public:
    virtual ~PathFinder() = default;

    void reconstruct_path(std::unordered_map<Node*, Node*>& came_from, Node* current, Node* start, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) {
        while (came_from.count(current) && !quit_requested()) {
            current = came_from[current];
            if (current != start)
                current->make_path();

            drawScreen(renderer, grid);
        }
    }

    virtual const char* name() const = 0;

    virtual bool uses_heuristic() const { return false; }

    // Returns true if a path was found. Call grid.prepare_search() first.
    virtual bool Run(Node* start_node, Node* end_node, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) = 0;

protected:
    // True if the user closed the window. The quit event stays in the queue so
    // the main loop can shut down normally.
    static bool quit_requested() {
        SDL_PumpEvents();
        return SDL_HasEvent(SDL_QUIT) == SDL_TRUE;
    }

    // Cost of moving between two neighboring nodes.
    static double step_cost(Node* from, Node* to) {
        SDL_Point a = from->get_pos();
        SDL_Point b = to->get_pos();
        return (a.x != b.x && a.y != b.y) ? DIAGONAL_COST : 1.0;
    }

    // prepare_search() sets every G_score to infinity.
    static bool is_visited(Node* node) {
        return node->G_score != std::numeric_limits<double>::infinity();
    }

    // Marks a node as done and shows the progress.
    static void finish_node(Node* node, Node* start, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) {
        if (node != start) {
            node->make_closed();
        }

        drawScreen(renderer, grid);

        SDL_Delay(5);
    }
};

// Always continues from the node with the lowest priority value. A*, Dijkstra
// and Greedy Best-First only differ in how they calculate that value.
class BestFirstSearch : public PathFinder {
private:
    // Keeps its own copy of the score: changing a node's F_score while the node
    // is in the queue would break the queue's ordering.
    struct QueueEntry {
        double F_score;
        Node* node;

        bool operator>(const QueueEntry& other) const {
            return F_score > other.F_score;
        }
    };

protected:
    // The node's G_score is already up to date when this is called.
    virtual double priority(Node* node, Node* end_node) const = 0;

    // Whether to use a newly found route to a node.
    virtual bool accept_route(Node* node, double new_G_score) const {
        // Ignores differences that are only floating point rounding.
        const double EPSILON = 1e-9;
        return new_G_score + EPSILON < node->G_score;
    }

public:
    bool Run(Node* start_node, Node* end_node, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) override {
        start_node->G_score = 0;
        start_node->F_score = priority(start_node, end_node);

        std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> pq;
        pq.push({ start_node->F_score, start_node });

        std::unordered_map<Node*, Node*> parent_map;

        while (!pq.empty()) {

            if (quit_requested()) {
                return false;
            }

            QueueEntry entry = pq.top();
            pq.pop();

            Node* curr_node = entry.node;

            // A better route to this node was found after this entry was added.
            if (entry.F_score > curr_node->F_score) {
                continue;
            }

            if (curr_node == end_node) {
                reconstruct_path(parent_map, curr_node, start_node, grid, renderer, drawScreen);
                return true;
            }

            for (Node* neighbor : curr_node->get_neighbors()) {

                double new_G_score = curr_node->G_score + step_cost(curr_node, neighbor);

                if (accept_route(neighbor, new_G_score)) {
                    parent_map[neighbor] = curr_node;
                    neighbor->G_score = new_G_score;
                    neighbor->F_score = priority(neighbor, end_node);
                    pq.push({ neighbor->F_score, neighbor });

                    if (neighbor != end_node) {
                        neighbor->make_open();
                    }
                }
            }

            finish_node(curr_node, start_node, grid, renderer, drawScreen);
        }
        return false;
    }
};

// Distance so far + estimated distance left. Finds the shortest path.
class Astar : public BestFirstSearch {
public:
    const heuristicFunction* h;

    Astar(const heuristicFunction* h) : h(h) {}

    const char* name() const override { return "A*"; }

    bool uses_heuristic() const override { return true; }

protected:
    double priority(Node* node, Node* end_node) const override {
        return node->G_score + h->calc(node->get_pos(), end_node->get_pos());
    }
};

// Distance so far only. Finds the shortest path, but searches in all directions.
class Dijkstra : public BestFirstSearch {
public:
    const char* name() const override { return "Dijkstra"; }

protected:
    double priority(Node* node, Node*) const override {
        return node->G_score;
    }
};

// Estimated distance left only. Fast, but the path may not be the shortest.
class GreedyBestFirst : public BestFirstSearch {
public:
    const heuristicFunction* h;

    GreedyBestFirst(const heuristicFunction* h) : h(h) {}

    const char* name() const override { return "Greedy Best-First"; }

    bool uses_heuristic() const override { return true; }

protected:
    double priority(Node* node, Node* end_node) const override {
        return h->calc(node->get_pos(), end_node->get_pos());
    }

    // Keeps the first route it finds to each node.
    bool accept_route(Node* node, double) const override {
        return !is_visited(node);
    }
};

// Searches level by level. Finds the path with the fewest steps, which is not
// always the shortest one because diagonal steps are longer.
class BreadthFirst : public PathFinder {
public:
    const char* name() const override { return "BFS"; }

    bool Run(Node* start_node, Node* end_node, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) override {
        start_node->G_score = 0;

        std::queue<Node*> queue;
        queue.push(start_node);

        std::unordered_map<Node*, Node*> parent_map;

        while (!queue.empty()) {

            if (quit_requested()) {
                return false;
            }

            Node* curr_node = queue.front();
            queue.pop();

            if (curr_node == end_node) {
                reconstruct_path(parent_map, curr_node, start_node, grid, renderer, drawScreen);
                return true;
            }

            for (Node* neighbor : curr_node->get_neighbors()) {
                if (!is_visited(neighbor)) {
                    parent_map[neighbor] = curr_node;
                    neighbor->G_score = curr_node->G_score + step_cost(curr_node, neighbor);
                    queue.push(neighbor);

                    if (neighbor != end_node) {
                        neighbor->make_open();
                    }
                }
            }

            finish_node(curr_node, start_node, grid, renderer, drawScreen);
        }
        return false;
    }
};

// Follows one route until it is stuck, then backtracks. Finds a path, but
// usually a long one.
class DepthFirst : public PathFinder {
private:
    struct StackEntry {
        Node* node;
        Node* parent;
    };

public:
    const char* name() const override { return "DFS"; }

    bool Run(Node* start_node, Node* end_node, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) override {
        std::stack<StackEntry> stack;
        stack.push({ start_node, NULL });

        std::unordered_map<Node*, Node*> parent_map;

        while (!stack.empty()) {

            if (quit_requested()) {
                return false;
            }

            StackEntry entry = stack.top();
            stack.pop();

            Node* curr_node = entry.node;

            // A node can be added several times before it is visited.
            if (is_visited(curr_node)) {
                continue;
            }

            if (entry.parent) {
                parent_map[curr_node] = entry.parent;
                curr_node->G_score = entry.parent->G_score + step_cost(entry.parent, curr_node);
            }
            else {
                curr_node->G_score = 0;
            }

            if (curr_node == end_node) {
                reconstruct_path(parent_map, curr_node, start_node, grid, renderer, drawScreen);
                return true;
            }

            for (Node* neighbor : curr_node->get_neighbors()) {
                if (!is_visited(neighbor)) {
                    stack.push({ neighbor, curr_node });

                    if (neighbor != end_node) {
                        neighbor->make_open();
                    }
                }
            }

            finish_node(curr_node, start_node, grid, renderer, drawScreen);
        }
        return false;
    }
};
