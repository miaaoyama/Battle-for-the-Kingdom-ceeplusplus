# Console UI Testing
 
## Components Tested
- ConsoleUI.h
- ConsoleUI.cpp
- Exceptions.h
- main.cpp
 
## Testing Environment
- Windows
- Visual Studio 2022 Community
- C++17
- Console-based manual testing
 
## Test Results
| Test | Procedure | Expected Result | Status |
|---|---|---|---|
| Game startup | Launch game and select 1 | Battlefield appears | PASS |
| Battlefield display | Inspect starting board | Correct positions and obstacles | PASS |
| Invalid text | Enter abc | Reject input and retry | PASS |
| Invalid selection | Enter 5 for character selection | Reject selection | PASS |
| Occupied movement | Move Warrior to (0,1) | Reject movement | PASS |
| Valid movement | Move Warrior to (2,0) | Update position | PASS |
| Duplicate movement | Attempt to move twice | Reject second movement | PASS |
| Shield | Select Warrior and activate Shield | Display Shield active | PASS |
| Friendly fire | Attack an allied character | Reject attack | PASS |
| Pass | Select option 7 | Switch players | PASS |
| Defend | Select option 6 | Display Defending | PASS |
| Empty inventory transfer | Transfer item from Mage | Reject transfer | PASS |
| Invalid healing | Heal Mage at maximum HP | Reject healing | PASS |
| Turn preservation | Perform invalid actions | Retain current turn | PASS |
| Exit | Enter Q | Return to command prompt | PASS |
 
## Error Handling
The interface validates numerical input and handles invalid
game actions through exception handling. Invalid actions allow
the player to retry without losing their turn.
 
## Known Issues and Pending Tests
- Inventory testing currently uses temporary team-provided
  stubs because the inventory implementation is pending.
- Actual potion healing, item consumption, and item transfers
  require additional integration testing.
- The Mage currently displays three available heals, while
  the project specification requires two.
- Out-of-range attacks, empty inventory potion use, and
  complete victory conditions require further manual verification.
