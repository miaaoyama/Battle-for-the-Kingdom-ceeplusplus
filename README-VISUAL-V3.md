# Battle for the Kingdom — Visual V3

An optional, mouse-driven raylib interface for the existing C++ Game engine. It does not replace the console application required by the project rubric and does not change the rules.

## Installation on macOS

From the root of `Battle-for-the-Kingdom-ceeplusplus`, with your final integration branch checked out:

```sh
brew install raylib pkg-config
unzip -o ~/Downloads/Battle_for_the_Kingdom_Visual_V3.zip
make -f Makefile.visual visual
./build/battle-visual
```

**Use `make -f Makefile.visual visual && ./build/battle-visual` when re-testing.** `&&` prevents accidentally launching an old binary after a compilation failure.

## Controls

- On first launch, read the **How to play** overlay; click **Start Playing**, Enter or Space to dismiss it. `H` reopens help.
- Click a unit belonging to the current player. All currently reachable destinations are softly marked **green**.
- Choose **Move**, then click a brighter green destination. Move is optional but can only happen once in the turn.
- Choose one action: Attack, Ability, Potion, Transfer, Defend or Pass. A successful action ends the turn.
- Enemy units within normal attack range have **yellow** square outlines. Targetable ability units have blue outlines when Ability mode is selected.
- Unavailable action buttons are dimmed; hovering or clicking them explains why. Hover enabled buttons to read the rules.
- Red floating numbers are damage; green floating numbers are healing.
- `N`: new game; `Esc`: close window.

## Rules retained

- 8×8 board, two players, Warrior/Archer/Mage, fixed starting locations and obstacles.
- One unit per turn: optional move then one action. Movement may be 2 or 3 squares through an unobstructed orthogonal path, not diagonal.
- Warrior and Mage attack adjacent enemies; Archer attacks 3 squares in a clear straight line.
- Defend reduces the next attack by 25%; Warrior Shield by 50%. Both must be activated before being attacked.
- A health potion heals 30 HP after taking damage and cannot be used at full health; Mage Heal restores 20 HP, twice per match.
- All rules, damage resolution, action limits, victory and inventory remain with production `Game`, `CombatSystem`, `Battlefield`, `Character`, and `Inventory` classes.

## Notes

UI-only previews are explanatory. The underlying Game engine remains authoritative for deciding whether an action is legal. The app is a presentation enhancement, not a substitute for the professor's required console interface or full integration testing.
