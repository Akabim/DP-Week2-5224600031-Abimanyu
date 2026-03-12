#include "GameSession.h"
#include <iostream>

GameSession::GameSession()
    : player_("Player", 100, 10),
      bot_("Bot", 80, 8),
      playerHand_({0, 1}),
      botHand_({0, 1}),
      round_(1) {}

void GameSession::StartGame() {
    std::cout << "=== CARD BATTLE START ===" << std::endl;

    while (!IsGameOver()) {
        std::cout << "\n--- Round " << round_ << " ---" << std::endl;

        DealCards();       // Phase 1: Deal cards to both sides
        PlayerTurn();      // Phase 2: Player selects cards
        BotTurn();         // Phase 3: Bot selects cards
        ResolveDamage();   // Phase 4: Calculate and apply damage
        CheckOutcome();    // Phase 5: Check win/lose condition

        round_++;
    }

    std::cout << "\n=== CARD BATTLE END ===" << std::endl;
}

void GameSession::DealCards() {
    playerHand_ = dealer_.DealHand();
    botHand_ = dealer_.DealHand();

    std::cout << "[DEAL] " << player_.GetName()
              << " got poker(" << playerHand_.pokerValue << ")"
              << " tarot(x" << playerHand_.tarotMultiplier << ")" << std::endl;

    std::cout << "[DEAL] " << bot_.GetName()
              << " got poker(" << botHand_.pokerValue << ")"
              << " tarot(x" << botHand_.tarotMultiplier << ")" << std::endl;
}

void GameSession::PlayerTurn() {
    int damage = calculator_.Calculate(playerHand_);
    std::cout << "[PLAYER] attacks with damage: " << damage << std::endl;
    bot_.TakeDamage(damage);
}

void GameSession::BotTurn() {
    int damage = calculator_.Calculate(botHand_);
    std::cout << "[BOT] attacks with damage: " << damage << std::endl;
    player_.TakeDamage(damage);
}

void GameSession::ResolveDamage() {
    std::cout << "[STATE] " << player_.GetName() << " HP: " << player_.GetHP()
              << " | " << bot_.GetName() << " HP: " << bot_.GetHP() << std::endl;
}

void GameSession::CheckOutcome() {
    if (!bot_.IsAlive()) {
        std::cout << "[RESULT] Player wins!" << std::endl;
    }
    if (!player_.IsAlive()) {
        std::cout << "[RESULT] Bot wins!" << std::endl;
    }
}

bool GameSession::IsGameOver() const {
    return !player_.IsAlive() || !bot_.IsAlive();
}
