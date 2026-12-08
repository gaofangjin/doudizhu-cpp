#pragma once
#include "Card.h"
#include <vector>

enum class GameState { WAITING, DEALING, CALLING_LANDLORD, PLAYING, SETTLING };
enum class ActionType { CALL, PASS_CALL, PLAY, PASS_PLAY };

struct PlayerAction {
    ActionType type = ActionType::PASS_PLAY;
    std::vector<Card> cards;
    int player = -1;
};

class GameController {
public:
    GameState state = GameState::WAITING;
    std::vector<Card> hands[3];
    std::vector<Card> bottom;
    std::vector<Card> lastPlay;
    int currentPlayer = 0;
    int lastPlayer = -1;
    int passCount = 0;
    int landlord = -1;
    int callIndex = 0;
    int winner = -1;

    void startNewGame();
    void onPlayerAction(const PlayerAction& a);
    bool hasCards(int player, const std::vector<Card>& cards) const;
    void removeFromHand(int player, const std::vector<Card>& cards);

private:
    void handleCall(const PlayerAction& a);
    void handlePlay(const PlayerAction& a);
};
