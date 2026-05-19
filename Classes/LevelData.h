#pragma once

#include "CardTypes.h"

#include <map>
#include <string>
#include <vector>

// 桌面牌压盖关系
struct CardCoverEdge {
    std::string upperCardId;
    std::string lowerCardId;
};

// 关卡配置数据。
struct LevelData {
    std::map<std::string, CardData> cards;
    std::vector<std::string> tableCardIds;
    std::vector<CardCoverEdge> coverEdges;

    std::string initialTopCardId;
    cocos2d::Vec2 topPilePosition;
    int nextTopZOrder = 100;

    // 当前 Demo 关卡。
    // 后续新增关卡时，优先新增类似 createLevel2() 的函数，避免改规则代码。
    static LevelData createDemoLevel() {
        LevelData level;

        level.topPilePosition = cocos2d::Vec2(650, 330);
        level.initialTopCardId = "C4_TOP";
        level.nextTopZOrder = 100;

        // 左侧桌面牌堆：D3 盖住 C3_L，C3_L 盖住 C4_L_BACK
        level.cards["C4_L_BACK"] = CardData{ "C4_L_BACK", CardSuit::Club, 4, CardArea::Table, cocos2d::Vec2(250, 1570), 10 };
        level.cards["C3_L"] = CardData{ "C3_L", CardSuit::Club, 3, CardArea::Table, cocos2d::Vec2(300, 1410), 20 };
        level.cards["D3"] = CardData{ "D3", CardSuit::Diamond, 3, CardArea::Table, cocos2d::Vec2(350, 1250), 30 };

        // 右侧桌面牌堆：S2 盖住 D5_R_MID，D5_R_MID 盖住 C6_R_TOP
        level.cards["C6_R_TOP"] = CardData{ "C6_R_TOP", CardSuit::Club, 6, CardArea::Table, cocos2d::Vec2(780, 1570), 10 };
        level.cards["D5_R_MID"] = CardData{ "D5_R_MID", CardSuit::Diamond, 5, CardArea::Table, cocos2d::Vec2(730, 1410), 20 };
        level.cards["S2"] = CardData{ "S2", CardSuit::Spade, 2, CardArea::Table, cocos2d::Vec2(680, 1250), 30 };

        // 手牌区 / 备用牌区。HA 用来把顶部牌变成 A，从而继续接 S2
        level.cards["C3_HAND"] = CardData{ "C3_HAND", CardSuit::Club, 3, CardArea::Hand, cocos2d::Vec2(250, 330), 10 };
        level.cards["HA"] = CardData{ "HA", CardSuit::Heart, 1, CardArea::Hand, cocos2d::Vec2(340, 330), 20 };

        // 手牌区顶部牌
        level.cards["C4_TOP"] = CardData{ "C4_TOP", CardSuit::Club, 4, CardArea::TopPile, level.topPilePosition, 50 };

        // 只把桌面牌加入压盖图
        level.tableCardIds.push_back("C4_L_BACK");
        level.tableCardIds.push_back("C3_L");
        level.tableCardIds.push_back("D3");
        level.tableCardIds.push_back("C6_R_TOP");
        level.tableCardIds.push_back("D5_R_MID");
        level.tableCardIds.push_back("S2");

        level.coverEdges.push_back(CardCoverEdge{ "D3", "C3_L" });
        level.coverEdges.push_back(CardCoverEdge{ "C3_L", "C4_L_BACK" });
        level.coverEdges.push_back(CardCoverEdge{ "S2", "D5_R_MID" });
        level.coverEdges.push_back(CardCoverEdge{ "D5_R_MID", "C6_R_TOP" });

        return level;
    }
};
