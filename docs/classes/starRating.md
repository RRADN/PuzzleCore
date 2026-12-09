# StarRating

`src/game/logic/starRating.hpp` / `starRating.cpp`

## Purpose

Map a move count and the level's optimal move floor to 1-3 stars
(RQF11/RQNF22).

## Rules

- 3 stars if `moves <= minMoves * 1.2`
- 2 stars if `moves <= minMoves * 1.5`
- 1 star otherwise

The implementation uses integers to avoid floating-point rounding:

- 3 stars if `moves * 10 <= minMoves * 12`
- 2 stars if `moves * 10 <= minMoves * 15`
- 1 star otherwise

If `minMoves <= 0`, it returns 1 (defensive; valid levels have a positive
floor). Negative moves are clamped to 0.

## Public API

```cpp
static int calculate(int moves, int minMoves);
```

## Usage

```cpp
const int stars = StarRating::calculate(session.moves(), session.level().minMoves());
```

## Design decisions

- Integer cross-multiplication keeps the boundaries exact and deterministic.
- The function is static and pure, so it is trivial to test at the boundaries.
- It does not mutate the session; `GameSession::toSave`/history use the result.

## Requirements

RQF11, RQNF22.
