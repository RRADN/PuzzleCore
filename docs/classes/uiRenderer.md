# UIRenderer

`src/game/render/uiRenderer.hpp` / `uiRenderer.cpp`

## Purpose

Immediate-mode widgets for the game screens: buttons, panels, aligned text,
text fields with caret, star ratings, and a full-screen dim. It separates
drawing from click detection so `Game` can react to input in its update phase.

## API

```cpp
UIRenderer(Render& render, TextRenderer& text, const Keys& keys, Mouse& mouse);

bool clicked(const SDL_FRect& rect, bool enabled = true) const;
SDL_FRect measureText(const std::string& text, int fontSize) const;

void drawButton(const SDL_FRect& rect, const std::string& label,
                bool enabled = true, Style style = Style::Primary) const;
void drawPanel(const SDL_FRect& rect, SDL_Color fill, SDL_Color border,
              float thickness = 2.0f) const;
void drawText(const SDL_FRect& area, const std::string& text, int fontSize,
              SDL_Color color, HAlign horizontal = HAlign::Center,
              VAlign vertical = VAlign::Middle) const;
void drawTextInput(const SDL_FRect& rect, const std::string& value, bool focused,
                  int fontSize, SDL_Color color, SDL_Color border) const;
void handleTextInput(std::string& value, bool focused) const;
void drawStars(const SDL_FRect& area, int count, SDL_Color filled,
               SDL_Color empty) const;
void dim(float alpha) const;
```

`clicked` is true only on the left-press edge while the pointer is inside the
rect and `enabled` is true. The game must call it once per button per frame;
it is an edge detector, not a held-button state.

`drawText` measures the text and aligns it inside `area` according to the
hints. `drawTextInput` draws the value, caret and focused border;
`handleTextInput` appends ASCII letters/digits while focused (Shift gives
uppercase), honors the 20-character profile limit, and handles Backspace.
It reads the key state directly (not `Keys` edges), so call it once per frame
for the focused field.

`drawStars` draws up to 3 circles; `count` is clamped to 0..3.

## Invariants

- Coordinates/colors are in the 1920x1080 logical space.
- Click detection requires `Mouse::update`/the game's logical-position update
  to have run for the current frame.
- Text input accepts only the characters allowed by `ProfileStore` (ASCII
  letters/digits); no spaces or punctuation.
- `dim` uses the requested alpha clamped to 0..1 over the full viewport.

## Design decisions

- Widgets are stateless; the game owns all values and screens. This keeps the
  UI testable and avoids hidden focus/state.
- Drawing and click detection are separate methods so the update phase can
  decide what a click means (select, pour, navigate, cancel).
- Circles are tessellated with 24 segments; text uses the built-in bitmap font.

## Requirements

RQF1, RQF12, RQF13; RQNF28.
