#ifndef ITEM_H
#define ITEM_H

#include <string>

class Character;

class Item {
public:
    virtual ~Item() = default;
    virtual std::string getName() const = 0;
    virtual void use(Character& target) = 0;
};

#endif
