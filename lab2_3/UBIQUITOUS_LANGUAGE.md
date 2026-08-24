# Ubiquitous Language Glossary — Classic Snake Game

## Domain Terms Glossary

| Term | Definition | Aliases to Avoid |
|---|---|---|
| **Snake** | The player-controlled entity composed of sequential body segments (Point coordinates) moving in a specified direction on the grid. | worm, line, hero, player_char |
| **Body Segment** | A single coordinate cell occupied by the snake's body. | snake_part, node, block, tail_piece |
| **Food / Fruit** | A collectible item randomly spawned on an empty board cell that increments score and lengthens the snake when eaten. | apple, item, pickup, dot, prize |
| **Board** | The bounded 2D coordinate space (width x height) where snakes, food, and borders exist. | screen, map, arena, playfield |
| **Tick / Turn** | A single fixed-duration game loop step (e.g. 200ms) during which input is polled, snake position is updated, and rendering occurs. | frame, turn_step, update_step |
| **Direction** | The current orientation of snake movement (`UP`, `DOWN`, `LEFT`, `RIGHT`). | heading, vector, move_dir |
| **Collision** | An event where the snake's head coordinate overlaps with a wall border, its own body segment, or an opponent snake. | crash, hit, death_event, overlap |
| **Score** | The numeric counter tracking the number of food items collected by a player in the active session. | points, count, fruit_count |
| **High Score** | The maximum score recorded across all historical game sessions, persisted to disk. | max_score, record, best_score |
| **Multiplayer / Dual Mode** | A game mode featuring two snakes controlled simultaneously by P1 and P2 on the same board. | 2P, versus, co-op, dual_snake |

---

## Flagged Ambiguities

### 1. `Score` vs `High Score`
* **Issue**: The original implementation passed raw primitive integers `score` and `highScore` into general rendering methods, obscuring score domain logic.
* **Resolution**: Standardized `Score` as active session points per player and `High Score` as persistent historical record.

### 2. Overloaded `MoveResult` State (`DEAD`, `MOVED`, `ATE`)
* **Issue**: `MoveResult::DEAD` conflated self-collision, wall collision, and snake-to-snake collision into a single return enum.
* **Resolution**: Separated movement outcome (`MOVED`, `ATE`) from domain collision rules (`WallCollision`, `SelfCollision`, `OpponentCollision`).

### 3. Visual Representation vs Domain Model (`fruitChar` vs `food`)
* **Issue**: `food` stored the coordinate `Point`, while `fruitChar` stored the visual glyph (`@`, `*`, `$`, etc.), creating split state inside `Board`.
* **Resolution**: Consolidated food coordinate and display properties into a single domain concept of `Food`.
