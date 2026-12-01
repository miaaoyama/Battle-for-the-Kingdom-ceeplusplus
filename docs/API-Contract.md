# Battle for the Kingdom - Shared API Contract

## Development Standards

- C++17
- Header files in include/
- Implementation files in src/
- Tests in tests/
- Player IDs: 1 and 2
- Player and character indexes: zero-based
- Battlefield coordinates: row, column (0-7)
- Player owns characters through std::unique_ptr
- Battlefield stores non-owning Character pointers
- Invalid actions must not consume a turn
- Abstract base classes must have virtual destructors

## 1. Position

Required interface:

```cpp
Position(int row, int column);

int getRow() const;
int getColumn() const;
int distanceTo(const Position& other) const;

bool operator==(const Position& other) const;
bool operator!=(const Position& other) const;
```

## 2. Character

Required public interface:

```cpp
virtual ~Character() = default;

const std::string& getName() const;
int getOwnerId() const;
int getHealth() const;
int getMaxHealth() const;
int getAttackStrength() const;
int getMovementRange() const;
int getAttackRange() const;

bool isAlive() const;

Position getPosition() const;
void setPosition(const Position& position);

Inventory& getInventory();
const Inventory& getInventory() const;

virtual void takeDamage(int damage);
void heal(int amount);
void defend();

virtual void beginTurn();
virtual void endTurn();

virtual std::string getType() const = 0;

virtual void useSpecialAbility(
    Battlefield& battlefield,
    Character* target
) = 0;
```

The target may be nullptr for Warrior Shield.
Archer and Mage abilities require a valid target.

## 3. Warrior, Archer and Mage

Required constructors:

```cpp
Warrior(int ownerId, const Position& position);
Archer(int ownerId, const Position& position);
Mage(int ownerId, const Position& position);
```

Each derived class initializes its own statistics.

Warrior:
- Health: 100
- Attack: 25
- Movement: 2
- Attack range: 1

Archer:
- Health: 70
- Attack: 20
- Movement: 3
- Attack range: 3

Mage:
- Health: 60
- Attack: 30
- Movement: 2
- Attack range: 1

## 4. Battlefield

Required interface:

```cpp
Battlefield();

void initialize();

bool isValidPosition(const Position& position) const;
bool isOccupied(const Position& position) const;
bool isObstacle(const Position& position) const;

Character* getCharacterAt(const Position& position);
const Character* getCharacterAt(
    const Position& position
) const;

void placeCharacter(Character& character);

bool canMove(
    const Character& character,
    const Position& destination
) const;

void moveCharacter(
    Character& character,
    const Position& destination
);

bool hasLineOfSight(
    const Position& start,
    const Position& end
) const;

void removeCharacter(Character& character);
```

initialize() clears the board and creates the
obstacles at (2,3) and (4,4).

Movement validation uses breadth-first search.

## 5. CombatSystem

Required interface:

```cpp
CombatSystem();

bool canAttack(
    const Character& attacker,
    const Character& target,
    const Battlefield& battlefield
) const;

void attack(
    Character& attacker,
    Character& target,
    Battlefield& battlefield
);
```

Normal attacks must validate ownership, health,
range and line of sight before applying damage.

Character abilities use the polymorphic
useSpecialAbility() interface.

Game coordinates removal of eliminated characters.

## 6. Inventory and Item

Required Inventory interface:

```cpp
Inventory();

bool isFull() const;
bool isEmpty() const;
std::size_t getItemCount() const;

void addItem(std::unique_ptr<Item> item);

void useItem(
    std::size_t index,
    Character& character
);

void transferItem(
    std::size_t index,
    Inventory& destination
);

const Item* getItem(std::size_t index) const;
```

Inventory capacity: three items.

Required Item interface:

```cpp
virtual ~Item() = default;

virtual std::string getName() const = 0;
virtual void use(Character& target) = 0;
```

HealthPotion restores 30 health without
exceeding maximum health.

Using a potion at maximum health is invalid.

Game validates character ownership, adjacency
and turn eligibility before item transfers.

## 7. Exceptions

Exceptions.h must provide:

```cpp
class InvalidMoveException;
class InvalidActionException;
```

Both should derive from std::runtime_error
and accept a descriptive error message.

## 8. Turn Management

Game controls the active player and character.

Each turn permits:
- Selection of one living character.
- One optional movement.
- One successful action or pass.

Character::beginTurn() is called once when
the active character is selected.

Character::endTurn() is called once after
successful action completion or passing.

Invalid actions must allow retry without
switching players or advancing cooldowns.

Shield and Defend expire at the beginning of
that character's next selected turn, or after
receiving a successful enemy attack.

Archer Power Shot becomes available after
two subsequent completed Archer turns.

## 9. Starting Positions

Player 1:
- Warrior: (0,0)
- Archer: (0,1)
- Mage: (0,2)

Player 2:
- Warrior: (7,5)
- Archer: (7,6)
- Mage: (7,7)

Each Warrior and Archer starts with one
HealthPotion. Mages start with no items.

## 10. Integration Rules

- Use the assigned feature branch.
- Do not duplicate another member's classes.
- Preserve shared method signatures.
- Communicate interface changes.
- Write tests for your own component.
- Submit pull requests before merging into main.
- Validate actions before modifying game state.

This contract establishes the initial shared
interfaces. Additional helper methods are allowed.
