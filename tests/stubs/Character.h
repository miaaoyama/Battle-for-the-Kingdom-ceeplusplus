#ifndef TEST_STUB_CHARACTER_H
#define TEST_STUB_CHARACTER_H

class Character {
private:
    int ownerId;
    bool alive;
    int beginTurnCalls = 0;
    int endTurnCalls = 0;
    int defendCalls = 0;

public:
    explicit Character(int ownerId = 1)
        : ownerId(ownerId), alive(true) {}

    virtual ~Character() = default;

    virtual int getOwnerId() const {
        return ownerId;
    }

    virtual bool isAlive() const {
        return alive;
    }

    virtual void beginTurn() { ++beginTurnCalls; }
    virtual void endTurn() { ++endTurnCalls; }
    int getBeginTurnCalls() const { return beginTurnCalls; }
    int getEndTurnCalls() const { return endTurnCalls; }

    virtual void defend() {
        ++defendCalls;
    }
    int getDefendCalls() const {
        return defendCalls;
    }

    void eliminate() {
        alive = false;
    }
};

#endif
