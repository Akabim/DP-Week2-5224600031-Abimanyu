#include "DamageCalculator.h"

int DamageCalculator::Calculate(const Hand& hand) const {
    return hand.pokerValue * hand.tarotMultiplier;
}
