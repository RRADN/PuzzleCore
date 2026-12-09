# TextRenderer

`src/game/render/textRenderer.hpp` / `textRenderer.cpp` plus `font5x7.hpp`

## Purpose

Measure and draw text in the 1920x1080 logical space. It uses a built-in 5x7
bitmap font, so the game has no external font file and no SDL_ttf dependency
(SDL3_ttf is not installed in the build environment).

## Glyphs

- ASCII 32-126; lowercase letters are mapped to uppercase.
- Missing/unknown glyphs render as `?`.
- Each glyph is 5x7 pixels with a 6-pixel advance (5 + 1 spacing).
- `fontSize` is the rendered text height; the scale is `fontSize / 7.0f`.
  Text is drawn with horizontal pixel runs, so the fill-call count stays low.

## API

```cpp
class TextRenderer {
public:
    TextRenderer() = default;

    void draw(SDL_Renderer* renderer, const std::string& text,
              float x, float y, int fontSize, SDL_Color color);
    void drawCentered(SDL_Renderer* renderer, const std::string& text,
                     float centerX, float y, int fontSize, SDL_Color color);
    SDL_FRect measure(const std::string& text, int fontSize) const;
    void clearCache();  // no-op: nothing is cached
};
```

`draw` treats (x, y) as the top-left of the text bounding box. `measure`
returns exactly `text.size() * 6 * scale` wide and `7 * scale` high, which
equals `fontSize` high. `drawCentered` centers horizontally on `centerX`.

## Invariants

- `fontSize > 0`; otherwise `draw` returns without drawing.
- `measure` and `draw` use the same advance/height formulas, so alignment is
  consistent.
- Text is drawn with opaque pixels; the caller sets the color. Blending is
  disabled for the glyph pixels.
- ASCII-only: multi-byte UTF-8 is not supported (each byte would map to a
  glyph). The UI strings are ASCII; the profile validator rejects non-ASCII.

## Usage

```cpp
UIRenderer ui(renderer, text, keys, mouse);
ui.drawText(area, "LEVEL 1", 34, color, UIRenderer::HAlign::Center,
            UIRenderer::VAlign::Middle);
```

`UIRenderer` is the preferred wrapper; it uses `measure` for alignment and
calls `draw` with the resolved position.

## Design decisions

- Built-in font vs SDL_ttf: removes a hard dependency and a runtime font path,
  and keeps the build working on minimal systems. The tradeoff is a limited
  glyph set and blocky visuals, acceptable for this UI.
- No texture cache: text is small and redrawn each frame; a cache would add
  lifetime/renderer ownership complexity.
- `clearCache` is a no-op kept for interface stability.

## Requirements

RQNF28 (SDL3 rendering); text is part of the RQF1/RQF12 UI.
