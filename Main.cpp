#include <iostream>
#include <string>

#define SDL_MAIN_HANDLED
#include <SDL.h>

#include "Grid.h"
#include "Node.h"
#include "pathFinder.h"

SDL_Color WHITE     = { 255, 255, 255, 255 };
SDL_Color RED       = { 255, 0, 0, 255 };
SDL_Color GREEN     = { 0, 255, 0, 255 };
SDL_Color BLUE      = { 0, 0, 255, 255 };
SDL_Color YELLOW    = { 255, 255, 0, 255 };
SDL_Color BLACK     = { 0, 0, 0, 255 };
SDL_Color PURPLE    = { 128, 0, 128, 255 };
SDL_Color ORANGE    = { 255, 165, 0, 255 };
SDL_Color TURQUOISE = { 64, 224, 208, 255 };
SDL_Color GREY      = { 128, 128, 128, 255 };

bool operator==(const SDL_Color& a, const SDL_Color& b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}


void drawScreen(SDL_Renderer* renderer, Grid<Node>& grid) {

    SDL_SetRenderDrawColor(renderer, WHITE.r, WHITE.g, WHITE.b, WHITE.a);
    SDL_RenderClear(renderer);
    grid.draw(renderer);
    SDL_RenderPresent(renderer);

}

// Returns the node under the mouse, or NULL if there is none that can be changed.
Node* getNodeAt(Grid<Node>& grid, int x, int y) {
    int gap = grid.get_width() / grid.get_rows();
    int row = x / gap;
    int col = y / gap;

    if (x < 0 || y < 0 || row >= grid.get_rows() || col >= grid.get_rows()) {
        return NULL;
    }

    Node* node = grid[row][col];
    return node->is_modifiable() ? node : NULL;
}

void updateTitle(SDL_Window* window, const Astar& astar, const Grid<Node>& grid) {
    std::string title = "A* algorithm visualizer | Heuristic: ";
    title += usable_heuristic(astar.h, grid.is_diagonal())->name();
    title += grid.is_diagonal() ? " | Diagonal moves: on" : " | Diagonal moves: off";
    SDL_SetWindowTitle(window, title.c_str());
}


int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "Could not start SDL: " << SDL_GetError() << std::endl;
        return 1;
    }

    const int ROWS = 50;
    const int WIDTH = 800;

    SDL_Window* window = SDL_CreateWindow("A* algorithm visualizer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, WIDTH, 0);
    SDL_Renderer* renderer = window ? SDL_CreateRenderer(window, -1, 0) : NULL;
    if (!renderer) {
        std::cerr << "Could not create the window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    Grid<Node> grid(ROWS, WIDTH);

    Node* start = NULL;
    Node* end = NULL;

    manhattan_distance manhattan;
    euclidean_distance euclidean;
    diagonal_distance diagonal;

    Astar astar(&manhattan);

    updateTitle(window, astar, grid);
    drawScreen(renderer, grid);

    SDL_Event event;

    bool quit = false;

    bool is_drawing = false;
    bool is_resetting = false;

    // Wait for input instead of redrawing all the time.
    while (!quit && SDL_WaitEvent(&event)) {

        do {
            // The node to draw on or erase because of this event, if any.
            Node* node = NULL;

            if (event.type == SDL_QUIT) {
                quit = true;
            }
            else if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                switch (event.key.keysym.sym) {
                case SDLK_c:
                    grid.reset();
                    start = NULL;
                    end = NULL;
                    is_drawing = false;
                    break;
                case SDLK_LSHIFT:
                    grid.toggle_diagonal();
                    break;
                case SDLK_m:
                    astar.h = &manhattan;
                    break;
                case SDLK_e:
                    astar.h = &euclidean;
                    break;
                case SDLK_d:
                    astar.h = &diagonal;
                    break;
                case SDLK_SPACE:
                    if (start && end) {
                        grid.prepare_search();
                        astar.Run(start, end, grid, renderer, &drawScreen);

                        // Ignore keys and clicks made during the search.
                        SDL_PumpEvents();
                        SDL_FlushEvents(SDL_KEYDOWN, SDL_MOUSEWHEEL);
                        is_drawing = false;
                        is_resetting = false;
                    }
                    break;
                }
                updateTitle(window, astar, grid);
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN) {
                node = getNodeAt(grid, event.button.x, event.button.y);

                if (event.button.button == SDL_BUTTON_LEFT && !is_resetting) {
                    // Start and end need their own click, so dragging after
                    // placing one of them never places anything else.
                    if (start && end) {
                        is_drawing = true;
                    }
                    else if (node && !start && node != end) {
                        start = node;
                        start->make_start();
                    }
                    else if (node && !end && node != start) {
                        end = node;
                        end->make_end();
                    }
                }
                else if (event.button.button == SDL_BUTTON_RIGHT && !is_drawing) {
                    is_resetting = true;
                }
            }
            else if (event.type == SDL_MOUSEBUTTONUP) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    is_drawing = false;
                }
                else if (event.button.button == SDL_BUTTON_RIGHT) {
                    is_resetting = false;
                }
            }
            else if (event.type == SDL_MOUSEMOTION) {
                node = getNodeAt(grid, event.motion.x, event.motion.y);
            }

            if (node && is_drawing && node != start && node != end) {
                node->make_barrier();
            }
            else if (node && is_resetting) {
                node->reset();
                if (node == start)
                    start = NULL;
                else if (node == end)
                    end = NULL;
            }

        } while (!quit && SDL_PollEvent(&event));

        drawScreen(renderer, grid);

    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
