# Ubiquitous Language

## Game Entities & Elements

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Snake** | An active player-controlled reptile segment sequence moving across the grid | Worm, player avatar | `Snake` — `gameLogic.h:166` |
| **Fruit** | A collectible item on the grid that increases score and length when eaten | Food, dot, star, bait | `FOOD` — `gameLogic.h:68` ⚠ |
| **Board** | The bounded grid arena containing cells, snakes, walls, and fruit | Grid, map, playfield | `Board` — `gameLogic.h:83` |
| **Wall** | An impassable boundary cell that triggers game over upon collision | Border, edge, obstacle | `WALL` — `gameLogic.h:69` |

## Gameplay & Lifecycle

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Tick** | A single atomic time interval during which state update and movement occur | Frame, update step, turn | `updateDelay` — `main.cpp:85` ⚠ |
| **Score** | Cumulative numerical points earned by a snake eating fruit | Points, tally | `score` — `gameLogic.h:29` |
| **Collision** | An event where a snake head strikes a wall, self-segment, or another snake | Crash, hit, impact | `CollisionDetector` — `gameLogic.h:316` |
| **High Score** | The maximum score achieved across all past game sessions saved locally | Record, top score | `highScore` — `main.cpp:109` |

## Relationships

- A **Board** contains one or more **Snakes**, zero or more **Walls**, and at most one active **Fruit**
- A **Snake** consists of an ordered sequence of body segments led by a head
- Consuming a **Fruit** increases a **Snake** length and increases the **Score**
- A **Collision** immediately terminates a **Snake** movement and ends the session

## Example dialogue

> **Dev:** "When a **Snake** moves onto a cell containing a **Fruit**, do we spawn the next **Fruit** instantly during the same **Tick**?"  
> **Domain expert:** "Yes, as soon as the **Fruit** is eaten, the score increases and a new **Fruit** is placed on a random empty cell before the next **Tick**."  
> **Dev:** "What happens if a **Snake** head hits a **Wall** and another snake's body on the exact same **Tick**?"  
> **Domain expert:** "Any **Collision** triggers game over immediately regardless of which obstacle was struck first."  

## Flagged ambiguities

- "food" vs **Fruit**: The domain standard for Snake games is "Fruit" (or "Apple"), whereas the code exclusively calls the collectible `FOOD` (`CellType::FOOD` and `FoodManager`).
- "score" ambiguity: In single-player context, "Score" refers to the solo game tally; in multiplayer context, each **Snake** tracks an individual **Score**.

## Code drift

| Canonical term | Called in code | Location | Note |
| --- | --- | --- | --- |
| **Fruit** | `FOOD` / `FoodManager` | `gameLogic.h:68`, `gameLogic.h:259` | Code names collectibles "Food"; domain terminology standard is Fruit |
| **Tick** | `update()` / `updateDelay` | `gameLogic.h:555`, `main.cpp:85` | Domain concept of a tick is implemented as thread delay and frame update |
| **Multiplayer Snake Count** | *(absent)* | `gameLogic.h:25`, `gameLogic.h:503` | Hardcoded single `Snake` member in `SnakeGameLogic`; domain allows multiple snakes |
