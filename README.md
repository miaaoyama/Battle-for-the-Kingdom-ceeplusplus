# Battle for the Kingdom

<p align="center">
  <img src="docs/images/tutorial-screen.png" alt="Game tutorial" width="48%">
  <img src="docs/images/gameplay-screen.png" alt="Gameplay" width="48%">
</p>

**A two-player, turn-based tactical strategy game in C++17**

Battle for the Kingdom is an object-oriented console game in which two players command Warriors, Archers, and Mages on an 8 × 8 battlefield. Players navigate obstacles, choose between offense and defense, use limited abilities and health potions, and win by eliminating all opposing characters.

The **console game** is the assignment's primary interface. An additional **raylib graphical interface** provides mouse controls, character sprites, visual targeting hints, a tutorial, and combat feedback; it uses the same production game engine.

## Requirements

- C++17 compiler (`c++`, Clang, or GCC)
- `make` for the provided build/test commands
- **Optional graphical version:** [raylib](https://www.raylib.com/) and `pkg-config`/`pkgconf`
- macOS and a C++17 toolchain were used for the demonstrated local builds; other platforms require a compatible compiler and, for graphics, an installed raylib distribution.

## Build and run the console game

From the repository root:

```bash
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/*.cpp -o build/battle-console
./build/battle-console
```

At the initial prompt, enter `1` to start a match or `2` to exit. Enter `Q` at an input prompt to quit.

### Console turn controls

1. Select **Warrior (1)**, **Archer (2)**, or **Mage (3)** from the current player's roster.
2. Optionally select **Move (1)**, then provide destination row and column (both `0`–`7`). The move must be legal; a character moves at most once during its selected turn.
3. Choose **one concluding action**: Attack (`2`), Special ability (`3`), Use potion (`4`), Transfer item (`5`), Defend (`6`), or Pass (`7`). Option `8` displays the board/rosters without ending the turn.
4. The next player then selects one of their living characters. Invalid choices report an error and allow a retry.

A player does **not** control all three characters in one turn. Each turn involves just one chosen character, which can move and then perform one action; movement is optional. The player may choose the same living character on later turns.

## Game rules

### Battlefield

- Board size: **8 rows × 8 columns**, zero-indexed (`0`–`7`).
- Obstacles: **(2,3)** and **(4,4)**, using `(row,column)` notation.
- Player 1 starts at **(0,0) Warrior**, **(0,1) Archer**, **(0,2) Mage**.
- Player 2 starts at **(7,5) Warrior**, **(7,6) Archer**, **(7,7) Mage**.
- Movement is along horizontal/vertical steps. Obstacles, occupied cells, and board edges block movement; the engine uses bounded breadth-first search to verify a reachable destination.
- Normal ranged attacks require an unobstructed straight line of sight; diagonal attacks are not permitted.

### Characters

| Unit | Max HP | Normal attack | Max movement | Normal attack range | Special ability |
|---|---:|---:|---:|---:|---|
| Warrior | 100 | 25 damage | 2 | 1 | **Shield:** halves the damage from the next successful hit |
| Archer | 70 | 20 damage | 3 | 3 | **Power Shot:** 35 damage; cooldown for two subsequent Archer turns |
| Mage | 60 | 30 damage | 2 | 1 | **Heal:** restores up to 20 HP to self/valid ally within range 2; 2 uses per match |

**Defend** reduces the damage of the next successful attack by 25%. The Warrior's stronger **Shield** reduces damage by 50%; the engine does not allow Shield and Defend to stack. These effects are used *before* the incoming attack and expire under their turn-lifecycle rules.

Each Warrior and Archer begins with one **Health Potion**; Mages begin without one. A potion restores up to 30 HP, cannot be used at full health, and is consumed after a successful use. Each character's inventory holds up to three items. Items can be transferred to an adjacent living ally when the transfer is valid.

**Victory condition:** the match ends when a player's entire team has been eliminated. The remaining player wins.

## Optional graphical interface (raylib)

On macOS with Homebrew:

```bash
brew install raylib pkg-config
make -f Makefile.visual visual
./build/battle-visual
```

Start the game from the **repository root**, so the sprite file at `visual/assets/units.png` can be found.

- At launch, read the **How to Play** guide; press **H** to view it again.
- Click a friendly unit, optionally click **Move** and a green reachable tile, then choose an action.
- Yellow markings indicate enemies within normal attack range. Disabled actions have explanations on hover; floating numbers represent damage or healing.
- **N** starts a new game; **Esc** closes the window.

The GUI is a supplementary presentation feature. It delegates action validation, turn progression, and victory decisions to the same `Game`, `Battlefield`, and `CombatSystem` classes as the console version. More detail is in [`README-VISUAL-V3.md`](README-VISUAL-V3.md).

## Automated tests

The repository includes legacy isolated tests as well as a **production integration suite** (the latter does not use `tests/stubs`). From the root:

```bash
make test
make -f Makefile.fulltest full-test
make -f Makefile.fulltest console-smoke
make -f Makefile.fulltest full-autoplay
make -f Makefile.fulltest full-sanitize
```

| Command | Purpose |
|---|---|
| `make test` | Existing Game/Player/Inventory tests, including isolated fixtures |
| `full-test` | Production class integration: setup, movement, items, abilities, damage protection, elimination, and victory |
| `console-smoke` | Builds the actual console application and verifies a game can start |
| `full-autoplay` | Runs the real engine through an automated match starting with the standard board |
| `full-sanitize` | Repeats integration checks with AddressSanitizer and UndefinedBehaviorSanitizer |

**Verified local example (December 15, 2026):** seven deterministic production test groups passed; a normal-start automated match concluded after **31 turns, 18 moves, and 19 attacks**, with Player 1 winning. The console smoke test and sanitizer tests also passed. This is one tested run, not a guarantee against every possible bug. The graphical mouse controls and animations require separate visual smoke testing.

More information is available in [`README-FULL-TEST.md`](README-FULL-TEST.md).

## Project structure

```text
include/                 C++ class declarations and exceptions
src/                     Game implementation and console entry point
  main.cpp               Console executable entry point
  Game.cpp               Turn management, action orchestration, victory
  Battlefield.cpp        Grid state, obstacles, BFS movement and sight
  CombatSystem.cpp       Normal attack validation and resolution
  Character.cpp          Shared character state and turn hooks
  Warrior.cpp            Shield
  Archer.cpp             Power Shot and cooldown
  Mage.cpp               Healing ability
  Inventory.cpp          Owned items and transfers
  HealthPotion.cpp       Consumable 30-HP potion
  ConsoleUI.cpp          Text prompts and game display
tests/                   Existing tests and FullGameTest.cpp
visual/                  raylib interface and sprite assets
docs/                    Architecture, UML, and OOP documentation
Makefile                 Existing unit-test targets
Makefile.fulltest        Production integration and simulation targets
Makefile.visual          Optional graphics build
README-VISUAL-V3.md      Graphical interface help
README-FULL-TEST.md      Integration test instructions
```

## Design and object-oriented programming

The game separates its **rules and state** from input/output:

- `Game` owns the two `Player` objects and coordinates one character selection, an optional move, an action, turn changes, and winner detection.
- `Player` owns its character objects with `std::unique_ptr<Character>`.
- `Character` is an abstract base class; `Warrior`, `Archer`, and `Mage` override their special abilities and class-specific lifecycle behavior.
- `Battlefield` tracks obstacles/occupancy and validates reachable movement; `CombatSystem` validates and executes standard attacks.
- `Inventory` owns abstract `Item` objects using `std::unique_ptr<Item>`; `HealthPotion` implements that interface.
- `ConsoleUI` and the optional raylib UI call the shared engine rather than implementing alternate battle rules.

See [`docs/Final-UML.md`](docs/Final-UML.md) for the final class relationships and [`docs/OOP-Concepts-Report.md`](docs/OOP-Concepts-Report.md) for code-based OOP examples.

## Team and contributions

Developed as a collaborative C++ project. The GitHub pull request history records the evolution of the game engine, character system, battlefield/combat system, console interface, ability refinements, inventory, and integration testing. See the repository's **Pull requests** tab for the exact commit history and contributors.

<!-- Add team-member names and contribution statements here after confirming with the team. -->

## Known scope and limitations

- The official assignment deliverable is **console-based**. Raylib is optional and not required to compile or run the console program.
- Automated match simulation exercises the engine's public API; it is not a graphical UI automation suite.
- Game logic is designed for two local players, not computer-controlled gameplay in the user-facing application. The automated test bot is a test fixture.
