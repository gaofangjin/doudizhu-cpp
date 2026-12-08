#include "Card.h"
#include <iostream>

std::string rankName(Rank r) {
    switch (r) {
    case Rank::THREE: return "3"; case Rank::FOUR: return "4";
    case Rank::FIVE: return "5"; case Rank::SIX: return "6";
    case Rank::SEVEN: return "7"; case Rank::EIGHT: return "8";
    case Rank::NINE: return "9"; case Rank::TEN: return "10";
    case Rank::JACK: return "J"; case Rank::QUEEN: return "Q";
    case Rank::KING: return "K"; case Rank::ACE: return "A";
    case Rank::TWO: return "2"; case Rank::SMALL_JOKER: return "SJ";
    case Rank::BIG_JOKER: return "BJ";
    }
    return "?";
}

char suitName(Suit s) {
    switch (s) {
    case Suit::SPADE: return 'S'; case Suit::HEART: return 'H';
    case Suit::CLUB: return 'C'; case Suit::DIAMOND: return 'D';
    case Suit::JOKER: return 'J';
    }
    return '?';
}

std::string cardName(const Card& c) {
    if (c.suit == Suit::JOKER) return rankName(c.rank);
    return rankName(c.rank) + suitName(c.suit);
}

void printHand(const std::vector<Card>& hand) {
    for (size_t i = 0; i < hand.size(); ++i) {
        std::cout << "[" << i << "]" << cardName(hand[i]) << " ";
    }
    std::cout << "\n";
}