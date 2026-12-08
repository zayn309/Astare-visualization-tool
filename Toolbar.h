#pragma once
#include <SDL.h>
#include <cstring>
#include <vector>

// A row of buttons, one of which is selected.
class Toolbar {
private:
    static const int TEXT_SCALE = 2;

    SDL_Rect area;
    std::vector<const char*> labels;
    int selected = 0;

    // 5x7 pixel letters, one number per row. Only has the letters the buttons
    // use: add new ones here if a new label needs them.
    static const unsigned char* glyph(char letter) {
        struct Glyph { char letter; unsigned char rows[7]; };
        static const Glyph FONT[] = {
            { '*', { 0x00, 0x15, 0x0E, 0x1F, 0x0E, 0x15, 0x00 } },
            { 'A', { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 } },
            { 'B', { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E } },
            { 'D', { 0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E } },
            { 'E', { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F } },
            { 'F', { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10 } },
            { 'G', { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E } },
            { 'I', { 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E } },
            { 'J', { 0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C } },
            { 'K', { 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 } },
            { 'R', { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 } },
            { 'S', { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E } },
            { 'T', { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 } },
            { 'Y', { 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 } },
        };
        for (const Glyph& g : FONT) {
            if (g.letter == letter) {
                return g.rows;
            }
        }
        return NULL;
    }

    static void drawText(SDL_Renderer* renderer, const char* text, int x, int y) {
        for (; *text; text++, x += 6 * TEXT_SCALE) {
            const unsigned char* rows = glyph(*text);
            for (int row = 0; rows && row < 7; row++) {
                for (int col = 0; col < 5; col++) {
                    if (rows[row] & (0x10 >> col)) {
                        SDL_Rect pixel = { x + col * TEXT_SCALE, y + row * TEXT_SCALE, TEXT_SCALE, TEXT_SCALE };
                        SDL_RenderFillRect(renderer, &pixel);
                    }
                }
            }
        }
    }

public:
    Toolbar(SDL_Rect area, std::vector<const char*> labels) : area(area), labels(labels) {}

    void select(int index) {
        selected = index;
    }

    // Returns the index of the button at this position, or -1.
    int button_at(int x, int y) const {
        SDL_Point pos = { x, y };
        if (!SDL_PointInRect(&pos, &area)) {
            return -1;
        }
        return (x - area.x) * int(labels.size()) / area.w;
    }

    void draw(SDL_Renderer* renderer) const {
        int count = int(labels.size());
        int button_width = area.w / count;

        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderFillRect(renderer, &area);

        for (int i = 0; i < count; i++) {
            SDL_Rect button = { area.x + i * button_width + 4, area.y + 4, button_width - 8, area.h - 8 };
            if (i == selected)
                SDL_SetRenderDrawColor(renderer, 30, 110, 220, 255);
            else
                SDL_SetRenderDrawColor(renderer, 85, 85, 85, 255);
            SDL_RenderFillRect(renderer, &button);

            int text_width = (int(std::strlen(labels[i])) * 6 - 1) * TEXT_SCALE;
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            drawText(renderer, labels[i], button.x + (button.w - text_width) / 2, button.y + (button.h - 7 * TEXT_SCALE) / 2);
        }
    }
};
