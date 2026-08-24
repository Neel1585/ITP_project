# Code Smell Audit — `lab1-head` Commit (`f583e39`)

- `Primitive Obsession` at `snake_game.cpp:22`: Raw `char` constants (`DIR_UP`, `DIR_DOWN`, `DIR_LEFT`, `DIR_RIGHT`) persist from main commit. [Confidence: C4]
- `Large Class` / `God Class` at `snake_game.cpp:262`: `Board` expanded from 146 lines to nearly 500 lines to manage dual snake instances (`snake1`, `snake2`), multi-player scores (`score1`, `score2`), and complex game over winner state (`loser`). [Confidence: C4]
- `Long Method` at `snake_game.cpp:525`: `Board::update()` expanded into an 86-line monolithic method managing dual snake moves, double wall boundary checks, snake-to-snake head-on collision, and cross-body collision checks. [Confidence: C4]
- `Long Method` / `Duplicate Code` at `snake_game.cpp:613`: `Board::getInput()` contains nested platform-specific escape sequence parsing (`\033[A`, `\033[B`, etc.) for Player 1 arrow keys and Player 2 WASD keys in a single 88-line function. [Confidence: C4]
- `Shotgun Surgery` at `snake_game.cpp:292`: Adding Player 2 required modifying 10 different methods across `Board` (constructor, destructor, score display, border drawing, food collision, move update, input parsing, game over screen). [Confidence: C4]
- `Duplicate Code` at `snake_game.cpp:536`: Wall boundary check duplicated for `head1` and `head2` instead of extracting a helper function `checkWallCollision(Point head)`. [Confidence: C3]
