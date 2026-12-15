# Full production test pack

This pack does NOT change your Game classes or your usual `Makefile`. It compiles **the actual production .cpp files** (minus `main.cpp` for the test runner), without `tests/stubs`.

From the root of `Battle-for-the-Kingdom-ceeplusplus`, unzip this pack, then run:

```sh
make -f Makefile.fulltest full-test
make -f Makefile.fulltest console-smoke
make -f Makefile.fulltest full-autoplay
make -f Makefile.fulltest full-sanitize
```

- `full-test`: seven deterministic integration groups: setup, real movement and invalid retries, inventory and potion consumption, Mage limits, Shield/Defend, Archer cooldown, and elimination/victory. This uses some controlled placements only for isolated encounter scenarios.
- `console-smoke`: launches the production console executable with scripted input and checks that its first board/turn appeared.
- `full-autoplay`: also runs a normal-start **two-player** match with a simple deterministic bot, using the real `Game`, `Battlefield`, and `CombatSystem` APIs. The bot is only a testing driver; if it gets stuck, report the log rather than assuming the game engine is broken. This test has a 350-turn safety limit.
- `full-sanitize`: runs the deterministic and automated-match checks under AddressSanitizer and UndefinedBehaviorSanitizer.

All programs return nonzero on failure. Run these from the repository root. These tests do **not** verify raylib UI clicks, fonts, animation, or gameplay in the graphical window; those still require a separate visual smoke test.

For a class presentation, show the output of all four commands after they succeed.
