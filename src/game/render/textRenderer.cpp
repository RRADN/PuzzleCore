#include "textRenderer.hpp"

#include "font5x7.hpp"

#include <SDL3/SDL_render.h>

#include <string>

namespace puzzletecore {

float TextRenderer::scaleFor(int fontSize) {
    return fontSize / 7.0f;
}

void TextRenderer::draw(SDL_Renderer* renderer,
                        const std::string& text,
                        float x,
                        float y,
                        int fontSize,
                        SDL_Color color) {
    if (renderer == nullptr || fontSize <= 0) {
        return;
    }

    const float scale = scaleFor(fontSize);
    float cursor = x;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    for (char raw : text) {
        const unsigned char* glyph = font5x7::glyphFor(raw);
        if (glyph != nullptr) {
            for (int row = 0; row < font5x7::kHeight; ++row) {
                const unsigned char bits = glyph[row];
                int column = 0;
                while (column < font5x7::kCellWidth) {
                    if ((bits & (0x10 >> column)) == 0) {
                        ++column;
                        continue;
                    }

                    int start = column;
                    while (column < font5x7::kCellWidth && (bits & (0x10 >> column)) != 0) {
                        ++column;
                    }

                    const SDL_FRect pixel{cursor + start * scale,
                                          y + row * scale,
                                          (column - start) * scale,
                                          scale};
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
        cursor += font5x7::kAdvance * scale;
    }
}

void TextRenderer::drawCentered(SDL_Renderer* renderer,
                               const std::string& text,
                               float centerX,
                               float y,
                               int fontSize,
                               SDL_Color color) {
    const SDL_FRect size = measure(text, fontSize);
    draw(renderer, text, centerX - size.w / 2.0f, y, fontSize, color);
}

SDL_FRect TextRenderer::measure(const std::string& text, int fontSize) const {
    const float scale = scaleFor(fontSize);
    return SDL_FRect{0.0f,
                    0.0f,
                    static_cast<float>(text.size()) * font5x7::kAdvance * scale,
                    font5x7::kHeight * scale};
}

} // namespace puzzletecore