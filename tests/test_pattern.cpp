#include <cassert>
#include <iostream>
#include "Pattern.h"

void runTests() {
    // ==================== 1. 基础牌型 ====================
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE } }).type == PatternType::SINGLE);
    assert(identifyPattern({ { Rank::FOUR, Suit::SPADE },{ Rank::FOUR, Suit::HEART } }).type == PatternType::PAIR);
    assert(identifyPattern({ { Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::FIVE, Suit::CLUB } }).type == PatternType::TRIPLE);

    // 三带一 / 三带一对
    assert(identifyPattern({ { Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::THREE, Suit::SPADE } }).type == PatternType::TRIPLE_WITH_SINGLE);
    assert(identifyPattern({ { Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART } }).type == PatternType::TRIPLE_WITH_PAIR);

    // 炸弹和王炸
    assert(identifyPattern({ { Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::FIVE, Suit::DIAMOND } }).type == PatternType::BOMB);
    assert(identifyPattern({ { Rank::SMALL_JOKER, Suit::JOKER },{ Rank::BIG_JOKER, Suit::JOKER } }).type == PatternType::ROCKET);

    // ==================== 2. 顺子 ====================
    // 合法顺子 (34567)
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::SIX, Suit::DIAMOND },{ Rank::SEVEN, Suit::SPADE } }).type == PatternType::STRAIGHT);
    // 非法顺子（不连续）
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::SIX, Suit::DIAMOND },{ Rank::EIGHT, Suit::SPADE } }).type == PatternType::INVALID);
    // 非法顺子（含2）
    assert(identifyPattern({ { Rank::TEN, Suit::SPADE },{ Rank::JACK, Suit::HEART },{ Rank::QUEEN, Suit::CLUB },{ Rank::KING, Suit::DIAMOND },{ Rank::ACE, Suit::SPADE },{ Rank::TWO, Suit::HEART } }).type == PatternType::INVALID);

    // ==================== 3. 连对 ====================
    // 合法连对 (334455)
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART },{ Rank::FOUR, Suit::CLUB },{ Rank::FOUR, Suit::DIAMOND },{ Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART } }).type == PatternType::STRAIGHT_PAIR);
    // 非法连对（不连续）
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART },{ Rank::FOUR, Suit::CLUB },{ Rank::FOUR, Suit::DIAMOND },{ Rank::SIX, Suit::SPADE },{ Rank::SIX, Suit::HEART } }).type == PatternType::INVALID);

    // ==================== 4. 飞机 ====================
    // 合法裸飞机 (333444，共6张)
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART },{ Rank::THREE, Suit::CLUB },{ Rank::FOUR, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FOUR, Suit::CLUB } }).type == PatternType::PLANE);

    // 合法飞机带单 (333444 + 5 + 6，共8张)
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART },{ Rank::THREE, Suit::CLUB },{ Rank::FOUR, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FOUR, Suit::CLUB },{ Rank::FIVE, Suit::SPADE },{ Rank::SIX, Suit::HEART } }).type == PatternType::PLANE_WITH_SINGLE);

    // 合法飞机带对 (333444 + 55 + 66，共10张)
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART },{ Rank::THREE, Suit::CLUB },{ Rank::FOUR, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FOUR, Suit::CLUB },{ Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::SIX, Suit::SPADE },{ Rank::SIX, Suit::HEART } }).type == PatternType::PLANE_WITH_PAIR);

    // 非法飞机 (333444 + 5 + 6 + 7，共9张，不符合带单/带对规则)
    assert(identifyPattern({ { Rank::THREE, Suit::SPADE },{ Rank::THREE, Suit::HEART },{ Rank::THREE, Suit::CLUB },{ Rank::FOUR, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FOUR, Suit::CLUB },{ Rank::FIVE, Suit::SPADE },{ Rank::SIX, Suit::SPADE },{ Rank::SEVEN, Suit::HEART } }).type == PatternType::INVALID);

    // ==================== 5. 比大小逻辑 ====================
    // 单张比较
    assert(canBeat({ { Rank::FOUR, Suit::SPADE } }, { { Rank::THREE, Suit::HEART } }) == true);
    assert(canBeat({ { Rank::THREE, Suit::SPADE } }, { { Rank::FOUR, Suit::HEART } }) == false);

    // 炸弹压普通牌 (4个5压单张2)
    assert(canBeat({ { Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::FIVE, Suit::DIAMOND } },
        { { Rank::TWO, Suit::SPADE } }) == true);

    // 王炸压炸弹
    assert(canBeat({ { Rank::SMALL_JOKER, Suit::JOKER },{ Rank::BIG_JOKER, Suit::JOKER } },
        { { Rank::FIVE, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::FIVE, Suit::DIAMOND } }) == true);

    // 长度不同的顺子不能比 (6张顺子 vs 5张顺子，即便6张的大，也不能出)
    assert(canBeat({ { Rank::THREE, Suit::SPADE },{ Rank::FOUR, Suit::HEART },{ Rank::FIVE, Suit::CLUB },{ Rank::SIX, Suit::DIAMOND },{ Rank::SEVEN, Suit::SPADE },{ Rank::EIGHT, Suit::HEART } },
        { { Rank::FOUR, Suit::SPADE },{ Rank::FIVE, Suit::HEART },{ Rank::SIX, Suit::CLUB },{ Rank::SEVEN, Suit::DIAMOND },{ Rank::EIGHT, Suit::SPADE } }) == false);

    std::cout << "All pattern tests passed successfully!\n";
}

int main() {
    runTests();
    return 0;
}