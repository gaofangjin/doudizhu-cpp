#include "GameController.h"
#include "Pattern.h"
#include <algorithm>
#include <chrono>
#include <random>

void GameController::startNewGame() {
    state = GameState::DEALING;
    for (auto& h : hands) h.clear();
    bottom.clear(); lastPlay.clear();
    currentPlayer = 0; lastPlayer = -1; passCount = 0;
    landlord = -1; callIndex = 0; winner = -1;

    std::vector<Card> deck;
    deck.reserve(54);
    for (int s = 0; s < 4; ++s)
        for (int r = 3; r <= 15; ++r)
            deck.push_back({ static_cast<Rank>(r), static_cast<Suit>(s) });
    deck.push_back({ Rank::SMALL_JOKER, Suit::JOKER });
    deck.push_back({ Rank::BIG_JOKER, Suit::JOKER });

    std::mt19937 g(static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::shuffle(deck.begin(), deck.end(), g);

    for (int i = 0; i < 51; ++i) hands[i % 3].push_back(deck[i]);
    bottom.assign(deck.begin() + 51, deck.end());
    for (auto& h : hands) std::sort(h.begin(), h.end());

    state = GameState::CALLING_LANDLORD;
    currentPlayer = 0; callIndex = 0;
}

bool GameController::hasCards(int player, const std::vector<Card>& cards) const {
    std::vector<Card> tmp = hands[player];
    for (auto& c : cards) {
        auto it = std::find(tmp.begin(), tmp.end(), c);
        if (it == tmp.end()) return false;
        tmp.erase(it);
    }
    return true;
}

void GameController::removeFromHand(int player, const std::vector<Card>& cards) {
    for (auto& c : cards) {
        auto it = std::find(hands[player].begin(), hands[player].end(), c);
        if (it != hands[player].end()) hands[player].erase(it);
    }
}

void GameController::onPlayerAction(const PlayerAction& a) {
    if (a.player < 0 || a.player >= 3) return;

    if (a.player != currentPlayer) return;
    if (state == GameState::CALLING_LANDLORD) handleCall(a);
    else if (state == GameState::PLAYING) handlePlay(a);
}

void GameController::handleCall(const PlayerAction& a) {
    if (a.type == ActionType::CALL) {
        landlord = a.player;
        hands[landlord].insert(hands[landlord].end(), bottom.begin(), bottom.end());
        std::sort(hands[landlord].begin(), hands[landlord].end());
        currentPlayer = landlord; lastPlay.clear(); lastPlayer = -1; passCount = 0;
        state = GameState::PLAYING;
        return;
    }
    callIndex++;
    currentPlayer = (currentPlayer + 1) % 3;
    if (callIndex >= 3) startNewGame();
}

void GameController::handlePlay(const PlayerAction& a) {
    if (a.type == ActionType::PASS_PLAY) {
        if (lastPlay.empty()) return;
        passCount++;
        if (passCount >= 2) {
            int freePlayer = lastPlayer;
            lastPlay.clear(); lastPlayer = -1; passCount = 0;
            
            currentPlayer = (freePlayer >= 0 && freePlayer < 3) ? freePlayer : 0;
        }
        else {
            currentPlayer = (currentPlayer + 1) % 3;
        }
        return;
    }

    if (!hasCards(a.player, a.cards)) return;
    if (identifyPattern(a.cards).type == PatternType::INVALID) return;
    if (!canBeat(a.cards, lastPlay)) return;

    removeFromHand(a.player, a.cards);
    lastPlay = a.cards; lastPlayer = a.player; passCount = 0;
    currentPlayer = (currentPlayer + 1) % 3;

    if (hands[a.player].empty()) {
        winner = a.player;
        state = GameState::SETTLING;
    }
}