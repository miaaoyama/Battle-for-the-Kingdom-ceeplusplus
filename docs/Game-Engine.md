# Game Engine and Player Implementation

## Implemented Components

- Game.h and Game.cpp
- Player.h and Player.cpp
- Game and Player test suites
- Automated testing and sanitizer targets

## Game Responsibilities

- Initialize both players and all six characters.
- Assign starting positions and health potions.
- Coordinate character selection and turn progression.
- Enforce movement and action limits.
- Coordinate attacks and special abilities.
- Coordinate defending and passing.
- Coordinate inventory use and item transfers.
- Detect victory and identify the winning player.

## Player Responsibilities

- Own characters using std::unique_ptr.
- Enforce a maximum roster of three characters.
- Validate character ownership.
- Provide access to characters.
- Track living characters.

## Game Action Interface

- initialize()
- selectCharacter(index)
- moveActiveCharacter(destination)
- attackWithActiveCharacter(target)
- useActiveSpecialAbility(target)
- defendWithActiveCharacter()
- useActiveCharacterItem(index)
- transferActiveCharacterItem(index, recipient)
- passTurn()

Successful actions automatically complete the turn.
Invalid actions allow the current player to retry.
The UI should not call endTurn() again after an action.

## Testing

Run all isolated tests:

    make test

Run AddressSanitizer and UndefinedBehaviorSanitizer:

    make sanitize

Remove compiled files:

    make clean

## Verified Results

- 64 Game tests passed.
- 7 Player tests passed.
- All 71 tests passed with strict compiler warnings.
- All 71 tests passed with sanitizers enabled.
- No sanitizer errors were reported.

## Integration Requirements

The production implementations must follow
docs/API-Contract.md.

Test doubles are located in tests/stubs/.
They must not be included in the production build.

## Known Limitations

- Production integration is pending.
- Initialization currently supports one setup per Game object.
- Initialization exception safety requires further review.
- Public turn-management helpers require API review.
- Test doubles do not validate actual combat damage,
  pathfinding, healing, or inventory capacity.
- Proposed gameplay rules require assignment confirmation.
