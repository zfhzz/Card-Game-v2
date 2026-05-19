#pragma once
#include "CardTypes.h"
#include "TableVisibilityGraph.h"
#include <map>
#include <string>
#include <vector>

class CardGameModel {
public:
    // 初始化当前需求用到的测试牌
    void resetDemo();

    // 点击桌面牌
    // 桌面牌必须和顶部牌点数差 1 才能移动
    bool playTableCard(const std::string& cardId, CardMoveRecord& outRecord);

    // 点击手牌区牌。
    // 当前需求中，手牌区牌可以直接替换顶部牌
    bool playHandCard(const std::string& cardId, CardMoveRecord& outRecord);
    
    // 回退最后一次成功移动
    bool undo(CardMoveRecord& outRecord);

    // 查询单张牌的数据
    const CardData* getCard(const std::string& cardId) const;
     
    // 给 Scene 初始化视图时遍历所有牌
    const std::map<std::string, CardData>& cards() const {
        return _cards;
    }
    
    // 当前顶部牌 ID
    const std::string& topCardId() const {
        return _topCardId;
    }
       

private:
    // 判断桌面牌是否能和顶部牌匹配。
    // 当前规则：只看点数差 1，不看花色。
    bool isRankMatched(const CardData& card, const CardData& topCard) const;

    // 把指定牌移动到顶部牌位置，并生成动画记录。
    bool moveToTopPile(const std::string& cardId, CardMoveRecord& outRecord);
    
    //建图
    void initTableVisibilityGraph();
    //获取桌面牌的ID
    int getTableCardIndex(const std::string& cardId) const;
    //当前ID的牌是否可见
    bool isTableCardVisible(const std::string& cardId) const;

private:
    std::map<std::string, CardData> _cards;
    // 历史回滚记录
    std::vector<CardMoveRecord> _undoStack;

    std::string _topCardId;
    cocos2d::Vec2 _topPilePosition;
    int _nextTopZOrder = 100;
    

    // 桌面牌压盖关系图
    TableVisibilityGraph _tableGraph;
    std::map<std::string, int> _tableCardIndexById;
    std::vector<std::string> _tableCardIds;
};
