#pragma once
#include "Node.h"
#include "heuristicFunction.h"
#include <unordered_map>
#include <functional>
#include <queue>
#include <vector>

typedef void (*DrawFunction)(SDL_Renderer*, Grid<Node>&);

class PathFinder {
public:
    virtual ~PathFinder() = default;

    void reconstruct_path(std::unordered_map<Node*, Node*>& came_from, Node* current, Node* start, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) {
        while (came_from.count(current)) {
            current = came_from[current];
            if (current != start)
                current->make_path();

            drawScreen(renderer, grid);
        }
    }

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
};

class Astar : public PathFinder {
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

public:
    const heuristicFunction* h;

    Astar(const heuristicFunction* h) : h(h) {}

    bool Run(Node* start_node, Node* end_node, Grid<Node>& grid, SDL_Renderer* renderer, DrawFunction drawScreen) override {
        // Ignores differences that are only floating point rounding.
        const double EPSILON = 1e-9;

        const heuristicFunction* heuristic = usable_heuristic(h, grid.is_diagonal());

        start_node->G_score = 0;
        start_node->F_score = heuristic->calc(start_node->get_pos(), end_node->get_pos());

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

                double tentative_G_score = curr_node->G_score + step_cost(curr_node, neighbor);

                if (tentative_G_score + EPSILON < neighbor->G_score) {
                    parent_map[neighbor] = curr_node;
                    neighbor->G_score = tentative_G_score;
                    neighbor->F_score = tentative_G_score + heuristic->calc(neighbor->get_pos(), end_node->get_pos());
                    pq.push({ neighbor->F_score, neighbor });

                    if (neighbor != end_node) {
                        neighbor->make_open();
                    }
                }
            }

            if (curr_node != start_node) {
                curr_node->make_closed();
            }

            drawScreen(renderer, grid);

            SDL_Delay(5);
        }
        return false;
    }
};
