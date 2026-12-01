# Battle for the Kingdom — Initial UML

```mermaid
classDiagram
    direction TB

    class Game {
        -int currentPlayerIndex
        -int turnNumber
        +initialize() void
        +beginTurn() void
        +endTurn() void
        +checkVictory() bool
    }

    class Player {
        -int id
        -string name
        +getCharacters()
        +hasLivingCharacters() bool
    }

    class Character {
        <<abstract>>
        -string name
        -int ownerId
        -int health
        -int maxHealth
        -int attackStrength
        -int movementRange
        -int attackRange
        -Position position
        -Inventory inventory
        -bool defending
        +isAlive() bool
        +takeDamage(int damage) void
        +heal(int amount) void
        +defend() void
        +beginTurn() void
        +endTurn() void
        +useSpecialAbility(Battlefield field, Character target)* void
        +getType()* string
    }

    class Warrior {
        -bool shieldActive
        +useSpecialAbility(Battlefield field, Character target) void
        +takeDamage(int damage) void
        +beginTurn() void
    }

    class Archer {
        -int powerShotCooldown
        +useSpecialAbility(Battlefield field, Character target) void
        +endTurn() void
    }

    class Mage {
        -int healsRemaining
        +useSpecialAbility(Battlefield field, Character target) void
    }

    class Position {
        -int row
        -int column
        +getRow() int
        +getColumn() int
        +distanceTo(Position other) int
        +operator==(Position other) bool
    }

    class Battlefield {
        -int rows
        -int columns
        -obstacles
        -occupants
        +initialize() void
        +isValidPosition(Position pos) bool
        +isOccupied(Position pos) bool
        +canMove(Character character, Position destination) bool
        +moveCharacter(Character character, Position destination) void
        +hasLineOfSight(Position start, Position end) bool
        +removeCharacter(Character character) void
    }

    class CombatSystem {
        +canAttack(Character attacker, Character target) bool
        +attack(Character attacker, Character target) void
        +powerShot(Archer archer, Character target) void
        +heal(Mage mage, Character target) void
    }

    class Inventory {
        -items
        -int capacity
        +addItem() void
        +removeItem() void
        +useItem() void
        +transferItem() void
        +isFull() bool
    }

    class Item {
        <<abstract>>
        -string name
        +getName() string
        +use(Character target)* void
    }

    class HealthPotion {
        +use(Character target) void
    }

    class ConsoleUI {
        +run() void
        +displayBattlefield() void
        +displayCharacters() void
        +displayInventory() void
        +getInput() int
        +displayError(string message) void
    }

    class InvalidMoveException
    class InvalidActionException

    Game "1" *-- "2" Player
    Game *-- Battlefield
    Game *-- CombatSystem
    Player "1" *-- "3" Character

    Character <|-- Warrior
    Character <|-- Archer
    Character <|-- Mage

    Character *-- Position
    Character *-- Inventory

    Inventory "1" *-- "0..3" Item
    Item <|-- HealthPotion

    Battlefield --> Character
    CombatSystem --> Character
    CombatSystem --> Battlefield
    ConsoleUI --> Game

    Battlefield ..> InvalidMoveException
    CombatSystem ..> InvalidActionException
    Inventory ..> InvalidActionException
```

## Team Responsibilities

| Component | Feature Branch |
|---|---|
| Game and Player | feature/game-engine |
| Character and Warrior | feature/character-warrior |
| Archer and Mage | feature/archer-mage |
| Battlefield and Position | feature/battlefield |
| CombatSystem | feature/combat-system |
| Inventory, Item and HealthPotion | feature/inventory |
| ConsoleUI and Exceptions | feature/console-ui |

## Design Decisions

- C++17
- Breadth-first search for movement validation
- Manhattan distance for range calculations
- Line-of-sight validation
- Smart pointers for memory management
- Polymorphic character abilities
- Custom exceptions
- Console-based interface
- Component and integration testing

This is the preliminary UML. Method signatures,
ownership details, virtual destructors, and class
interfaces must be finalized collaboratively.
