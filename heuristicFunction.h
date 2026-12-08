#pragma once

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <SDL.h>

// Cost of one diagonal step (a straight step costs 1).
const double DIAGONAL_COST = std::sqrt(2.0);

// A heuristic must never overestimate the real distance, otherwise A* can miss
// the shortest path. Manhattan distance does that with diagonal moves.
class heuristicFunction
{
public:
    virtual ~heuristicFunction() = default;

    virtual double calc(SDL_Point p1, SDL_Point p2) const = 0;
    virtual const char* name() const = 0;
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
