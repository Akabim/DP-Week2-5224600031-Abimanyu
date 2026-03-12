#ifndef GAMESESSION_H
#define GAMESESSION_H

#include "Character.h"
#include "CardDealer.h"
#include "DamageCalculator.h"

class GameSession {
public:
    GameSession();
    void StartGame();

private:
    void DealCards();
    void PlayerTurn();
    void BotTurn();
    void ResolveDamage();
    void CheckOutcome();
    bool IsGameOver() const;

    Character player_;
    Character bot_;
    CardDealer dealer_;
    DamageCalculator calculator_;

    Hand playerHand_;
    Hand botHand_;
    int round_;
};

#endif
