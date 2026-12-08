#pragma once

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <SDL.h>

// Cost of one diagonal step (a straight step costs 1).
const double DIAGONAL_COST = std::sqrt(2.0);

class heuristicFunction
{
public:
    virtual ~heuristicFunction() = default;

    virtual double calc(SDL_Point p1, SDL_Point p2) const = 0;
    virtual const char* name() const = 0;

    // A heuristic must never overestimate the real distance, otherwise A* can
    // miss the shortest path.
    virtual bool valid_with_diagonals() const { return true; }
};

class manhattan_distance :
    public heuristicFunction
{
public:
    double calc(SDL_Point p1, SDL_Point p2) const override {
        return std::abs(p1.x - p2.x) + std::abs(p1.y - p2.y);
    }

    const char* name() const override { return "Manhattan"; }

    // Counts a diagonal step as 2, but it only costs sqrt(2).
    bool valid_with_diagonals() const override { return false; }
};

class euclidean_distance :
    public heuristicFunction
{
public:
    double calc(SDL_Point p1, SDL_Point p2) const override {
        double dx = p1.x - p2.x;
        double dy = p1.y - p2.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    const char* name() const override { return "Euclidean"; }
};

// Exact distance on an empty grid with diagonal moves (octile distance).
class diagonal_distance :
    public heuristicFunction
{
public:
    double calc(SDL_Point p1, SDL_Point p2) const override {
        int dx = std::abs(p1.x - p2.x);
        int dy = std::abs(p1.y - p2.y);
        int diagonal_steps = (std::min)(dx, dy);
        int straight_steps = (std::max)(dx, dy) - diagonal_steps;
        return straight_steps + DIAGONAL_COST * diagonal_steps;
    }

    const char* name() const override { return "Diagonal"; }
};

// Returns the selected heuristic, or diagonal distance if the selected one
// would give wrong results with diagonal moves on.
inline const heuristicFunction* usable_heuristic(const heuristicFunction* selected, bool diagonal_moves) {
    static const diagonal_distance fallback;
    if (diagonal_moves && !selected->valid_with_diagonals()) {
        return &fallback;
    }
    return selected;
}
