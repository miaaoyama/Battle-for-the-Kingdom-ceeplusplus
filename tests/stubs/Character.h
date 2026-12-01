#ifndef TEST_STUB_CHARACTER_H
#define TEST_STUB_CHARACTER_H

class Character {
private:
    int ownerId;
    bool alive;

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

    void eliminate() {
        alive = false;
    }
};

#endif
