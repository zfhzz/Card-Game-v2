#include "CardGameModel.h"
#include <cstdlib>

USING_NS_CC;

void CardGameModel::resetDemo() {
    _cards.clear();
    _undoStack.clear();

    _topPilePosition = Vec2(650, 330);
    _topCardId = "C4_TOP";
    _nextTopZOrder = 100;


    _cards["C4_L_BACK"] = CardData{
        "C4_L_BACK",
        CardSuit::Club,
        4,
        CardArea::Table,
        Vec2(250, 1570),
        10
    };

    _cards["C3_L"] = CardData{
        "C3_L",
        CardSuit::Club,
        3,
        CardArea::Table,
        Vec2(300, 1410),
        20
    };

    _cards["D3"] = CardData{
        "D3",
        CardSuit::Diamond,
        3,
        CardArea::Table,
        Vec2(350, 1250),
        30
    };

    _cards["C6_R_TOP"] = CardData{
        "C6_R_TOP",
        CardSuit::Club,
        6,
        CardArea::Table,
        Vec2(780, 1570),
        10
    };

    _cards["D5_R_MID"] = CardData{
        "D5_R_MID",
        CardSuit::Diamond,
        5,
        CardArea::Table,
        Vec2(730, 1410),
        20
    };

    _cards["S2"] = CardData{
        "S2",
        CardSuit::Spade,
        2,
        CardArea::Table,
        Vec2(680, 1250),
        30
    };
    _cards["C3_HAND"] = CardData{
        "C3_HAND",
        CardSuit::Club,
        3,
        CardArea::Hand,
        Vec2(250, 330),
        10
    };

    _cards["HA"] = CardData{
        "HA",
        CardSuit::Heart,
        1,
        CardArea::Hand,
        Vec2(340, 330),
        20
    };

    _cards["C4_TOP"] = CardData{
        "C4_TOP",
        CardSuit::Club,
        4,
        CardArea::TopPile,
        _topPilePosition,
        50
    };

    initTableVisibilityGraph();
}

void CardGameModel::initTableVisibilityGraph() {
    _tableCardIndexById.clear();
    _tableCardIds.clear();

    _tableCardIds.push_back("C4_L_BACK");
    _tableCardIds.push_back("C3_L");
    _tableCardIds.push_back("D3");

    _tableCardIds.push_back("C6_R_TOP");
    _tableCardIds.push_back("D5_R_MID");
    _tableCardIds.push_back("S2");

    for (int i = 0; i < (int)_tableCardIds.size(); ++i) {
        _tableCardIndexById[_tableCardIds[i]] = i;
    }

    _tableGraph.reset((int)_tableCardIds.size());

    _tableGraph.add(getTableCardIndex("D3"), getTableCardIndex("C3_L"));
    _tableGraph.add(getTableCardIndex("C3_L"), getTableCardIndex("C4_L_BACK"));

    _tableGraph.add(getTableCardIndex("S2"), getTableCardIndex("D5_R_MID"));
    _tableGraph.add(getTableCardIndex("D5_R_MID"), getTableCardIndex("C6_R_TOP"));
}

int CardGameModel::getTableCardIndex(const std::string& cardId) const {
    auto it = _tableCardIndexById.find(cardId);
    if (it == _tableCardIndexById.end()) {
        return -1;
    }

    return it->second;
}

bool CardGameModel::isTableCardVisible(const std::string& cardId) const {
    int index = getTableCardIndex(cardId);
    return index >= 0 && _tableGraph.isVisible(index);
}


const CardData* CardGameModel::getCard(const std::string& cardId) const {
    auto it = _cards.find(cardId);
    //判断是否为空
    if (it == _cards.end()) {
        return nullptr;
    }

    return &it->second;
}

bool CardGameModel::playTableCard(const std::string& cardId, CardMoveRecord& outRecord) {
    auto cardIt = _cards.find(cardId);
    auto topIt = _cards.find(_topCardId);

    if (cardIt == _cards.end() || topIt == _cards.end()) {
        return false;
    }

    // 只有桌面牌才走匹配规则。
    if (cardIt->second.area != CardArea::Table) {
        return false;
    }

    // 桌面牌必须先是“可见牌”，也就是没有其他牌压着它
    if (!isTableCardVisible(cardId)) {
        return false;
    }

    // 桌面牌只要和顶部牌点数差 1 即可匹配，不限制花色。
    if (!isRankMatched(cardIt->second, topIt->second)) {
        return false;
    }

    return moveToTopPile(cardId, outRecord);
}

bool CardGameModel::playHandCard(const std::string& cardId, CardMoveRecord& outRecord) {
    auto cardIt = _cards.find(cardId);
    if (cardIt == _cards.end()) {
        return false;
    }

    if (cardIt->second.area != CardArea::Hand) {
        return false;
    }
    return moveToTopPile(cardId, outRecord);
}

bool CardGameModel::isRankMatched(const CardData& card, const CardData& topCard) const {
   //只有绝对值差值为1才可以完全匹配
    return std::abs(card.rank - topCard.rank) == 1;
}

bool CardGameModel::moveToTopPile(const std::string& cardId, CardMoveRecord& outRecord) {
    auto cardIt = _cards.find(cardId);
    if (cardIt == _cards.end()) {
        return false;
    }

    CardData& card = cardIt->second;

    // 如果移动的是桌面牌，必须先从压盖图中移除
    // 这样它盖住的后续牌入度才会减少，后面的牌才可能变成可见牌
    if (card.area == CardArea::Table) {
        int tableIndex = getTableCardIndex(card.id);

        if (!_tableGraph.removeCard(tableIndex)) {
            return false;
        }
    }

    // 记录移动前后的完整状态，回退时会用这份记录反向移动
    outRecord.cardId = card.id;
    outRecord.fromArea = card.area;
    outRecord.toArea = CardArea::TopPile;
    outRecord.fromPos = card.position;
    outRecord.toPos = _topPilePosition;
    outRecord.fromZOrder = card.zOrder;
    outRecord.toZOrder = ++_nextTopZOrder;
    outRecord.oldTopCardId = _topCardId;
    outRecord.newTopCardId = card.id;

    // 更新逻辑数据
    card.area = CardArea::TopPile;
    card.position = _topPilePosition;
    card.zOrder = outRecord.toZOrder;
    _topCardId = card.id;

    _undoStack.push_back(outRecord);
    return true;
}

bool CardGameModel::undo(CardMoveRecord& outRecord) {
    if (_undoStack.empty()) {
        return false;
    }

    CardMoveRecord lastRecord = _undoStack.back();
    _undoStack.pop_back();

    auto cardIt = _cards.find(lastRecord.cardId);
    if (cardIt == _cards.end()) {
        return false;
    }
    CardData& card = cardIt->second;

    // 把正向记录反过来，生成一条给视图层播放的反向移动记录
    outRecord.cardId = lastRecord.cardId;

    outRecord.fromArea = CardArea::TopPile;
    outRecord.toArea = lastRecord.fromArea;

    outRecord.fromPos = lastRecord.toPos;
    outRecord.toPos = lastRecord.fromPos;

    outRecord.fromZOrder = card.zOrder;
    outRecord.toZOrder = lastRecord.fromZOrder;

    outRecord.oldTopCardId = lastRecord.newTopCardId;
    outRecord.newTopCardId = lastRecord.oldTopCardId;

    card.area = lastRecord.fromArea;
    card.position = lastRecord.fromPos;
    card.zOrder = lastRecord.fromZOrder;

    _topCardId = lastRecord.oldTopCardId;
    
    // 如果回退的是桌面牌，需要恢复到压盖图中
    if (lastRecord.fromArea == CardArea::Table) {
        _tableGraph.restoreCard(getTableCardIndex(lastRecord.cardId));
    }

    return true;
}