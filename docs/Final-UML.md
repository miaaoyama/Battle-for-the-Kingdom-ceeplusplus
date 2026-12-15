# Final UML — Battle for the Kingdom

This diagram represents the **implemented class structure on `main`** (December 15, 2026). It documents the primary domain classes; selected members/methods are shown for readability rather than listing every getter and constructor.

## UML class diagram

The Mermaid block below renders in supported Markdown viewers, including GitHub.

```mermaid
classDiagram
    direction LR

    class Game {
        -Player players[2]
        -unique_ptr~Battlefield~ battlefield
        -unique_ptr~CombatSystem~ combatSystem
        -Character* activeCharacter
        -int currentPlayerIndex
        -int turnNumber
        -bool gameOver
        -bool movedThisTurn
        -bool actedThisTurn
        +initialize() void
        +selectCharacter(index) void
        +moveActiveCharacter(destination) void
        +attackWithActiveCharacter(target) void
        +useActiveSpecialAbility(target) void
        +useActiveCharacterItem(index) void
        +transferActiveCharacterItem(index, recipient) void
        +defendWithActiveCharacter() void
        +passTurn() void
        +checkVictory() bool
        +getWinnerId() int
    }

    class Player {
        -int id
        -string name
        -vector~unique_ptr_Character~ characters
        +addCharacter(character) void
        +getCharacter(index) Character*
        +hasLivingCharacters() bool
    }

    class Character {
        <<abstract>>
        #string name
        #int ownerId
        #int health
        #int maxHealth
        #int attackStrength
        #int movementRange
        #int attackRange
        #Position position
        #Inventory inventory
        #bool defending
        +getType()* string
        +useSpecialAbility(field, target)* void
        +takeDamage(amount) void
        +heal(amount) void
        +defend() void
        +beginTurn() void
        +endTurn() void
    }

    class Warrior {
        -bool shieldActive
        +useSpecialAbility(field, target) void
        +takeDamage(amount) void
        +beginTurn() void
        +defend() void
    }

    class Archer {
        -int powerShotCooldown
        +useSpecialAbility(field, target) void
        +endTurn() void
        +isPowerShotReady() bool
    }

    class Mage {
        -int healsRemaining
        +useSpecialAbility(field, target) void
        +getHealsRemaining() int
    }

    class Battlefield {
        -Character* occupants[8][8]
        -bool obstacles[8][8]
        +initialize() void
        +canMove(character, destination) bool
        +moveCharacter(character, destination) void
        +getCharacterAt(position) Character*
        +hasLineOfSight(start, end) bool
        +removeCharacter(character) void
    }

    class CombatSystem {
        +canAttack(attacker, target, field) bool
        +attack(attacker, target, field) void
        +getAttackError(attacker, target, field) string
    }

    class Position {
        -int row
        -int column
        +getRow() int
        +getColumn() int
        +distanceTo(other) int
        +isInStraightLineWith(other) bool
    }

    class Inventory {
        -vector~unique_ptr_Item~ items
        +addItem(item) void
        +useItem(index, character) void
        +transferItem(index, destination) void
        +getItemCount() size_t
    }

    class Item {
        <<abstract>>
        +getName()* string
        +use(target)* void
    }

    class HealthPotion {
        +getName() string
        +use(target) void
    }

    class ConsoleUI {
        -istream& in
        -ostream& out
        +run() void
    }

    Game *-- "2" Player : contains
    Game *-- "1" Battlefield : owns
    Game *-- "1" CombatSystem : owns
    Game --> "0..1" Character : active selection
    Player *-- "3" Character : owns initially
    Character <|-- Warrior
    Character <|-- Archer
    Character <|-- Mage
    Character *-- "1" Inventory : contains
    Character *-- "1" Position : position value
    Inventory *-- "0..3" Item : owns
    Item <|-- HealthPotion
    Battlefield --> "0..6" Character : non-owning occupancy
    CombatSystem ..> Battlefield : checks line of sight
    CombatSystem ..> Character : applies damage
    ConsoleUI ..> Game : drives gameplay
```

### Relationship notes

- **Inheritance:** `Warrior`, `Archer`, and `Mage` derive from abstract `Character`; `HealthPotion` derives from abstract `Item`.
- **Ownership/composition:** `Game` contains two `Player` instances and owns `Battlefield` and `CombatSystem`; each `Player` owns characters via `unique_ptr`; each `Character` contains an `Inventory`, which owns items via `unique_ptr`.
- **Association rather than ownership:** `Battlefield` stores raw `Character*` occupancy pointers. Characters' lifetime is controlled by `Player`, not by `Battlefield`. `Game` holds a non-owning pointer to the currently selected character.
- **Value object:** `Position` stores row/column coordinates and supplies distance and alignment helpers.
- **Interfaces:** `ConsoleUI` drives the engine through `Game`. The optional raylib window is implemented as a separate free-function-driven UI in `visual/GraphicalUI.cpp`; **there is no `GraphicalUI` C++ class** in the codebase, so it is not shown as one.
- **Exceptions:** `InvalidMoveException` and `InvalidActionException` derive from `std::runtime_error` and communicate invalid moves/actions to UI callers. They are intentionally omitted from the primary diagram to keep it legible.

### Important UML notation

`+` public; `#` protected; `-` private; `*` after a method name means abstract/pure virtual in this diagram. Multiplicities describe objects at their expected lifetime points; teams start with three characters each, but eliminated characters remain owned by their player while being removed from battlefield occupancy.

## Turn flow

```mermaid
flowchart TD
    A[Initialize match] --> B[Choose current player's living character]
    B --> C{Move this turn?}
    C -->|Yes| D[Validate path and move once]
    C -->|No| E[Choose action]
    D --> E
    E --> F{Action valid?}
    F -->|No| E
    F -->|Yes| G[Apply attack, ability, item, transfer, defend or pass]
    G --> H{All opponents defeated?}
    H -->|Yes| I[Declare winner and end match]
    H -->|No| J[End character turn and switch player]
    J --> B
```

A move by itself does not consume the concluding action. Once an attack, ability, successful item action, transfer, Defend, or Pass completes, `Game::endTurn()` changes players unless victory has been reached.
