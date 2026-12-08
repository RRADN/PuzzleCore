#include "boardRenderer.hpp"

#include "../logic/board.hpp"
#include "platform/rendering/renderManager.hpp"
#include "pourAnimation.hpp"

#include <algorithm>
#include <vector>

namespace puzzletecore {
namespace {

constexpr int kScreenWidth = 1920;
constexpr int kBottleWidth = 130;
constexpr int kBottleHeight = 380;
constexpr int kGap = 45;
constexpr int kTop = 400;

SDL_Color paletteColor(Color color) {
    static const SDL_Color colors[] = {
        {235, 90, 90, 255},   // red
        {90, 150, 240, 255},  // blue
        {100, 210, 130, 255}, // green
        {240, 210, 90, 255},  // yellow
        {190, 130, 240, 255}, // purple
        {245, 160, 90, 255},  // orange
        {90, 220, 220, 255},  // cyan
        {240, 130, 200, 255}, // pink
        {180, 230, 110, 255}, // lime
        {200, 150, 100, 255}, // brown
        {140, 200, 250, 255}, // light blue
        {230, 140, 140, 255}  // salmon
    };
    if (color < 12) {
        return colors[color];
    }
    return SDL_Color{200, 200, 200, 255};
}

void drawBottle(Render& render,
                const SDL_FRect& rect,
                int capacity,
                const std::vector<LiquidSegment>& segments,
                bool selected,
                bool hovered,
                bool target) {
    const SDL_FRect inner{rect.x + 12.0f, rect.y + 38.0f, rect.w - 24.0f, rect.h - 52.0f};

    render.fillRect(rect, SDL_Color{24, 30, 44, 255});

    const SDL_Color border = selected ? SDL_Color{255, 200, 90, 255}
                        : hovered ? SDL_Color{120, 200, 255, 255}
                        : target ? SDL_Color{110, 230, 160, 255}
                        : SDL_Color{70, 85, 110, 255};
    const float thickness = selected ? 4.0f : 2.0f;
    render.drawRectOutline(rect, border, thickness);

    render.fillRect(inner, SDL_Color{18, 23, 34, 255});

    if (capacity <= 0) {
        return;
    }

    const float segmentHeight = inner.h / static_cast<float>(capacity);
    for (std::size_t i = 0; i < segments.size(); ++i) {
        const float y = inner.y + inner.h - static_cast<float>(i + 1) * segmentHeight;
        render.fillRect(SDL_FRect{inner.x, y, inner.w, segmentHeight + 0.5f},
                        paletteColor(segments[i].color));
    }

    if (!segments.empty()) {
        const float topY = inner.y + inner.h -
                           static_cast<float>(segments.size()) * segmentHeight;
        render.fillRect(SDL_FRect{inner.x, topY, inner.w, 2.0f},
                        SDL_Color{255, 255, 255, 40});
    }
}

} // namespace

void BoardRenderer::layout(const Board& board) {
    const int count = board.count();
    const int total = count * kBottleWidth + (count - 1) * kGap;
    const int startX = (kScreenWidth - total) / 2;

    rects_.clear();
    for (int i = 0; i < count; ++i) {
        rects_.push_back(SDL_FRect{
            static_cast<float>(startX + i * (kBottleWidth + kGap)),
            static_cast<float>(kTop),
            static_cast<float>(kBottleWidth),
            static_cast<float>(kBottleHeight)
        });
    }
}

void BoardRenderer::draw(Render& render,
                         const Board& board,
                         const PourAnimation& animation,
                         int selected,
                         int hovered) const {
    const int count = board.count();
    std::vector<std::vector<LiquidSegment>> display;
    display.reserve(static_cast<std::size_t>(count));

    for (int i = 0; i < count; ++i) {
        display.push_back(board.at(i).segments());
    }

    if (animation.active()) {
        const int moved = animation.moved();
        const std::vector<LiquidSegment>& sourceBefore = animation.sourceBefore().segments();
        const std::vector<LiquidSegment>& destinationBefore = animation.destinationBefore().segments();

        const int sourceKeep = std::max(0, static_cast<int>(sourceBefore.size()) - moved);
        display[static_cast<std::size_t>(animation.from())] =
            std::vector<LiquidSegment>(sourceBefore.begin(), sourceBefore.begin() + sourceKeep);

        auto destinationDisplay = std::vector<LiquidSegment>(destinationBefore.begin(),
                                                           destinationBefore.end());
        for (int i = 0; i < moved; ++i) {
            destinationDisplay.push_back(LiquidSegment{animation.color()});
        }
        display[static_cast<std::size_t>(animation.to())] = std::move(destinationDisplay);
    }

    for (int i = 0; i < count; ++i) {
        drawBottle(render,
                   rects_[static_cast<std::size_t>(i)],
                   board.at(i).capacity(),
                   display[static_cast<std::size_t>(i)],
                   i == selected,
                   i == hovered,
                   selected >= 0 && i != selected && board.canPour(selected, i));
    }
}

int BoardRenderer::hitTest(float x, float y) const {
    for (std::size_t i = 0; i < rects_.size(); ++i) {
        const SDL_FRect& rect = rects_[i];
        if (x >= rect.x && x <= rect.x + rect.w && y >= rect.y && y <= rect.y + rect.h) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

const std::vector<SDL_FRect>& BoardRenderer::rects() const {
    return rects_;
}

} // namespace puzzletecore