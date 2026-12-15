# OOP Concepts Report — Battle for the Kingdom

## 1. Project overview

Battle for the Kingdom is a local two-player, turn-based tactical C++17 game on an 8 × 8 grid. Each player owns a Warrior, Archer, and Mage. The design uses a shared rules engine to implement character selection, movement, combat, special abilities, inventories, and win detection. A console UI fulfills the assignment, while a separate optional raylib UI visualizes the same game state and actions.

The following examples refer to concrete files and methods in the implemented repository rather than hypothetical code.

## 2. Abstraction

**Abstraction** exposes essential behavior without requiring the caller to know class-specific implementation details.

In `include/Character.h`, `Character` is abstract because it declares the pure virtual functions:

```cpp
virtual std::string getType() const = 0;
virtual void useSpecialAbility(Battlefield& battlefield,
                               Character* target) = 0;
```

The engine can work with any `Character&` or `Character*` and request a special ability without hardcoding each class's implementation. `Item` in `include/Item.h` is another abstract interface, declaring `getName()` and `use(Character&)`. `HealthPotion` provides a concrete implementation.

**Why it matters:** shared rules are written once. The game can support several character and item types without duplicating the orchestration logic.

## 3. Inheritance

**Inheritance** allows specialized classes to reuse shared state and methods of a base class.

```cpp
class Warrior : public Character { /* ... */ };
class Archer  : public Character { /* ... */ };
class Mage    : public Character { /* ... */ };
```

`Character` implements common data such as `health`, `maxHealth`, `attackStrength`, `movementRange`, `position`, `inventory`, and `defending`, along with functionality such as `heal()`, `defend()`, and common turn hooks.

Each derived class adds its own state:

- `Warrior`: `shieldActive` and specialized damage reduction.
- `Archer`: `powerShotCooldown` and cooldown-aware Power Shot behavior.
- `Mage`: `healsRemaining` and ally/self healing.

A second example is `HealthPotion : public Item`, which extends the abstract item contract with a concrete 30-HP consumable.

**Why it matters:** specialized units share a common API while retaining distinct combat identities.

## 4. Polymorphism

**Polymorphism** means code can call a virtual method through a base-class reference or pointer and invoke the appropriate derived implementation.

In `src/Game.cpp`, the actual game action is dispatched as:

```cpp
activeCharacter->useSpecialAbility(*battlefield, target);
```

The active character is stored as a `Character*`. At runtime, this call invokes `Warrior::useSpecialAbility`, `Archer::useSpecialAbility`, or `Mage::useSpecialAbility` depending on the selected object's actual type. This is runtime polymorphism.

The same principle applies to `takeDamage()` and turn hooks. For example, `Warrior::takeDamage()` overrides the base damage routine to halve damage while Shield is active, then delegates to `Character::takeDamage()` for the remainder of damage/Defend processing. `Archer::endTurn()` handles Power Shot cooldown as part of its derived turn lifecycle.

For item behavior, `Inventory::useItem()` calls an `Item` object's virtual `use(character)` method. For a stored `HealthPotion`, this restores the character's health and the inventory removes the consumed item after the use succeeds.

**Why it matters:** `Game` and `Inventory` do not need a separate hardcoded action branch for every concrete subtype.

## 5. Encapsulation

**Encapsulation** groups data with the methods that access and protect it, and restricts direct access where appropriate.

Examples in the repository:

- `Game` keeps `currentPlayerIndex`, `gameOver`, `activeCharacter`, and move/action flags **private**. Public methods such as `selectCharacter()`, `moveActiveCharacter()`, and `attackWithActiveCharacter()` enforce turn rules.
- `Battlefield` keeps its obstacle and occupancy arrays **private**, enforcing board boundaries and path rules through `canMove()` and `moveCharacter()`.
- `Inventory` stores `std::vector<std::unique_ptr<Item>> items` **privately** and prevents invalid indices, over-capacity storage, and unsafe transfers through its methods.
- `Archer` stores `powerShotCooldown` privately; `Mage` stores `healsRemaining` privately; `Warrior` stores `shieldActive` privately.

Note that `Character` exposes some protected state and public setters to subclasses or internal testing; it is **not** a fully immutable model. Encapsulation here is mainly demonstrated by the engine's guarded public operations and scoped ownership.

**Why it matters:** UI code cannot bypass the normal turn system simply by clicking an invalid action; the engine checks legality and throws an exception when necessary.

## 6. Composition, associations, and memory ownership

The project uses composition to make ownership explicit:

- `Game` contains **two `Player` objects** and owns a `Battlefield` and `CombatSystem` with `std::unique_ptr`.
- Each `Player` stores `std::vector<std::unique_ptr<Character>>`, which owns the actual units.
- Each `Character` embeds an `Inventory` value.
- Each `Inventory` owns `Item` instances in `std::vector<std::unique_ptr<Item>>`.

The battlefield stores **non-owning** `Character*` pointers in occupied cells. Removing an eliminated character from the battlefield does not delete the character owned by the player; this allows eliminated units to remain visible in the roster while no longer occupying the grid.

**Why it matters:** `unique_ptr` clarifies who is responsible for destroying dynamically allocated objects and reduces the risk of leaks and duplicate ownership.

## 7. Separation of concerns and error handling

The project separates game logic from presentation:

| Component | Responsibility |
|---|---|
| `Game` | Turn sequence, actor selection, actions, win detection |
| `Battlefield` | Grid coordinates, occupancy, obstacles, BFS movement, line of sight |
| `CombatSystem` | Normal attack eligibility, range, sight, and resolution |
| `Character` subclasses | Unit-specific abilities and effects |
| `Inventory`/`Item` | Item ownership, usage, and transfers |
| `ConsoleUI` | Text display, input, error messages |
| `visual/GraphicalUI.cpp` | Optional graphical controls and visual feedback |

Invalid operations are rejected using standard exceptions and custom `InvalidMoveException` / `InvalidActionException` classes. The UI catches errors, explains what was invalid, and lets a player retry without automatically losing the turn.

## 8. Testing as evidence of correct integration

Testing demonstrates that these classes cooperate in real gameplay:

- Production integration tests cover setup, movement validation, potion use/transfers, Mage Heal limits, Warrior Shield and Defend, Archer Power Shot cooldown, finishing attacks, and winner selection.
- An automated match starts from the standard initial 8 × 8 board and drives the production game engine through real turns until someone wins.
- A console smoke test launches the actual console executable, while sanitizer runs look for memory and undefined-behavior problems.

**Recorded local run (December 15, 2026):** seven production integration groups passed; the normal-start simulation completed in 31 turns with 18 moves and 19 attacks (Player 1 won). The console startup and sanitizer checks also passed. These results do not claim that all possible play sequences or graphical interactions have been formally verified.

## 9. Conclusion

The most important OOP decision in Battle for the Kingdom is the separation of a shared, object-oriented **game engine** from the user interface. The abstract `Character` and `Item` interfaces enable derived behavior; encapsulated engine operations enforce turn and movement rules; and composition with `unique_ptr` makes ownership explicit. This design allowed the team to add a second graphical presentation layer without rewriting the gameplay rules, while integration tests exercised the combined system.

## Referenced implementation files

`include/Character.h`, `include/Warrior.h`, `include/Archer.h`, `include/Mage.h`, `include/Item.h`, `include/HealthPotion.h`, `include/Inventory.h`, `include/Player.h`, `include/Game.h`, `include/Battlefield.h`, `include/CombatSystem.h`; corresponding `src/*.cpp` files; `tests/FullGameTest.cpp`; `src/ConsoleUI.cpp`; and `visual/GraphicalUI.cpp`.
