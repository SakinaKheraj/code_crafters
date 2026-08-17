# Code Smell Audit — `main` Commit (`8a9aa60`)

Audit conducted using the `detect-code-smells` catalog and calibrated using `review-accuracy-calibration` (C1–C4 confidence scoring).

## Executive Summary

The `main` branch codebase consists of a C++ terminal Snake game (`gameLogic.h` and `main.cpp`). While the architecture uses clean separation between domain logic (`SnakeGameLogic`), rendering (`GameRenderer`), input (`InputHandler`), and thread-safe publishing (`StatePublisher`), it contains several structural code smells — most notably hardcoded single-snake structures (Primitive Obsession / Shotgun Surgery risk) and excessive control flow switches.

---

## Detailed Smell Findings

### 1. Bloaters

#### **Primitive Obsession / Hardcoded Snake Count**
- **Location**: [`gameLogic.h:25-35`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L25-L35), [`gameLogic.h:503-506`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L503-L506)
- **Confidence**: C4 — Certain
- **Description**: `GameState` and `SnakeGameLogic` store a single `Snake snake;` instance and single `int snakeLength;` scalar rather than a snake collection. Supporting additional players requires changing types, method signatures, data snapshot structs, and rendering loops across multiple files.
- **Primary Fix**: `refactor-organizing-data` (Replace scalar fields with a collection `vector<Snake>`).

#### **Long Method**
- **Location**: [`main.cpp:568-638`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L568-L638)
- **Confidence**: C3 — High
- **Description**: `GameSession::run()` is 71 lines long and manages initialization, start-screen input loop, steady clock timing, update ticks, event notifications, rendering updates, and game-over replay selection.
- **Primary Fix**: `refactor-composing-methods` (Extract Method for start screen and input polling).

#### **Long Method**
- **Location**: [`main.cpp:461-522`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L461-L522)
- **Confidence**: C3 — High
- **Description**: `InputHandler::pollInput()` is 62 lines and contains platform-specific `#ifdef` branches, ANSI escape sequence parsing, and key-to-direction mapping.
- **Primary Fix**: `refactor-composing-methods` (Extract key translation functions).

---

### 2. Change Preventers

#### **Shotgun Surgery Risk**
- **Location**: [`gameLogic.h:463`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L463), [`main.cpp:388`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L388)
- **Confidence**: C4 — Certain
- **Description**: Adding a snake or altering player state requires simultaneous edits to `GameState`, `StatePublisher::publish`, `SnakeGameLogic::initializeBoard`, and `GameRenderer::updateGameBoard`.
- **Primary Fix**: `refactor-moving-features` (Encapsulate snake state container).

---

### 3. Object-Orientation Abusers

#### **Switch Statements**
- **Location**: [`main.cpp:383-404`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L383-L404)
- **Confidence**: C4 — Certain
- **Description**: `GameRenderer::updateGameBoard()` uses a switch statement over raw cell type integers (`case 0`, `case 1`, `case 2`, `case 3`) rather than using domain abstractions or enums.
- **Primary Fix**: `refactor-simplifying-conditionals` (Replace conditional with lookup table or cell rendering method).

#### **Switch Statements**
- **Location**: [`gameLogic.h:192-198`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L192-L198)
- **Confidence**: C3 — High
- **Description**: `Snake::initialize()` uses a switch statement on `Direction` enum to set initial segment offsets.
- **Primary Fix**: `refactor-simplifying-conditionals` (Replace with direction vector lookup table).

---

### 4. Dispensables

#### **Dead Code**
- **Location**: [`main.cpp:31-32`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L31-L32)
- **Confidence**: C4 — Certain
- **Description**: `EventType::FOOD_EATEN` and `EventType::SNAKE_GREW` are declared in `EventType` enum but are never emitted by `EventManager` or handled by any `EventListener`.
- **Primary Fix**: `refactor-composing-methods` (Remove unused enum members).

#### **Data Class**
- **Location**: [`gameLogic.h:25-35`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/gameLogic.h#L25-L35)
- **Confidence**: C3 — High
- **Description**: `GameState` contains public fields (`board`, `rows`, `cols`, `score`, `gameOver`, `food`, `snake`, `snakeLength`) with zero methods or behavioral logic.
- **Primary Fix**: `refactor-organizing-data` (Acceptable as a passive DTO snapshot, but can encapsulate helper queries).

---

### 5. Couplers

#### **Feature Envy**
- **Location**: [`main.cpp:388-390`](file:///c:/Users/khera/OneDrive/Desktop/code_crafters/main.cpp#L388-L390)
- **Confidence**: C3 — High
- **Description**: `GameRenderer::updateGameBoard()` directly accesses internal properties of `state->snake.front()` to inspect head position rather than querying snake segment roles via helper methods.
- **Primary Fix**: `refactor-moving-features` (Move head position query logic into `Snake` / `GameState`).
