#pragma once

#include <SDL3/SDL_render.h>

#include <string>
#include <vector>

#include "textRenderer.hpp"
#include "logic/input/keysManager.hpp"
#include "logic/input/mouse.hpp"
#include "platform/rendering/renderManager.hpp"

namespace puzzletecore {

// Immediate-mode widgets for the game screens: buttons, panels, text with
// alignment, text fields and star ratings. Click handling is separated from
// drawing so the game can react to input in its update phase.
class UIRenderer {
public:
    enum class Style { Primary, Secondary, Danger };
    enum class HAlign { Left, Center, Right };
    enum class VAlign { Top, Middle, Bottom };

    UIRenderer(Render& render, TextRenderer& text, const Keys& keys, Mouse& mouse);

    bool clicked(const SDL_FRect& rect, bool enabled = true) const;
    SDL_FRect measureText(const std::string& text, int fontSize) const;

    void drawButton(const SDL_FRect& rect,
                    const std::string& label,
                    bool enabled = true,
                    Style style = Style::Primary) const;

    void drawPanel(const SDL_FRect& rect,
                   SDL_Color fill,
                   SDL_Color border,
                   float thickness = 2.0f) const;

    void drawText(const SDL_FRect& area,
                  const std::string& text,
                  int fontSize,
                  SDL_Color color,
                  HAlign horizontal = HAlign::Center,
                  VAlign vertical = VAlign::Middle) const;

    void drawTextInput(const SDL_FRect& rect,
                       const std::string& value,
                       bool focused,
                       int fontSize,
                       SDL_Color color,
                       SDL_Color border) const;

    // Edits `value` while the field is focused. Only ASCII letters, digits
    // and backspace are accepted, which matches the username rules.
    void handleTextInput(std::string& value, bool focused) const;

    void drawStars(const SDL_FRect& area, int count, SDL_Color filled, SDL_Color empty) const;

    void dim(float alpha) const;

private:
    bool contains(const SDL_FRect& rect, float x, float y) const;
    SDL_Color buttonFill(Style style, bool enabled, bool hovered) const;
    SDL_Color buttonBorder(Style style, bool enabled, bool hovered) const;
    SDL_Color buttonText(Style style, bool enabled) const;

    void fillCircle(float centerX, float centerY, float radius, SDL_Color color) const;
    void outlineCircle(float centerX, float centerY, float radius, float thickness, SDL_Color color) const;

    Render& render_;
    TextRenderer& text_;
    const Keys& keys_;
    Mouse& mouse_;
};

} // namespace puzzletecore