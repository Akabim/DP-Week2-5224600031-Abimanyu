#ifndef CARDDEALER_H
#define CARDDEALER_H

struct Hand {
    int pokerValue;    // total poker card damage value
    int tarotMultiplier; // tarot multiplier (1 = no tarot)
};

class CardDealer {
public:
    Hand DealHand();
};

#endif
