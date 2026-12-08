#pragma once
#include <string>
#include <vector>

enum class Rank {
    THREE = 3, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN,
    JACK, QUEEN, KING, ACE, TWO,
    SMALL_JOKER, BIG_JOKER
};

enum class Suit { SPADE, HEART, CLUB, DIAMOND, JOKER };

struct Card {
    Rank rank;
    Suit suit;
    bool operator<(const Card& o) const {
        return static_cast<int>(rank) < static_cast<int>(o.rank);
    }
    bool operator==(const Card& o) const {
        return rank == o.rank && suit == o.suit;
    }
};

std::string rankName(Rank r);
char suitName(Suit s);
std::string cardName(const Card& c);
void printHand(const std::vector<Card>& hand); 
