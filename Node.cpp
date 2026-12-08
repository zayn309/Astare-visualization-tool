#include "Node.h"

#include <limits>

Node::Node(int row, int col, int width, int total_rows)
{

    this->row = row;
    this->col = col;
    this->x = row * width;
    this->y = col * width;
    this->color = WHITE;
    this->neighbors.resize(0);
    this->width = width;
    this->total_rows = total_rows;
    this->G_score = std::numeric_limits<double>::infinity();
    this->F_score = std::numeric_limits<double>::infinity();
    this->modifiable = true;

}

SDL_Point Node::get_pos()
{
    return { row, col };
}

bool Node::is_modifiable() {
    return this->modifiable;
}    
bool Node::is_open() const {
    return this->color == GREEN;
}    
bool Node::is_closed() const {
    return this->color == RED;
}

bool Node::is_barrier() const {
    return this->color == BLACK;
}

bool Node::is_start() const {
    return this->color == ORANGE;
}

bool Node::is_end() const {
    return this->color == PURPLE;
}

bool Node::is_path() const {
    return this->color == TURQUOISE;
}

void Node::make_unmodifiable() {
    this->modifiable = false;
}

void Node::reset() {
    this->color = WHITE;
}

void Node::clear_search()
{
    this->G_score = std::numeric_limits<double>::infinity();
    this->F_score = std::numeric_limits<double>::infinity();
    if (this->is_open() || this->is_closed() || this->is_path()) {
        this->reset();
    }
}


void Node::make_start() {
    this->color = ORANGE;
}

void Node::make_closed() {
    this->color = RED;
}

void Node::make_open() {
    this->color = GREEN;
}

void Node::make_barrier() {
    this->color = BLACK;
}

void Node::make_end() {
    this->color = PURPLE;
}

void Node::make_path() {
    this->color = TURQUOISE;
}

void Node::draw(SDL_Renderer* renderer) const {
    SDL_Rect rect = { x, y, this->width, this->width };
    SDL_SetRenderDrawColor(renderer, this->color.r, this->color.g, this->color.b, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void Node::update_neighbors(Grid<Node>& grid) {
    neighbors.clear();
    if (this->is_barrier()) {
        return;
    }

    // The border is always a barrier, so these are never out of bounds.
    Node* down = grid[row + 1][col];
    Node* up = grid[row - 1][col];
    Node* right = grid[row][col + 1];
    Node* left = grid[row][col - 1];

    for (Node* node : { down, up, right, left }) {
        if (!node->is_barrier()) {
            neighbors.push_back(node);
        }
    }

    if (grid.is_diagonal()) {
        // Skip a diagonal move if it would squeeze between two walls.
        auto add_diagonal = [this](Node* node, Node* side1, Node* side2) {
            if (!node->is_barrier() && !(side1->is_barrier() && side2->is_barrier())) {
                neighbors.push_back(node);
            }
        };

        add_diagonal(grid[row + 1][col + 1], down, right);
        add_diagonal(grid[row - 1][col + 1], up, right);
        add_diagonal(grid[row + 1][col - 1], down, left);
        add_diagonal(grid[row - 1][col - 1], up, left);
    }
}


std::vector<Node*>& Node::get_neighbors() {
    return this->neighbors;
}

bool Node::operator<(const Node& other) const {
    return false;
}