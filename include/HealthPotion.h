#ifndef HEALTH_POTION_H
#define HEALTH_POTION_H

#include "Item.h"
#include <string>

class HealthPotion : public Item {
public:
    std::string getName() const override;
    void use(Character& target) override;

private:
    static constexpr int HEAL_AMOUNT = 30;
};

#endif
