#include "uiRenderer.hpp"

#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_scancode.h>

#include <algorithm>
#include <cmath>
#include <vector>

namespace puzzletecore {
namespace {

constexpr float kPi = 3.14159265358979323846f;

SDL_Vertex makeVertex(float x, float y, SDL_Color color) {
    SDL_Vertex vertex{};
    vertex.position.x = x;
    vertex.position.y = y;
    vertex.tex_coord.x = 0.0f;
    vertex.tex_coord.y = 0.0f;
    vertex.color.r = color.r / 255.0f;
    vertex.color.g = color.g / 255.0f;
    vertex.color.b = color.b / 255.0f;
    vertex.color.a = color.a / 255.0f;
    return vertex;
}

} // namespace

UIRenderer::UIRenderer(Render& render, TextRenderer& text, const Keys& keys, Mouse& mouse)
    : render_(render), text_(text), keys_(keys), mouse_(mouse) {}

bool UIRenderer::contains(const SDL_FRect& rect, float x, float y) const {
    return x >= rect.x && x <= rect.x + rect.w && y >= rect.y && y <= rect.y + rect.h;
}

bool UIRenderer::clicked(const SDL_FRect& rect, bool enabled) const {
    return enabled && mouse_.leftPressed() && contains(rect, mouse_.logicalX(), mouse_.logicalY());
}

SDL_FRect UIRenderer::measureText(const std::string& text, int fontSize) const {
    return text_.measure(text, fontSize);
}

SDL_Color UIRenderer::buttonFill(Style style, bool enabled, bool hovered) const {
    if (!enabled) {
        return SDL_Color{30, 34, 42, 255};
    }
    switch (style) {
    case Style::Primary:
        return hovered ? SDL_Color{55, 140, 205, 255} : SDL_Color{40, 110, 170, 255};
    case Style::Secondary:
        return hovered ? SDL_Color{60, 70, 92, 255} : SDL_Color{42, 50, 66, 255};
    case Style::Danger:
        return hovered ? SDL_Color{170, 65, 75, 255} : SDL_Color{140, 50, 60, 255};
    }
    return SDL_Color{42, 50, 66, 255};
}

SDL_Color UIRenderer::buttonBorder(Style style, bool enabled, bool hovered) const {
    if (!enabled) {
        return SDL_Color{50, 56, 68, 255};
    }
    switch (style) {
    case Style::Primary:
        return hovered ? SDL_Color{170, 225, 255, 255} : SDL_Color{90, 170, 230, 255};
    case Style::Secondary:
        return hovered ? SDL_Color{180, 200, 240, 255} : SDL_Color{80, 92, 116, 255};
    case Style::Danger:
        return hovered ? SDL_Color{255, 180, 180, 255} : SDL_Color{220, 120, 120, 255};
    }
    return SDL_Color{80, 92, 116, 255};
}

SDL_Color UIRenderer::buttonText(Style style, bool enabled) const {
    if (!enabled) {
        return SDL_Color{110, 118, 132, 255};
    }
    switch (style) {
    case Style::Primary:
        return SDL_Color{255, 255, 255, 255};
    case Style::Secondary:
        return SDL_Color{225, 232, 245, 255};
    case Style::Danger:
        return SDL_Color{255, 240, 240, 255};
    }
    return SDL_Color{225, 232, 245, 255};
}

void UIRenderer::drawButton(const SDL_FRect& rect,
                           const std::string& label,
                           bool enabled,
                           Style style) const {
    const bool hovered = enabled && contains(rect, mouse_.logicalX(), mouse_.logicalY()) &&
                         mouse_.leftDown();
    render_.fillRect(rect, buttonFill(style, enabled, hovered));
    render_.drawRectOutline(rect, buttonBorder(style, enabled, hovered), 2.0f);
    drawText(rect, label, 22, buttonText(style, enabled), HAlign::Center, VAlign::Middle);
}

void UIRenderer::drawPanel(const SDL_FRect& rect, SDL_Color fill, SDL_Color border, float thickness) const {
    render_.fillRect(rect, fill);
    render_.drawRectOutline(rect, border, thickness);
}

void UIRenderer::drawText(const SDL_FRect& area,
                         const std::string& text,
                         int fontSize,
                         SDL_Color color,
                         HAlign horizontal,
                         VAlign vertical) const {
    const SDL_FRect size = text_.measure(text, fontSize);
    float x = area.x;
    switch (horizontal) {
    case HAlign::Left:
        x = area.x;
        break;
    case HAlign::Center:
        x = area.x + (area.w - size.w) / 2.0f;
        break;
    case HAlign::Right:
        x = area.x + area.w - size.w;
        break;
    }

    float y = area.y;
    switch (vertical) {
    case VAlign::Top:
        y = area.y;
        break;
    case VAlign::Middle:
        y = area.y + (area.h - size.h) / 2.0f;
        break;
    case VAlign::Bottom:
        y = area.y + area.h - size.h;
        break;
    }

    text_.draw(render_.getRenderer(), text, x, y, fontSize, color);
}

void UIRenderer::drawTextInput(const SDL_FRect& rect,
                              const std::string& value,
                              bool focused,
                              int fontSize,
                              SDL_Color color,
                              SDL_Color border) const {
    render_.fillRect(rect, SDL_Color{18, 23, 34, 255});
    render_.drawRectOutline(rect, focused ? SDL_Color{120, 200, 255, 255} : border,
                            focused ? 2.0f : 1.0f);

    const SDL_FRect textArea{rect.x + 16.0f, rect.y, rect.w - 32.0f, rect.h};
    drawText(textArea, value, fontSize, color, HAlign::Left, VAlign::Middle);

    if (focused) {
        const SDL_FRect size = text_.measure(value, fontSize);
        float caretX = rect.x + 16.0f + size.w + 8.0f;
        if (value.empty()) {
            caretX = rect.x + 16.0f;
        }
        render_.fillRect(SDL_FRect{caretX,
                                  rect.y + (rect.h - fontSize * 0.8f) / 2.0f,
                                  3.0f,
                                  fontSize * 0.8f},
                         SDL_Color{255, 255, 255, 220});
    }
}

void UIRenderer::handleTextInput(std::string& value, bool focused) const {
    if (!focused) {
        return;
    }

    const bool shift = (SDL_GetModState() & SDL_KMOD_SHIFT) != 0;

    for (int code = SDL_SCANCODE_A; code <= SDL_SCANCODE_Z; ++code) {
        if (!keys_.isKeyPressed(static_cast<SDL_Scancode>(code))) {
            continue;
        }
        if (value.size() >= 20) {
            return;
        }
        const char letter = static_cast<char>('a' + (code - SDL_SCANCODE_A));
        value.push_back(shift ? static_cast<char>(letter - 'a' + 'A') : letter);
    }

    for (int code = SDL_SCANCODE_0; code <= SDL_SCANCODE_9; ++code) {
        if (!keys_.isKeyPressed(static_cast<SDL_Scancode>(code))) {
            continue;
        }
        if (value.size() >= 20) {
            return;
        }
        value.push_back(static_cast<char>('0' + (code - SDL_SCANCODE_0)));
    }

    if (keys_.isKeyPressed(SDL_SCANCODE_BACKSPACE) && !value.empty()) {
        value.pop_back();
    }
}

void UIRenderer::drawStars(const SDL_FRect& area, int count, SDL_Color filled, SDL_Color empty) const {
    if (count < 0) {
        count = 0;
    }
    if (count > 3) {
        count = 3;
    }

    const float radius = std::min(area.w / 9.0f, area.h / 2.0f);
    if (radius <= 0.0f) {
        return;
    }

    const float spacing = area.w / 3.0f;
    for (int i = 0; i < 3; ++i) {
        const float centerX = area.x + spacing * (i + 0.5f);
        const float centerY = area.y + area.h / 2.0f;
        if (i < count) {
            fillCircle(centerX, centerY, radius, filled);
        } else {
            outlineCircle(centerX, centerY, radius, 2.0f, empty);
        }
    }
}

void UIRenderer::dim(float alpha) const {
    render_.fillRect(SDL_FRect{0.0f, 0.0f, 1920.0f, 1080.0f},
                     SDL_Color{0, 0, 0, static_cast<Uint8>(std::max(0.0f, std::min(1.0f, alpha)) * 255.0f)});
}

void UIRenderer::fillCircle(float centerX, float centerY, float radius, SDL_Color color) const {
    constexpr int segments = 24;
    std::vector<SDL_Vertex> vertices;
    std::vector<int> indices;
    vertices.reserve(1 + segments + 1);
    indices.reserve(segments * 3);

    vertices.push_back(makeVertex(centerX, centerY, color));
    for (int i = 0; i <= segments; ++i) {
        const float angle = kPi * 2.0f * i / segments;
        vertices.push_back(makeVertex(centerX + std::cos(angle) * radius,
                                     centerY + std::sin(angle) * radius,
                                     color));
    }
    for (int i = 0; i < segments; ++i) {
        indices.push_back(0);
        indices.push_back(1 + i);
        indices.push_back(2 + i);
    }

    SDL_RenderGeometry(render_.getRenderer(), nullptr, vertices.data(),
                       static_cast<int>(vertices.size()), indices.data(),
                       static_cast<int>(indices.size()));
}

void UIRenderer::outlineCircle(float centerX, float centerY, float radius, float thickness,
                              SDL_Color color) const {
    const float innerRadius = std::max(1.0f, radius - thickness);
    constexpr int segments = 32;
    std::vector<SDL_Vertex> vertices;
    std::vector<int> indices;
    vertices.reserve((segments + 1) * 2);
    indices.reserve(segments * 6);

    for (int i = 0; i <= segments; ++i) {
        const float angle = kPi * 2.0f * i / segments;
        const float cosine = std::cos(angle);
        const float sine = std::sin(angle);
        vertices.push_back(makeVertex(centerX + cosine * radius, centerY + sine * radius, color));
        vertices.push_back(makeVertex(centerX + cosine * innerRadius,
                                     centerY + sine * innerRadius,
                                     color));
    }

    for (int i = 0; i < segments; ++i) {
        const int a = 2 * i;
        const int b = 2 * i + 1;
        const int c = 2 * (i + 1);
        const int d = 2 * (i + 1) + 1;
        indices.insert(indices.end(), {a, b, c, b, d, c});
    }

    SDL_RenderGeometry(render_.getRenderer(), nullptr, vertices.data(),
                       static_cast<int>(vertices.size()), indices.data(),
                       static_cast<int>(indices.size()));
}

} // namespace puzzletecore