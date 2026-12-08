#pragma once
#include "Card.h"
#include <vector>

enum class PatternType {
    INVALID,
    SINGLE,
    PAIR,
    TRIPLE,
    TRIPLE_WITH_SINGLE,
    TRIPLE_WITH_PAIR,
    STRAIGHT,
    STRAIGHT_PAIR,
    PLANE,              // 裸飞机（如 333444）
    PLANE_WITH_SINGLE,  // 飞机带单（如 33344456）
    PLANE_WITH_PAIR,    // 飞机带对（如 3334445566）
    BOMB,
    ROCKET
};

struct CardPattern {
    PatternType type = PatternType::INVALID;
    Rank mainRank = Rank::THREE;
    int length = 0;
};

CardPattern identifyPattern(const std::vector<Card>& cards);
bool canBeat(const std::vector<Card>& cards, const std::vector<Card>& last);