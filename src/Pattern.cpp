#include "Pattern.h"
#include <map>
#include <algorithm>
#include <vector>

CardPattern identifyPattern(const std::vector<Card>& cards) {
    CardPattern p;
    if (cards.empty()) return p;

    std::map<Rank, int> cnt;
    for (auto& c : cards) cnt[c.rank]++;

    int n = cards.size();

    // 1. 王炸 & 炸弹
    if (n == 2 && cnt.count(Rank::SMALL_JOKER) && cnt.count(Rank::BIG_JOKER)) {
        p.type = PatternType::ROCKET; p.mainRank = Rank::BIG_JOKER; return p;
    }
    if (n == 4 && cnt.size() == 1) {
        p.type = PatternType::BOMB; p.mainRank = cards[0].rank; return p;
    }

    // 2. 基础牌型
    if (n == 1) { p.type = PatternType::SINGLE; p.mainRank = cards[0].rank; return p; }
    if (n == 2 && cnt.size() == 1) { p.type = PatternType::PAIR; p.mainRank = cards[0].rank; return p; }
    if (n == 3 && cnt.size() == 1) { p.type = PatternType::TRIPLE; p.mainRank = cards[0].rank; return p; }

    // 3. 三带一 / 三带一对
    if (n == 4 && cnt.size() == 2) {
        for (auto& kv : cnt) if (kv.second == 3) { p.type = PatternType::TRIPLE_WITH_SINGLE; p.mainRank = kv.first; return p; }
    }
    if (n == 5 && cnt.size() == 2) {
        for (auto& kv : cnt) if (kv.second == 3) { p.type = PatternType::TRIPLE_WITH_PAIR; p.mainRank = kv.first; return p; }
    }

    // 排除 2 和王参与连续牌型
    bool has2OrJoker = false;
    for (auto& kv : cnt) {
        if (kv.first == Rank::TWO || kv.first == Rank::SMALL_JOKER || kv.first == Rank::BIG_JOKER) {
            has2OrJoker = true; break;
        }
    }

    if (!has2OrJoker) {
        // 4. 顺子
        if (n >= 5 && cnt.size() == n) {
            bool isStraight = true;
            auto it = cnt.begin();
            Rank prev = it->first; ++it;
            for (; it != cnt.end(); ++it) {
                if (static_cast<int>(it->first) != static_cast<int>(prev) + 1) { isStraight = false; break; }
                prev = it->first;
            }
            if (isStraight) { p.type = PatternType::STRAIGHT; p.mainRank = cnt.rbegin()->first; p.length = n; return p; }
        }

        // 5. 连对
        if (n >= 6 && n % 2 == 0 && cnt.size() == n / 2) {
            bool isPair = true;
            for (auto& kv : cnt) if (kv.second != 2) { isPair = false; break; }
            if (isPair) {
                bool isConsecutive = true;
                auto it = cnt.begin(); Rank prev = it->first; ++it;
                for (; it != cnt.end(); ++it) {
                    if (static_cast<int>(it->first) != static_cast<int>(prev) + 1) { isConsecutive = false; break; }
                    prev = it->first;
                }
                if (isConsecutive) { p.type = PatternType::STRAIGHT_PAIR; p.mainRank = cnt.rbegin()->first; p.length = cnt.size(); return p; }
            }
        }

        // 6. 裸飞机
        if (n >= 6 && n % 3 == 0 && cnt.size() == n / 3) {
            bool isTriple = true;
            for (auto& kv : cnt) if (kv.second != 3) { isTriple = false; break; }
            if (isTriple) {
                bool isConsecutive = true;
                auto it = cnt.begin(); Rank prev = it->first; ++it;
                for (; it != cnt.end(); ++it) {
                    if (static_cast<int>(it->first) != static_cast<int>(prev) + 1) { isConsecutive = false; break; }
                    prev = it->first;
                }
                if (isConsecutive) { p.type = PatternType::PLANE; p.mainRank = cnt.rbegin()->first; p.length = cnt.size(); return p; }
            }
        }
    }

    // 7. 飞机带单 / 飞机带对 (核心难点：剥离法)
    // 找出所有频次 >= 3 的点数
    std::vector<Rank> triples;
    for (auto& kv : cnt) {
        if (kv.second >= 3) triples.push_back(kv.first);
    }

    // 寻找连续的三张序列
    if (triples.size() >= 2) {
        for (size_t i = 0; i < triples.size(); ++i) {
            for (size_t j = i + 1; j < triples.size(); ++j) {
                if (static_cast<int>(triples[j]) != static_cast<int>(triples[j - 1]) + 1) break;

                int len = j - i + 1; // 飞机的长度

                // 检查飞机带单 (n = 4 * len)
                if (n == 4 * len) {
                    // 复制一份 count 用于扣除
                    auto temp = cnt;
                    for (size_t k = i; k <= j; ++k) temp[triples[k]] -= 3;

                    int singles = 0;
                    bool valid = true;
                    for (auto& kv : temp) {
                        if (kv.second == 0) continue;
                        if (kv.second == 1) singles++;
                        else { valid = false; break; } // 剩下的必须全是单张
                    }
                    if (valid && singles == len) {
                        p.type = PatternType::PLANE_WITH_SINGLE;
                        p.mainRank = triples[j];
                        p.length = len;
                        return p;
                    }
                }

                // 检查飞机带对 (n = 5 * len)
                if (n == 5 * len) {
                    auto temp = cnt;
                    for (size_t k = i; k <= j; ++k) temp[triples[k]] -= 3;

                    int pairs = 0;
                    bool valid = true;
                    for (auto& kv : temp) {
                        if (kv.second == 0) continue;
                        if (kv.second == 2) pairs++;
                        else { valid = false; break; } // 剩下的必须全是对子
                    }
                    if (valid && pairs == len) {
                        p.type = PatternType::PLANE_WITH_PAIR;
                        p.mainRank = triples[j];
                        p.length = len;
                        return p;
                    }
                }
            }
        }
    }

    return p; // INVALID
}

bool canBeat(const std::vector<Card>& cards, const std::vector<Card>& last) {
    if (last.empty()) return true;
    CardPattern a = identifyPattern(cards);
    CardPattern b = identifyPattern(last);

    if (a.type == PatternType::INVALID) return false;
    if (b.type == PatternType::ROCKET) return false;
    if (a.type == PatternType::ROCKET) return true;

    if (a.type == PatternType::BOMB && b.type != PatternType::BOMB) return true;
    if (a.type == PatternType::BOMB && b.type == PatternType::BOMB)
        return static_cast<int>(a.mainRank) > static_cast<int>(b.mainRank);

    if (a.type != b.type) return false;

    // 顺子/连对/飞机，长度必须一致
    if ((a.type == PatternType::STRAIGHT || a.type == PatternType::STRAIGHT_PAIR || a.type == PatternType::PLANE ||
        a.type == PatternType::PLANE_WITH_SINGLE || a.type == PatternType::PLANE_WITH_PAIR)
        && a.length != b.length) {
        return false;
    }

    return static_cast<int>(a.mainRank) > static_cast<int>(b.mainRank);
}