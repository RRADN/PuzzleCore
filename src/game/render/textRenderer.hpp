#pragma once

#include <SDL3/SDL_render.h>

#include <string>

namespace puzzletecore {

// Renders text with a built-in 5x7 bitmap font, so the game has no external
// font file and no SDL_ttf dependency. Text scales with fontSize / 7.
class TextRenderer {
public:
    TextRenderer() = default;

    void draw(SDL_Renderer* renderer,
              const std::string& text,
              float x,
              float y,
              int fontSize,
              SDL_Color color);

    void drawCentered(SDL_Renderer* renderer,
                      const std::string& text,
                      float centerX,
                      float y,
                      int fontSize,
                      SDL_Color color);

    // Returns the size of a rendered string without drawing it.
    SDL_FRect measure(const std::string& text, int fontSize) const;

    void clearCache() {}

private:
    static float scaleFor(int fontSize);
};

} // namespace puzzletecore