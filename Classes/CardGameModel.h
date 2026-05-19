#pragma once

#include "CardTypes.h"
#include "LevelData.h"
#include "TableVisibilityGraph.h"

#include <map>
#include <string>
#include <vector>

// Model：只负责游戏数据和规则，不创建节点，不播放动画。
class CardGameModel {
public:
    // 初始化当前 Demo 关卡。
    void resetDemo();

    // 根据关卡配置初始化数据。
    void resetWithLevel(const LevelData& level);

    // 点击桌面牌：必须可见，并且和顶部牌点数差 1。
    bool playTableCard(const std::string& cardId, CardMoveRecord& outRecord);

    // 点击手牌区牌：直接替换顶部牌。
    bool playHandCard(const std::string& cardId, CardMoveRecord& outRecord);

    // 回退最后一次成功移动。
    bool undo(CardMoveRecord& outRecord);

    // 查询单张牌的数据。
    const CardData* getCard(const std::string& cardId) const;

    // 给 Scene 初始化视图时遍历所有牌。
    const std::map<std::string, CardData>& cards() const {
        return _cards;
    }

    // 当前顶部牌 ID。
    const std::string& topCardId() const {
        return _topCardId;
    }

private:
    // 判断桌面牌是否能和顶部牌匹配。
    bool isRankMatched(const CardData& card, const CardData& topCard) const;

    // 把指定牌移动到顶部牌位置，并生成动画记录。
    bool moveToTopPile(const std::string& cardId, CardMoveRecord& outRecord);

    // 根据关卡配置建立桌面压盖图。
    void initTableVisibilityGraph(const LevelData& level);

    int getTableCardIndex(const std::string& cardId) const;
    bool isTableCardVisible(const std::string& cardId) const;

private:
    std::map<std::string, CardData> _cards;
    std::vector<CardMoveRecord> _undoStack;

    std::string _topCardId;
    cocos2d::Vec2 _topPilePosition;
    int _nextTopZOrder = 100;

    TableVisibilityGraph _tableGraph;
    std::map<std::string, int> _tableCardIndexById;
    std::vector<std::string> _tableCardIds;
};
