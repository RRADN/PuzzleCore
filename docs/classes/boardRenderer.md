# BoardRenderer

`src/game/render/boardRenderer.hpp` / `boardRenderer.cpp`

## Purpose

Draw the bottle row: bottle bodies, liquid, selection/hover/target highlights,
and the transient pour animation. It also provides hit testing.

## Layout (1920x1080 design space)

- Bottle: 130 wide, 380 tall, top at y=400.
- Gap: 45; the row is centered; the inner liquid area is inset by 12 left/right
  and 38 top/52 bottom.
- Colors: a 12-entry palette (indices 0-11); unknown colors render gray.
- The board is laid out for `board.count()` bottles; the catalog levels use
  4-8 bottles.

## Invariants

- `layout(board)` must be called before `draw`/hit testing so `rects_` matches
  the board. `Game` calls it every playing frame before drawing.
- `hitTest(x, y)` returns the first bottle whose rect contains the point, or
  -1. It only works after `layout`.
- The board passed to `draw` is authoritative. When `PourAnimation` is active,
  the renderer draws a temporary display (source with the moved units removed,
  destination with them appended) but does not modify the board.
- `moved()` = `amount * progress`; the animation's before/after snapshots are
  taken by the caller when the pour is accepted.

## API

```cpp
void layout(const Board& board);
void draw(Render& render, const Board& board, const PourAnimation& animation,
          int selected, int hovered) const;
int hitTest(float x, float y) const;
const std::vector<SDL_FRect>& rects() const;
```

## Usage

```cpp
boardRenderer.layout(session.board());
boardRenderer.draw(renderer, session.board(), animation, selected, hover);
const int index = boardRenderer.hitTest(mouse.logicalX(), mouse.logicalY());
```

## Design decisions

- Fixed design-space layout keeps the 1920x1080 presentation simple and makes
  hit testing trivial; the renderer scales through the viewport/window.
- Animation is visual-only: `Game` updates the board synchronously, then starts
  the animation with before/after snapshots. This preserves undo/save correctness.
- Hover/selection/target are computed by `Game` (valid targets use
  `board.canPour(selected, i)`), not by the renderer.

## Requirements

RQF9, RQF12, RQF13; RQNF28 (SDL3 rendering).
