#include "CardDealer.h"
#include <cstdlib>
#include <iostream>

Hand CardDealer::DealHand() {
    Hand hand;

    // Random: 80% chance get 4 poker + 1 tarot, 20% chance get 5 poker
    bool hasTarot = (rand() % 5) != 0; // 4 out of 5 = tarot

    // Poker value: sum of 4 or 5 random cards (value 1-10 each)
    int cardCount = hasTarot ? 4 : 5;
    hand.pokerValue = 0;
    for (int i = 0; i < cardCount; i++) {
        hand.pokerValue += (rand() % 10) + 1;
    }

    // Tarot multiplier: 1x (no tarot) or 2x/3x (has tarot)
    if (hasTarot) {
        hand.tarotMultiplier = (rand() % 2) + 2; // 2 or 3
    } else {
        hand.tarotMultiplier = 1;
    }

    return hand;
}
