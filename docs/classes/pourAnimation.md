# PourAnimation

`src/game/render/pourAnimation.hpp` / `pourAnimation.cpp`

## Purpose

Visual state for one pour. It stores snapshots of the source and destination
before the transfer and advances a progress value; the renderer interpolates
the liquid between the bottles. It never mutates the board.

## Invariants

- The authoritative board is updated synchronously by `GameSession::pour` before
  `start` is called. The animation only affects drawing.
- `start` snapshots the source/destination as they were before the pour and
  records the color/amount. `duration` defaults to 0.18s and is positive.
- `update(dt)` advances elapsed time and becomes inactive at the duration.
  `progress()` is 1.0 when inactive.
- `moved()` = `amount * progress` (integer truncation), used to know how many
  units to draw on each side.
- `reset()` clears the animation (used on completion, restart, menu/escape,
  and when a new pour starts).

## API

```cpp
void start(int from, int to, int amount, Color color,
           const Bottle& sourceBefore, const Bottle& destinationBefore,
           float duration = 0.18f);
void update(float deltaTime);
void reset();

bool active() const;
float progress() const;
int from() const;
int to() const;
int amount() const;
int moved() const;
Color color() const;
const Bottle& sourceBefore() const;
const Bottle& destinationBefore() const;
```

## Usage

```cpp
if (session.pour(from, to)) {
    const int amount = session.pourAmount(from, to); // before the pour, or captured earlier
    animation.start(from, to, amount, color, sourceBefore, destinationBefore);
}
// each frame:
animation.update(deltaTime);
```

`Game` captures the before/after bottles before calling `pour` and passes the
amount from the query. The renderer uses the snapshots to draw the partial
state.

## Design decisions

- Before/after snapshots rather than per-frame interpolation of the logical
  board: simple, exact, and compatible with undo/save.
- The animation is view-only and can be reset instantly when the player wins,
  restarts, or leaves the screen, so the overlay is interactive immediately.
- `moved()` uses the progress at the current frame; the renderer clamps to the
  amount.

## Requirements

RQF9, RQF13; RQNF28.
