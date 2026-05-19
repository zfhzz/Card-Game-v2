#include "CardGameModel.h"
#include <cstdlib>

USING_NS_CC;

void CardGameModel::resetDemo() {
	_cards.clear();
	_undoStack.clear();

    // 手牌区顶部牌的固定位置。
    // 后续所有成功打出的牌都会移动到这里。
    _topPilePosition = Vec2(540, 380);
    _topCardId = "C4";
    _nextTopZOrder = 100;

    // 桌面牌：方块 3。
    _cards["D3"] = CardData{ "D3", CardSuit::Diamond, 3, CardArea::Table, Vec2(360, 1320), 10 };

    // 桌面牌：黑桃 2。
    _cards["S2"] = CardData{ "S2", CardSuit::Spade, 2, CardArea::Table, Vec2(720, 1320), 10 };

    // 顶部牌：梅花 4。
    _cards["C4"] = CardData{ "C4", CardSuit::Club, 4, CardArea::TopPile, _topPilePosition, 20 };

    // 手牌区：红桃 A。点击后直接替换顶部牌。
    _cards["HA"] = CardData{ "HA", CardSuit::Heart, 1, CardArea::Hand, Vec2(260, 180), 10 };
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
    //顶部没牌了已经
    if (cardIt == _cards.end()) {
        return false;
    }

    CardData& card = cardIt->second;
    // 先记录移动前后的完整状态。
    // 下一步做回退时，会直接反向使用这些信息。
    outRecord.cardId = card.id;
    outRecord.fromArea = card.area;
    outRecord.toArea = CardArea::TopPile;
    outRecord.fromPos = card.position;
    outRecord.toPos = _topPilePosition;
    outRecord.fromZOrder = card.zOrder;
    outRecord.toZOrder = ++_nextTopZOrder;
    outRecord.oldTopCardId = _topCardId;
    outRecord.newTopCardId = card.id;

    //更新逻辑数据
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

    // 把正向记录反过来，生成一条给视图层播放的反向移动记录。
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
    
    return true;
}