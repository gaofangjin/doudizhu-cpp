#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <windows.h>
#include "GameController.h"
#include "Pattern.h"

static GameController g_ctrl;

// 判断叫不叫地主
PlayerAction aiCall(int player) {
    for (auto& c : g_ctrl.hands[player]) {
        if (c.rank == Rank::BIG_JOKER || c.rank == Rank::SMALL_JOKER || c.rank == Rank::TWO)
            return { ActionType::CALL,{}, player };
    }
    return { ActionType::PASS_CALL,{}, player };
}

// 核心提示/出牌逻辑（AI 和 玩家提示共用）
PlayerAction suggestPlay(int player) {
    auto& hand = g_ctrl.hands[player];
    auto& last = g_ctrl.lastPlay;

    // 1. 自由出牌：优先出最小的单张
    if (last.empty()) {
        if (!hand.empty()) return { ActionType::PLAY,{ hand[0] }, player };
        return { ActionType::PASS_PLAY,{}, player };
    }

    CardPattern lastPattern = identifyPattern(last);

    // 统计手牌中每种点数的数量
    std::map<Rank, int> counts;
    for (auto& c : hand) counts[c.rank]++;

    // 2. 定向寻找同牌型压制
    if (lastPattern.type == PatternType::SINGLE) {
        for (auto& c : hand) {
            if (canBeat({ c }, last)) return { ActionType::PLAY,{ c }, player };
        }
    }
    else if (lastPattern.type == PatternType::PAIR) {
        for (auto& kv : counts) {
            if (kv.second >= 2 && static_cast<int>(kv.first) > static_cast<int>(lastPattern.mainRank)) {
                std::vector<Card> p;
                for (auto& c : hand) { if (c.rank == kv.first) p.push_back(c); if (p.size() == 2) break; }
                if (canBeat(p, last)) return { ActionType::PLAY, p, player };
            }
        }
    }
    else if (lastPattern.type == PatternType::TRIPLE || lastPattern.type == PatternType::TRIPLE_WITH_SINGLE) {
        for (auto& kv : counts) {
            if (kv.second >= 3 && static_cast<int>(kv.first) > static_cast<int>(lastPattern.mainRank)) {
                std::vector<Card> p;
                // 先找出三张
                for (auto& c : hand) { if (c.rank == kv.first) p.push_back(c); if (p.size() == 3) break; }

                // 如果是三带一，还要再找一张单牌带上
                if (lastPattern.type == PatternType::TRIPLE_WITH_SINGLE) {
                    for (auto& c : hand) {
                        if (c.rank != kv.first) { p.push_back(c); break; }
                    }
                }
                if (canBeat(p, last)) return { ActionType::PLAY, p, player };
            }
        }
    }
    else if (lastPattern.type == PatternType::STRAIGHT) {
        // 找顺子：起点从 3 开始，一直到 A (14)
        for (int startRank = 3; startRank <= 14 - lastPattern.length + 1; ++startRank) {
            if (startRank + lastPattern.length - 1 > 14) break; // 顺子最大到 A，不能包含 2
            std::vector<Card> p;
            bool ok = true;
            for (int r = startRank; r < startRank + lastPattern.length; ++r) {
                Rank targetRank = static_cast<Rank>(r);
                auto it = std::find_if(hand.begin(), hand.end(), [&](const Card& c) { return c.rank == targetRank; });
                if (it != hand.end()) {
                    p.push_back(*it);
                }
                else {
                    ok = false; break;
                }
            }
            if (ok && canBeat(p, last)) return { ActionType::PLAY, p, player };
        }
    }

    // 3. 如果普通牌型压不住，找炸弹
    for (auto& kv : counts) {
        if (kv.second == 4) {
            std::vector<Card> b;
            for (auto& c : hand) { if (c.rank == kv.first) b.push_back(c); }
            if (canBeat(b, last)) return { ActionType::PLAY, b, player };
        }
    }

    // 4. 最后找王炸
    for (size_t i = 0; i + 1 < hand.size(); ++i) {
        if (hand[i].rank == Rank::SMALL_JOKER && hand[i + 1].rank == Rank::BIG_JOKER) {
            std::vector<Card> r = { hand[i], hand[i + 1] };
            if (canBeat(r, last)) return { ActionType::PLAY, r, player };
        }
    }

    // 5. 实在压不过
    return { ActionType::PASS_PLAY,{}, player };
}

PlayerAction aiPlay(int player) {
    if (player < 0 || player >= 3) return { ActionType::PASS_PLAY,{}, player };
    return suggestPlay(player);
}

// 打印玩家信息状态栏
void printStatus() {
    std::string role0 = (g_ctrl.landlord == 0) ? "地主" : "农民";
    std::string role1 = (g_ctrl.landlord == 1) ? "地主" : "农民";
    std::string role2 = (g_ctrl.landlord == 2) ? "地主" : "农民";

    std::cout << "========== 斗地主 ==========\n";
    std::cout << "玩家0 (你) [" << role0 << "]: " << g_ctrl.hands[0].size() << " 张牌\n";
    std::cout << "玩家1 (AI) [" << role1 << "]: " << g_ctrl.hands[1].size() << " 张牌\n";
    std::cout << "玩家2 (AI) [" << role2 << "]: " << g_ctrl.hands[2].size() << " 张牌\n";
    std::cout << "----------------------------\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    g_ctrl.startNewGame();

    while (g_ctrl.state != GameState::SETTLING) {
        int p = g_ctrl.currentPlayer;
        PlayerAction action;

        // 每次轮到新玩家，直接清屏
        system("cls");

        if (g_ctrl.state == GameState::CALLING_LANDLORD) {
            if (p == 0) {
                std::cout << "\n=== 叫地主阶段 ===\n你的手牌: ";
                printHand(g_ctrl.hands[0]);
                std::cout << "叫地主? (1=叫, 0=不叫): ";
                std::string line; std::getline(std::cin, line);
                action = { line == "1" ? ActionType::CALL : ActionType::PASS_CALL,{}, 0 };
            }
            else {
                action = aiCall(p);
                std::cout << "玩家 " << p << (action.type == ActionType::CALL ? " 叫地主\n" : " 不叫\n");
                Sleep(1000); // 停顿1秒
            }
        }
        else if (g_ctrl.state == GameState::PLAYING) {
            printStatus();

            if (p == 0) {
                std::cout << "\n=== 你的回合 ===\n";
                std::cout << "你的手牌: ";
                printHand(g_ctrl.hands[0]);

                if (!g_ctrl.lastPlay.empty()) {
                    std::cout << "上一手 (玩家" << g_ctrl.lastPlayer << "): ";
                    printHand(g_ctrl.lastPlay);
                }
                else {
                    std::cout << "自由出牌\n";
                }

                std::cout << "输入索引（空格分隔），'pass' 过牌，'hint' 提示: ";
                std::string line; std::getline(std::cin, line);

                if (line == "pass" || line == "PASS") {
                    if (g_ctrl.lastPlay.empty()) {
                        std::cout << "自由出牌不能过，请按回车重新出牌...\n";
                        std::getline(std::cin, line); continue;
                    }
                    action = { ActionType::PASS_PLAY,{}, 0 };
                }
                else if (line == "hint" || line == "HINT") {
                    PlayerAction hint = suggestPlay(0);
                    if (hint.type == ActionType::PLAY) {
                        std::cout << "\n[提示] 建议出牌: ";
                        printHand(hint.cards);
                    }
                    else {
                        std::cout << "\n[提示] 没有能压过的牌，建议输入 pass\n";
                    }
                    std::cout << "按回车键继续...";
                    std::getline(std::cin, line);
                    continue;
                }
                else {
                    std::istringstream iss(line);
                    std::vector<Card> chosen; int idx; bool ok = true;
                    while (iss >> idx) {
                        if (idx < 0 || idx >= (int)g_ctrl.hands[0].size()) { ok = false; break; }
                        chosen.push_back(g_ctrl.hands[0][idx]);
                    }
                    if (!ok || chosen.empty()) {
                        std::cout << "输入无效，按回车重新输入...\n";
                        std::getline(std::cin, line); continue;
                    }
                    action = { ActionType::PLAY, chosen, 0 };
                }
            }
            else {
                action = aiPlay(p);
                std::cout << "\n玩家 " << p << " ";
                if (action.type == ActionType::PLAY) {
                    std::cout << "出牌: "; printHand(action.cards);
                }
                else {
                    std::cout << "过牌\n";
                }
                Sleep(1000);
            }
        }

        g_ctrl.onPlayerAction(action);
    }

    system("cls");
    printStatus();
    std::cout << "\n=== 游戏结束 ===\n";
    if (g_ctrl.winner == 0) {
        std::cout << "你赢了！\n";
    }
    else if (g_ctrl.winner == g_ctrl.landlord) {
        std::cout << "地主 (玩家" << g_ctrl.landlord << ") 获胜！\n";
    }
    else {
        std::cout << "农民获胜！\n";
    }
    std::cout << "按回车退出...\n";
    std::cin.get();
    return 0;
}