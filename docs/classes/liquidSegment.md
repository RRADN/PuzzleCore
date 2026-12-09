# LiquidSegment

`src/game/logic/liquidSegment.hpp`

## Purpose

One unit of liquid. A `Bottle` is a `std::vector<LiquidSegment>` ordered from
the bottom (index 0) to the top (back). A segment is a single unit, not a run;
runs are computed on demand with `Bottle::topRun`.

## Invariants

- `Color` is `unsigned char` (0-255), used as a palette index.
- A segment has exactly one color and no capacity of its own.
- Segment order is meaningful and must be preserved: bottom first.
- `operator==` compares color only.

## Public API

```cpp
using Color = unsigned char;

struct LiquidSegment {
    Color color = 0;
    explicit LiquidSegment(Color color = 0);
    bool operator==(const LiquidSegment& other) const;
};
```

## Usage

```cpp
std::vector<LiquidSegment> stack;
stack.push_back(LiquidSegment{1}); // bottom
stack.push_back(LiquidSegment{1});
stack.push_back(LiquidSegment{2}); // top
```

`Bottle::push`/`pop` and `Board::pour` are the only places that change this
order in normal play.

## Design decisions

- One unit per segment keeps the model simple and makes undo/save exact.
- Runs are derived (`topRun`) instead of stored, so a pour that moves part of a
  run cannot leave stale run metadata.
- Colors are indices into the renderer palette, not RGB values; the palette
  lives in `BoardRenderer` and is easy to change.

## Requirements

RQF6, RQF9, RQF12, RQF13.
