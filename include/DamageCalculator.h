#ifndef DAMAGECALCULATOR_H
#define DAMAGECALCULATOR_H

#include "CardDealer.h"

class DamageCalculator {
public:
    int Calculate(const Hand& hand) const;
};

#endif
