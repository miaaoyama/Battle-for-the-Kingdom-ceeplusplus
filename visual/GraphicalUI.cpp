// Battle for the Kingdom - accessible visual interface (V3).
// Gameplay rules and state are owned by the existing Game engine.
#include "raylib.h"
#include "Game.h"
#include "Character.h"
#include "Battlefield.h"
#include "CombatSystem.h"
#include "Position.h"
#include "Player.h"
#include "Inventory.h"
#include "Archer.h"
#include "Mage.h"
#include "Warrior.h"

#include <algorithm>
#include <cmath>
#include <exception>
#include <memory>
#include <string>
#include <vector>

namespace {
constexpr int WIDTH = 1100;
constexpr int HEIGHT = 790;
constexpr int BOARD_X = 46;
constexpr int BOARD_Y = 116;
constexpr int CELL = 75;
constexpr int SIDE_X = 688;
constexpr int SIDE_W = 370;

const Color BG = {17, 24, 39, 255};
const Color PANEL = {30, 41, 59, 255};
const Color LIGHT = {241, 245, 249, 255};
const Color MUTED = {171, 187, 207, 255};
const Color YELLOW_UI = {252, 211, 77, 255};
const Color BLUE_TEAM = {59, 130, 246, 255};
const Color RED_TEAM = {239, 68, 68, 255};
const Color GREEN_UI = {52, 211, 153, 255};

enum class Mode { None, Move, Attack, Ability, Transfer };
enum class Action { Move, Attack, Ability, Potion, Transfer, Defend, Pass, Cancel };

struct MoveAnimation {
    Character* unit = nullptr;
    Position from{0, 0};
    Position to{0, 0};
    float elapsed = 0.0f;
    bool active = false;
};

struct FloatingNumber {
    Position square{0, 0};
    std::string text;
    Color color = LIGHT;
    float elapsed = 0.0f;
    float duration = 1.25f;
};

struct ActionState {
    bool enabled = false;
    std::string reason;
};

struct Button {
    Rectangle rect;
    const char* label;
    Action action;
};

const Button BUTTONS[] = {
    {{700, 326, 168, 45}, "Move", Action::Move},
    {{878, 326, 168, 45}, "Attack", Action::Attack},
    {{700, 380, 168, 45}, "Ability", Action::Ability},
    {{878, 380, 168, 45}, "Use potion", Action::Potion},
    {{700, 434, 168, 45}, "Transfer", Action::Transfer},
    {{878, 434, 168, 45}, "Defend", Action::Defend},
    {{700, 488, 346, 45}, "Pass turn", Action::Pass},
    {{700, 542, 346, 43}, "Cancel targeting", Action::Cancel}
};

Font loadFont() {
    const char* paths[] = {
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Supplemental/Verdana.ttf",
        "/System/Library/Fonts/Supplemental/Trebuchet MS.ttf",
        "/Library/Fonts/Arial.ttf"
    };
    for (const char* p : paths) {
        if (FileExists(p)) return LoadFontEx(p, 40, nullptr, 0);
    }
    return GetFontDefault();
}

void text(Font f, const std::string& s, float x, float y, float size, Color color) {
    DrawTextEx(f, s.c_str(), Vector2{x, y}, size, 0.6f, color);
}

// Word wrap uses the actual rendered font widths, rather than fixed character counts.
void paragraph(Font f, const std::string& content, float x, float y,
               float maxWidth, float size, float lineHeight, Color color,
               int maxLines = 5) {
    std::string line;
    int lines = 0;
    size_t i = 0;
    while (i < content.size() && lines < maxLines) {
        if (content[i] == '\n') {
            text(f, line, x, y, size, color);
            line.clear();
            y += lineHeight;
            ++lines;
            ++i;
            continue;
        }
        while (i < content.size() && content[i] == ' ') ++i;
        size_t start = i;
        while (i < content.size() && content[i] != ' ' && content[i] != '\n') ++i;
        if (start == i) continue;
        const std::string word = content.substr(start, i - start);
        const std::string candidate = line.empty() ? word : line + " " + word;
        if (!line.empty() && MeasureTextEx(f, candidate.c_str(), size, 0.6f).x > maxWidth) {
            text(f, line, x, y, size, color);
            y += lineHeight;
            ++lines;
            line = word;
        } else {
            line = candidate;
        }
    }
    if (lines < maxLines && !line.empty()) text(f, line, x, y, size, color);
}

Rectangle tileRect(int row, int col) {
    return Rectangle{static_cast<float>(BOARD_X + col * CELL),
                     static_cast<float>(BOARD_Y + row * CELL),
                     static_cast<float>(CELL), static_cast<float>(CELL)};
}

Vector2 center(const Position& p) {
    return Vector2{BOARD_X + (p.getColumn() + 0.5f) * CELL,
                   BOARD_Y + (p.getRow() + 0.5f) * CELL};
}

bool pressed(Rectangle rect) {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
           CheckCollisionPointRec(GetMousePosition(), rect);
}

bool hasLegalMove(const Game& g, const Character& unit) {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const Position p(row, col);
            if (p != unit.getPosition() && g.getBattlefield().canMove(unit, p)) return true;
        }
    }
    return false;
}

bool attackable(const Game& g, const Character& actor, const Character& target) {
    return g.getCombatSystem().canAttack(actor, target, g.getBattlefield());
}

bool hasAttackTarget(const Game& g, const Character& actor) {
    const Player& enemy = g.getPlayer(actor.getOwnerId() == 1 ? 1 : 0);
    for (const auto& ptr : enemy.getCharacters()) {
        if (ptr->isAlive() && attackable(g, actor, *ptr)) return true;
    }
    return false;
}

bool abilityTargetValid(const Game& g, const Character& unit, const Character& target) {
    if (!unit.isAlive() || !target.isAlive()) return false;
    const int distance = unit.getPosition().distanceTo(target.getPosition());
    if (unit.getType() == "Mage") {
        return target.getOwnerId() == unit.getOwnerId() &&
               target.getHealth() < target.getMaxHealth() && distance <= 2;
    }
    if (unit.getType() == "Archer") {
        return target.getOwnerId() != unit.getOwnerId() &&
               distance <= 3 &&
               g.getBattlefield().hasLineOfSight(unit.getPosition(), target.getPosition());
    }
    return false;
}

bool hasAbilityTarget(const Game& g, const Character& unit) {
    for (int i = 0; i < 2; ++i) {
        for (const auto& ptr : g.getPlayer(i).getCharacters()) {
            if (abilityTargetValid(g, unit, *ptr)) return true;
        }
    }
    return false;
}

bool hasTransferTarget(const Game& g, const Character& unit) {
    const Player& player = g.getPlayer(unit.getOwnerId() - 1);
    for (const auto& ptr : player.getCharacters()) {
        if (ptr.get() != &unit && ptr->isAlive() && !ptr->getInventory().isFull() &&
            unit.getPosition().distanceTo(ptr->getPosition()) == 1) return true;
    }
    return false;
}

std::string explanation(Action action, const Character* unit) {
    switch (action) {
        case Action::Move: return "Move along a clear horizontal/vertical path, up to your movement range. Once per turn.";
        case Action::Attack: return "Attack a highlighted enemy. Warrior/Mage: adjacent. Archer: up to 3 tiles in a straight line.";
        case Action::Ability:
            if (unit && unit->getType() == "Warrior") return "SHIELD: protects against the next attack by 50%. Use before being hit; lasts until your next selected turn.";
            if (unit && unit->getType() == "Archer") return "POWER SHOT: deals 35 damage to an enemy within 3 straight-line tiles, then has a cooldown.";
            return "HEAL: Mage restores 20 HP to a wounded ally within 2 tiles, including itself. Two uses per match.";
        case Action::Potion: return "POTION: restores up to 30 HP to the selected unit. Cannot be used at full health. Consumes your action.";
        case Action::Transfer: return "TRANSFER: send one potion to an adjacent friendly unit that has inventory space.";
        case Action::Defend: return "DEFEND: use before an attack. Reduces the next hit by 25%. Expires at your next selected turn.";
        case Action::Pass: return "PASS: finish this turn without another action. The other player goes next.";
        case Action::Cancel: return "Cancel the current target selection without ending your turn.";
    }
    return "";
}

ActionState actionState(const Game& g, Action action) {
    const Character* unit = g.getActiveCharacter();
    if (action == Action::Cancel) {
        return {unit != nullptr && !g.isGameOver(), "Select a unit first."};
    }
    if (g.isGameOver()) return {false, "Match finished. Press N for a new game."};
    if (!unit) return {false, "Select a friendly unit first."};
    switch (action) {
        case Action::Move:
            if (g.hasMoved()) return {false, "Already moved this turn. Choose an action."};
            if (!hasLegalMove(g, *unit)) return {false, "No reachable empty squares."};
            return {true, ""};
        case Action::Attack:
            if (!hasAttackTarget(g, *unit)) return {false, "No enemy in attack range yet. Move closer first."};
            return {true, ""};
        case Action::Ability:
            if (unit->getType() == "Warrior") {
                const auto* warrior = dynamic_cast<const Warrior*>(unit);
                if (warrior && warrior->isShieldActive()) return {false, "Shield is already active."};
                if (unit->isDefending()) return {false, "Shield cannot be combined with Defend."};
                return {true, ""};
            }
            if (unit->getType() == "Archer") {
                const auto* archer = dynamic_cast<const Archer*>(unit);
                if (archer && !archer->isPowerShotReady()) return {false, "Power Shot is cooling down."};
            } else if (unit->getType() == "Mage") {
                const auto* mage = dynamic_cast<const Mage*>(unit);
                if (mage && mage->getHealsRemaining() <= 0) return {false, "No Heal charges remaining."};
            }
            if (!hasAbilityTarget(g, *unit)) return {false, "No valid special-ability target in range."};
            return {true, ""};
        case Action::Potion:
            if (unit->getInventory().isEmpty()) return {false, "This unit has no potion."};
            if (unit->getHealth() >= unit->getMaxHealth()) return {false, "HP is full. Save the potion until damaged."};
            return {true, ""};
        case Action::Transfer:
            if (unit->getInventory().isEmpty()) return {false, "No item available to transfer."};
            if (!hasTransferTarget(g, *unit)) return {false, "No adjacent ally has space for an item."};
            return {true, ""};
        case Action::Defend:
            if (unit->getType() == "Warrior") {
                const auto* warrior = dynamic_cast<const Warrior*>(unit);
                if (warrior && warrior->isShieldActive()) return {false, "Cannot Defend while Shield is active."};
            }
            return {true, ""};
        case Action::Pass: return {true, ""};
        case Action::Cancel: break;
    }
    return {false, "Action unavailable."};
}

void drawButton(Font font, const Button& b, bool enabled, bool chosen) {
    const bool hover = CheckCollisionPointRec(GetMousePosition(), b.rect);
    const Color color = !enabled ? Color{35, 44, 59, 255}
        : chosen ? Color{25, 100, 102, 255}
        : hover ? Color{62, 80, 105, 255} : PANEL;
    DrawRectangleRounded(b.rect, 0.16f, 8, color);
    DrawRectangleRoundedLinesEx(b.rect, 0.16f, 8, 1.4f,
        chosen ? GREEN_UI : enabled ? Color{109, 133, 161, 255} : Color{60, 71, 88, 255});
    text(font, b.label, b.rect.x + 14, b.rect.y + 10, 20,
         enabled ? LIGHT : Color{112, 123, 141, 255});
}

Mode modeFor(Action a) {
    if (a == Action::Move) return Mode::Move;
    if (a == Action::Attack) return Mode::Attack;
    if (a == Action::Ability) return Mode::Ability;
    if (a == Action::Transfer) return Mode::Transfer;
    return Mode::None;
}

bool modeIs(Mode m, Action action) { return m != Mode::None && m == modeFor(action); }

const char* modeInstruction(Mode mode) {
    switch (mode) {
        case Mode::Move: return "MOVE: click a green square";
        case Mode::Attack: return "ATTACK: click a yellow enemy";
        case Mode::Ability: return "ABILITY: click a highlighted target";
        case Mode::Transfer: return "TRANSFER: click a highlighted ally";
        case Mode::None: return "Choose an action on the right";
    }
    return "";
}

void drawCharacter(Character& c, Vector2 pos, bool selected, Texture2D sprites) {
    if (selected) {
        DrawCircleV(pos, 33, Fade(YELLOW_UI, 0.2f));
        DrawCircleLines(static_cast<int>(pos.x), static_cast<int>(pos.y), 34, YELLOW_UI);
    }
    if (sprites.id) {
        const int col = c.getType() == "Warrior" ? 0 : c.getType() == "Archer" ? 1 : 2;
        const int row = c.getOwnerId() == 1 ? 0 : 1;
        DrawTexturePro(sprites, Rectangle{static_cast<float>(col * 512),
                                          static_cast<float>(row * 512), 512, 512},
                       Rectangle{pos.x - 34, pos.y - 40, 68, 68}, Vector2{0, 0}, 0, WHITE);
    } else {
        DrawCircleV(pos, 24, c.getOwnerId() == 1 ? BLUE_TEAM : RED_TEAM);
        const std::string label = c.getType().substr(0, 1);
        DrawText(label.c_str(), static_cast<int>(pos.x - 10), static_cast<int>(pos.y - 14), 27, WHITE);
    }
    const float fraction = static_cast<float>(c.getHealth()) / std::max(1, c.getMaxHealth());
    DrawRectangle(static_cast<int>(pos.x - 27), static_cast<int>(pos.y + 28), 54, 6,
                  Color{72, 82, 103, 255});
    DrawRectangle(static_cast<int>(pos.x - 27), static_cast<int>(pos.y + 28),
                  static_cast<int>(fraction * 54), 6, GREEN_UI);
}

void addFloat(std::vector<FloatingNumber>& effects, const Character& c,
              int oldHp, const std::string& prefix = "") {
    const int diff = c.getHealth() - oldHp;
    if (diff == 0) return;
    const std::string number = diff > 0 ? "+" + std::to_string(diff) : std::to_string(diff);
    effects.push_back(FloatingNumber{c.getPosition(), prefix + number,
                                   diff > 0 ? GREEN_UI : Color{255, 121, 110, 255}, 0.0f, 1.3f});
}

void drawTutorial(Font font) {
    const Rectangle cover{0, 0, static_cast<float>(WIDTH), static_cast<float>(HEIGHT)};
    DrawRectangleRec(cover, Fade(BG, 0.83f));
    const Rectangle dialog{168, 110, 765, 570};
    DrawRectangleRounded(dialog, 0.04f, 12, Color{28, 41, 60, 255});
    DrawRectangleRoundedLinesEx(dialog, 0.04f, 12, 2.0f, YELLOW_UI);
    text(font, "HOW TO PLAY", 213, 150, 34, YELLOW_UI);
    const char* steps[] = {
        "1. BLUE and RED take alternating turns; one unit acts each turn.",
        "2. Select your unit, then MOVE to any glowing green square.",
        "3. Moving is optional. Choose ONE action to end your turn.",
        "4. Attacks need an enemy within range; yellow outlines show targets.",
        "5. DEFEND and SHIELD protect against a FUTURE enemy attack.",
        "6. POTIONS heal 30 HP after damage; the Mage can heal 20 HP.",
        "7. Eliminate all three opposing units to win the match."
    };
    for (int i = 0; i < 7; ++i) {
        paragraph(font, steps[i], 216, 213 + static_cast<float>(i * 48), 671, 19,
                  23, LIGHT, 2);
    }
    const Rectangle start{338, 601, 421, 51};
    DrawRectangleRounded(start, 0.19f, 8, Color{18, 110, 102, 255});
    text(font, "START PLAYING", 454, 612, 23, WHITE);
    text(font, "Press H anytime to reopen this guide", 377, 570, 17, MUTED);
}

} // namespace

int main() {
    InitWindow(WIDTH, HEIGHT, "Battle for the Kingdom - Visual Edition");
    SetTargetFPS(60);
    Font font = loadFont();
    const bool ownsFont = font.texture.id != GetFontDefault().texture.id;
    const Texture2D sprites = LoadTexture("visual/assets/units.png");

    std::unique_ptr<Game> game = std::make_unique<Game>();
    game->initialize();
    Mode mode = Mode::None;
    bool showTutorial = true;
    MoveAnimation anim;
    std::vector<FloatingNumber> effects;
    std::string message = "Select a blue unit, move if needed, then choose an action.";

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_N)) {
            game = std::make_unique<Game>();
            game->initialize();
            mode = Mode::None;
            anim.active = false;
            effects.clear();
            showTutorial = true;
            message = "New game started.";
        }
        if (IsKeyPressed(KEY_H)) showTutorial = !showTutorial;
        Game& g = *game;
        const float dt = GetFrameTime();
        if (anim.active) {
            anim.elapsed += dt;
            if (anim.elapsed >= 0.28f) anim.active = false;
        }
        for (auto& fx : effects) fx.elapsed += dt;
        effects.erase(std::remove_if(effects.begin(), effects.end(),
                    [](const FloatingNumber& fx) { return fx.elapsed >= fx.duration; }), effects.end());

        if (showTutorial) {
            if (pressed(Rectangle{338, 601, 421, 51}) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                showTutorial = false;
            }
        } else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !g.isGameOver()) {
            Vector2 mouse = GetMousePosition();
            if (mouse.x >= BOARD_X && mouse.x < BOARD_X + 8 * CELL &&
                mouse.y >= BOARD_Y && mouse.y < BOARD_Y + 8 * CELL) {
                const int row = (static_cast<int>(mouse.y) - BOARD_Y) / CELL;
                const int col = (static_cast<int>(mouse.x) - BOARD_X) / CELL;
                Position p(row, col);
                Character* clicked = g.getBattlefield().getCharacterAt(p);
                try {
                    if (!g.getActiveCharacter()) {
                        if (!clicked || !clicked->isAlive() || clicked->getOwnerId() != g.getCurrentPlayer().getId()) {
                            message = "Select a living character belonging to the current player.";
                        } else {
                            const auto& units = g.getCurrentPlayer().getCharacters();
                            for (size_t i = 0; i < units.size(); ++i) {
                                if (units[i].get() == clicked) {
                                    g.selectCharacter(static_cast<int>(i));
                                    mode = Mode::None;
                                    message = clicked->getName() + " selected. MOVE or choose an action.";
                                    break;
                                }
                            }
                        }
                    } else if (mode == Mode::Move) {
                        Character* unit = g.getActiveCharacter();
                        const Position from = unit->getPosition();
                        g.moveActiveCharacter(p);
                        if (from != p) anim = MoveAnimation{unit, from, p, 0.0f, true};
                        mode = Mode::None;
                        message = "Movement complete. Choose ONE action to end your turn.";
                    } else if (mode == Mode::Attack) {
                        if (!clicked) { message = "No character there. Click a yellow-highlighted enemy."; }
                        else {
                            const int before = clicked->getHealth();
                            g.attackWithActiveCharacter(*clicked);
                            addFloat(effects, *clicked, before);
                            mode = Mode::None;
                            message = "Attack completed. Other player's turn.";
                        }
                    } else if (mode == Mode::Ability) {
                        if (!clicked) { message = "Choose a highlighted target for your ability."; }
                        else {
                            const int before = clicked->getHealth();
                            g.useActiveSpecialAbility(clicked);
                            addFloat(effects, *clicked, before);
                            mode = Mode::None;
                            message = "Ability used. Other player's turn.";
                        }
                    } else if (mode == Mode::Transfer) {
                        if (!clicked) { message = "Click a nearby friendly character."; }
                        else {
                            g.transferActiveCharacterItem(0, *clicked);
                            mode = Mode::None;
                            message = "Item transferred. Other player's turn.";
                        }
                    } else {
                        message = "Choose an action on the right. H opens the tutorial.";
                    }
                } catch (const std::exception& e) {
                    message = std::string("Not allowed: ") + e.what();
                }
            } else {
                for (const Button& b : BUTTONS) {
                    if (!CheckCollisionPointRec(mouse, b.rect)) continue;
                    const ActionState availability = actionState(g, b.action);
                    if (!availability.enabled) {
                        message = availability.reason;
                        break;
                    }
                    if (b.action == Action::Move || b.action == Action::Attack ||
                        b.action == Action::Transfer ||
                        (b.action == Action::Ability && g.getActiveCharacter()->getType() != "Warrior")) {
                        mode = modeFor(b.action);
                        message = explanation(b.action, g.getActiveCharacter());
                    } else {
                        try {
                            Character* unit = g.getActiveCharacter();
                            if (b.action == Action::Ability) {
                                g.useActiveSpecialAbility(nullptr);
                                message = "Shield activated. Other player's turn.";
                            } else if (b.action == Action::Potion) {
                                const int before = unit->getHealth();
                                g.useActiveCharacterItem(0);
                                addFloat(effects, *unit, before);
                                message = "Potion restored health. Other player's turn.";
                            } else if (b.action == Action::Defend) {
                                g.defendWithActiveCharacter();
                                message = "Defending against the next hit. Other player's turn.";
                            } else if (b.action == Action::Pass) {
                                g.passTurn();
                                message = "Passed. Other player's turn.";
                            } else if (b.action == Action::Cancel) {
                                message = "Target selection cancelled.";
                            }
                            mode = Mode::None;
                        } catch (const std::exception& e) {
                            message = std::string("Not allowed: ") + e.what();
                        }
                    }
                    break;
                }
            }
        }

        const Character* unit = g.getActiveCharacter();
        const bool selected = unit != nullptr;
        const Color turnColor = g.getCurrentPlayer().getId() == 1 ? Color{147, 197, 253, 255} : Color{252, 165, 165, 255};

        BeginDrawing();
        ClearBackground(BG);
        text(font, "BATTLE FOR THE KINGDOM", 45, 27, 31, YELLOW_UI);
        text(font, "VISUAL EDITION  |  H: help  |  N: new game  |  ESC: close", 48, 72, 16, MUTED);
        text(font, "Turn " + std::to_string(g.getTurnNumber()) + "  |  Player " +
                   std::to_string(g.getCurrentPlayer().getId()), SIDE_X, 30, 27, turnColor);
        // The game allows an optional move followed by exactly one action.
        text(font, selected ? (g.hasMoved() ? "SELECT > MOVED > ACTION > END" : "SELECT > MOVE? > ACTION > END")
                            : "SELECT > MOVE? > ACTION > END", SIDE_X, 81, 15, YELLOW_UI);

        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                const Position p(row, col);
                const Rectangle rect = tileRect(row, col);
                Color cellColor = (row + col) % 2 == 0 ? Color{70, 85, 106, 255} : Color{51, 66, 87, 255};
                if (g.getBattlefield().isObstacle(p)) cellColor = Color{91, 65, 46, 255};
                DrawRectangleRec(rect, cellColor);
                DrawRectangleLinesEx(rect, 1.0f, Color{29, 42, 62, 255});
                if (unit && !g.hasMoved() && g.getBattlefield().canMove(*unit, p) && p != unit->getPosition()) {
                    // Green destinations remain discoverable even before the Move button is clicked.
                    DrawRectangleRec(rect, Fade(GREEN_UI, mode == Mode::Move ? 0.36f : 0.13f));
                    DrawRectangleLinesEx(Rectangle{rect.x + 3, rect.y + 3, rect.width - 6, rect.height - 6},
                        mode == Mode::Move ? 3.0f : 1.4f, Fade(GREEN_UI, mode == Mode::Move ? 1.0f : 0.55f));
                }
                Character* target = g.getBattlefield().getCharacterAt(p);
                if (unit && target && target->isAlive()) {
                    const bool normal = target != unit && target->getOwnerId() != unit->getOwnerId() && attackable(g, *unit, *target);
                    const bool special = abilityTargetValid(g, *unit, *target);
                    const bool transfer = mode == Mode::Transfer && target->getOwnerId() == unit->getOwnerId() &&
                                          target->getInventory().isFull() == false &&
                                          unit->getPosition().distanceTo(p) == 1;
                    if (normal || (mode == Mode::Ability && special) || transfer) {
                        const Color outline = transfer ? GREEN_UI : (mode == Mode::Ability && special) ? Color{147, 197, 253, 255} : YELLOW_UI;
                        DrawRectangleLinesEx(Rectangle{rect.x + 3, rect.y + 3, rect.width - 6, rect.height - 6}, 3.2f, outline);
                        DrawRectangleRec(rect, Fade(outline, 0.16f));
                    }
                }
                if (g.getBattlefield().isObstacle(p)) {
                    DrawRectangle(static_cast<int>(rect.x + 20), static_cast<int>(rect.y + 20), 35, 35,
                                  Color{161, 98, 7, 255});
                    text(font, "X", rect.x + 28, rect.y + 22, 27, WHITE);
                }
            }
        }

        for (int player = 0; player < 2; ++player) {
            for (const auto& ptr : g.getPlayer(player).getCharacters()) {
                Character* character = ptr.get();
                if (!character->isAlive() || (anim.active && anim.unit == character)) continue;
                drawCharacter(*character, center(character->getPosition()), character == unit, sprites);
            }
        }
        if (anim.active && anim.unit && anim.unit->isAlive()) {
            const float t = std::clamp(anim.elapsed / 0.28f, 0.0f, 1.0f);
            const float eased = t * t * (3.0f - 2.0f * t);
            Vector2 a = center(anim.from), b = center(anim.to);
            drawCharacter(*anim.unit, Vector2{a.x + (b.x - a.x) * eased,
                                              a.y + (b.y - a.y) * eased}, false, sprites);
        }
        for (const auto& fx : effects) {
            Vector2 p = center(fx.square);
            p.y -= 32.0f + fx.elapsed * 38.0f;
            const Vector2 dimensions = MeasureTextEx(font, fx.text.c_str(), 26, 0.6f);
            const Color tint = Fade(fx.color, 1.0f - fx.elapsed / fx.duration);
            text(font, fx.text, p.x - dimensions.x * 0.5f, p.y, 26, tint);
        }
        text(font, "BLUE = PLAYER 1", 53, 734, 17, Color{147, 197, 253, 255});
        text(font, "RED = PLAYER 2", 244, 734, 17, Color{252, 165, 165, 255});
        text(font, "X = OBSTACLE", 447, 734, 17, MUTED);

        DrawRectangleRounded(Rectangle{SIDE_X, 117, SIDE_W, 183}, 0.08f, 10, PANEL);
        text(font, "Selected unit", SIDE_X + 15, 127, 21, YELLOW_UI);
        if (unit) {
            text(font, unit->getName(), SIDE_X + 15, 161, 27, LIGHT);
            text(font, "HP " + std::to_string(unit->getHealth()) + "/" + std::to_string(unit->getMaxHealth()) +
                       "    ATK " + std::to_string(unit->getAttackStrength()) + "    MOVE " +
                       std::to_string(unit->getMovementRange()), SIDE_X + 15, 204, 18, LIGHT);
            text(font, "POTIONS / ITEMS: " + std::to_string(unit->getInventory().getItemCount()),
                 SIDE_X + 15, 240, 19, MUTED);
            std::string status;
            if (unit->isDefending()) status = "Defending: next hit -25%";
            if (const auto* warrior = dynamic_cast<const Warrior*>(unit)) {
                if (warrior->isShieldActive()) status = "Shield: next hit -50%";
            }
            if (const auto* archer = dynamic_cast<const Archer*>(unit)) {
                status = "Power Shot cooldown: " + std::to_string(archer->getPowerShotCooldown());
            }
            if (const auto* mage = dynamic_cast<const Mage*>(unit)) {
                status = "Heal charges: " + std::to_string(mage->getHealsRemaining());
            }
            if (!status.empty()) text(font, status, SIDE_X + 15, 272, 16, GREEN_UI);
        } else {
            text(font, g.isGameOver() ? "Match complete" : "Click a friendly unit", SIDE_X + 15, 176, 23, LIGHT);
            text(font, "Move closer to fight!", SIDE_X + 15, 220, 18, MUTED);
        }
        text(font, "ACTIONS", SIDE_X + 11, 305, 18, YELLOW_UI);
        for (const Button& b : BUTTONS) {
            const ActionState a = actionState(g, b.action);
            drawButton(font, b, a.enabled, modeIs(mode, b.action));
        }
        text(font, modeInstruction(mode), SIDE_X + 7, 603, 18, YELLOW_UI);
        DrawRectangleRounded(Rectangle{SIDE_X, 644, SIDE_W, 119}, 0.08f, 10, PANEL);

        // Hover displays help, including the exact reason a control is unavailable.
        const Button* hovered = nullptr;
        if (!showTutorial) {
            for (const Button& b : BUTTONS) {
                if (CheckCollisionPointRec(GetMousePosition(), b.rect)) { hovered = &b; break; }
            }
        }
        if (hovered) {
            const ActionState state = actionState(g, hovered->action);
            const std::string explanationText = explanation(hovered->action, unit);
            const std::string help = state.enabled ? explanationText : state.reason + " " + explanationText;
            paragraph(font, help, SIDE_X + 13, 657, SIDE_W - 24, 16, 22, LIGHT, 4);
        } else {
            paragraph(font, message, SIDE_X + 13, 657, SIDE_W - 24, 17, 23, LIGHT, 4);
        }
        if (g.isGameOver()) {
            DrawRectangle(BOARD_X, 315, CELL * 8, 150, Fade(BG, 0.92f));
            text(font, "PLAYER " + std::to_string(g.getWinnerId()) + " WINS!", BOARD_X + 105, 341, 34, YELLOW_UI);
            text(font, "Press N for a new game", BOARD_X + 140, 402, 23, LIGHT);
        }
        if (showTutorial) drawTutorial(font);
        EndDrawing();
    }

    if (sprites.id) UnloadTexture(sprites);
    if (ownsFont) UnloadFont(font);
    CloseWindow();
    return 0;
}
