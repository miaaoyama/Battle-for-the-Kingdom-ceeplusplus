#ifndef TEST_STUB_CHARACTER_H
#define TEST_STUB_CHARACTER_H

class Character {
public:
    virtual ~Character() = default;

    virtual int getOwnerId() const {
        return 1;
    }

    virtual bool isAlive() const {
        return true;
    }
};

#endif
