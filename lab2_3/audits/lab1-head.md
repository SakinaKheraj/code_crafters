# Code Smell Audit — `lab1-head` Commit (`990fe3c`)

Audit conducted using the catalog in `gameLogic.h:25` and calibrated using `review-accuracy-calibration` (C1–C4 confidence scoring).

## Executive Summary

The `lab1-head` branch (`990fe3c`) added Player 2 controls and multiplayer rules to the baseline repository without performing prior structural refactoring. As a result, adding the second snake multiplied existing duplication, increased parameter list sizes, and exacerbated Primitive Obsession and Shotgun Surgery risks in `gameLogic.h:25`.

---

## Detailed Smell Findings

### 1. Bloaters

#### **Duplicate Code** (`gameLogic.h:540`)
- **Location**: [`gameLogic.h:540-580`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L540-L580)
- **Confidence**: C4 — Certain
- **Description**: `SnakeGameLogic::update()` contains duplicated blocks of movement, collision check, and food consumption logic for `snake1` and `snake2` rather than iterating through a snake collection.
- **Primary Fix**: `refactor-composing-methods` (Extract Method and iterate over snake collection in `gameLogic.h:540`).

#### **Long Parameter List** (`gameLogic.h:470`)
- **Location**: [`gameLogic.h:470-475`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L470-L475)
- **Confidence**: C4 — Certain
- **Description**: `StatePublisher::publish()` parameter count expanded to 9 distinct parameters (`board`, `snake1`, `snake2`, `foodManager`, `score1`, `score2`, `gameOver`, `losingPlayer`, `foodExists`) to pass discrete snake states.
- **Primary Fix**: `refactor-simplifying-method-calls` (Introduce Parameter Object in `gameLogic.h:470`).

#### **Primitive Obsession** (`gameLogic.h:25`)
- **Location**: [`gameLogic.h:25-36`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L25-L36)
- **Confidence**: C4 — Certain
- **Description**: `GameState` duplicated scalar fields for player 2 (`snake1`, `snake2`, `score1`, `score2`, `snakeLength1`, `snakeLength2`) rather than storing a vector of snake states.
- **Primary Fix**: `refactor-organizing-data` (Replace individual snake fields with `vector<PlayerState>` in `gameLogic.h:25`).

#### **Long Method** (`main.cpp:568`)
- **Location**: [`main.cpp:568-638`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L568-L638)
- **Confidence**: C3 — High
- **Description**: `GameSession::run()` remains 71 lines managing overall game lifecycle and loop execution.
- **Primary Fix**: `refactor-composing-methods` (Extract Method in `main.cpp:568`).

---

### 2. OO Abusers & Couplers

#### **Duplicate Code** (`main.cpp:383`)
- **Location**: [`main.cpp:383-420`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L383-L420)
- **Confidence**: C4 — Certain
- **Description**: `GameRenderer::updateGameBoard()` repeats head and body character checks independently for Player 1 and Player 2.
- **Primary Fix**: `refactor-composing-methods` (Loop over player states in `main.cpp:383`).

#### **Switch Statement** (`main.cpp:383`)
- **Location**: [`main.cpp:383-404`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L383-L404)
- **Confidence**: C4 — Certain
- **Description**: `GameRenderer::updateGameBoard()` uses conditional branch code over integer cell types (`case 0`, `case 1`, `case 2`, `case 3`, `case 4`).
- **Primary Fix**: `refactor-simplifying-conditionals` (Replace with lookup table in `main.cpp:383`).

---

### 3. Dispensables

#### **Dead Code** (`main.cpp:31`)
- **Location**: [`main.cpp:31-32`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L31-L32)
- **Confidence**: C4 — Certain
- **Description**: `EventType::FOOD_EATEN` and `EventType::SNAKE_GREW` remain unused in `main.cpp`.
- **Primary Fix**: `refactor-composing-methods` (Remove dead enum values in `main.cpp:31`).
