# Bottle

`src/game/logic/bottle.hpp` / `bottle.cpp`

## Purpose

A fixed-capacity stack of liquid segments. It models the physical bottle:
capacity, contents, top color, top run and how much of that run can move into
another bottle.

## Invariants

- `size() <= capacity()`; `push` fails when full or when capacity is zero.
- The stack is ordered bottom -> top. The top is the back of the vector.
- `pourAmount` moves only the contiguous run of equal colors at the top.
- The destination must be empty or have the same top color; otherwise the
  amount is 0.
- A full destination (or an empty source) yields 0.
- `pop` on an empty bottle returns `std::nullopt` and does nothing.
- `isMonochrome` is true for empty bottles and bottles with one color.

## Public API

```cpp
explicit Bottle(int capacity);
Bottle(std::vector<Color> colorsBottomToTop, int capacity);

int capacity() const;
int size() const;
bool isEmpty() const;
bool isFull() const;
bool canHold(Color color) const;          // space only; does not check color
std::optional<Color> topColor() const;
int topRun() const;
int pourAmount(const Bottle& destination) const;
bool canPourInto(const Bottle& destination, int& amountOut) const;
bool push(Color color);
bool push(const LiquidSegment& segment);
std::optional<Color> pop();
void clear();
bool isMonochrome() const;
const std::vector<LiquidSegment>& segments() const;
bool operator==(const Bottle& other) const;
```

Note: `canHold` checks remaining space only. Color compatibility is enforced by
`pourAmount`/`canPourInto`; callers must use those for a legal pour.

## Usage

```cpp
Bottle source({0, 0, 1, 1}, 4);
Bottle empty(4);
int amount = 0;
if (source.canPourInto(empty, amount)) {
    // amount is the number of top segments that would move
}
```

`Board::pour` is the mutating entry point; `Bottle` itself has no move method,
which keeps the source/destination snapshot logic in one place.

## Design decisions

- Runs are computed from the vector instead of stored, so partial pours and
  undo remain consistent.
- `pourAmount` is a query with no side effects; the animation and the board can
  share it.
- `canPourInto` writes the amount out and returns `amount > 0`. A full bottle
  with the same color correctly reports 0.

## Requirements

RQF6, RQF9, RQF12, RQF15, RQF21.
