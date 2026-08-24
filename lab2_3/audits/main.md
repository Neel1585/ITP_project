# Code Smell Audit — `main` Commit (`9f3e214`)

- `Primitive Obsession` at `snake_game.cpp:22`: Raw `char` constants (`DIR_UP`, `DIR_DOWN`, `DIR_LEFT`, `DIR_RIGHT`) and `direction` variable are used to control direction instead of a strongly typed `enum class Direction`. [Confidence: C4]
- `Large Class` / `God Class` at `snake_game.cpp:140`: `Board` class violates Single Responsibility Principle (SRP) by handling console rendering, food generation, score state, file I/O (`loadHighScore`/`saveHighScore`), and input polling. [Confidence: C4]
- `Long Method` at `snake_game.cpp:231`: `Board::update()` combines movement calculation, boundary collision checks, self-collision handling, score incrementing, food re-spawning, and rendering in a single 27-line method. [Confidence: C4]
- `Duplicate Code` at `snake_game.cpp:103`: `Snake::changeDirection()` repeats four symmetrical `if/else if` blocks for direction checks. [Confidence: C3]
- `Data Clumps` at `snake_game.cpp:35`: `xCoord` and `yCoord` primitives passed separately across method parameters and array accesses rather than encapsulating spatial behaviors inside `Point`. [Confidence: C3]
- `Temporary Field` / `Refactoring Opportunity` at `snake_game.cpp:114`: `oldTail` passed as an in/out reference parameter into `Snake::move()` instead of returning structured move outcome object. [Confidence: C3]
