#include "CardGameModel.h"
#include <cstdlib>

USING_NS_CC;

void CardGameModel::resetDemo() {
    resetWithLevel(LevelData::createDemoLevel());
}

void CardGameModel::resetWithLevel(const LevelData& level) {
    _cards = level.cards;
    _undoStack.clear();

    _topPilePosition = level.topPilePosition;
    _topCardId = level.initialTopCardId;
    _nextTopZOrder = level.nextTopZOrder;

    initTableVisibilityGraph(level);
}

void CardGameModel::initTableVisibilityGraph(const LevelData& level) {
    _tableCardIndexById.clear();
    _tableCardIds = level.tableCardIds;

    for (int i = 0; i < (int)_tableCardIds.size(); ++i) {
        _tableCardIndexById[_tableCardIds[i]] = i;
    }

    _tableGraph.reset((int)_tableCardIds.size());

    // 根据关卡配置建立压盖关系。
    for (const auto& edge : level.coverEdges) {
        _tableGraph.add(
            getTableCardIndex(edge.upperCardId),
            getTableCardIndex(edge.lowerCardId)
        );
    }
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

    if (cardIt->second.area != CardArea::Table) {
        return false;
    }

    // 桌面牌必须先是“可见牌”，也就是没有其他牌压着它。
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
    return std::abs(card.rank - topCard.rank) == 1;
}

bool CardGameModel::moveToTopPile(const std::string& cardId, CardMoveRecord& outRecord) {
    auto cardIt = _cards.find(cardId);
    if (cardIt == _cards.end()) {
        return false;
    }

    CardData& card = cardIt->second;

    // 如果移动的是桌面牌，必须先从压盖图中移除。
    // 这样它盖住的后续牌入度才会减少，后面的牌才可能变成可见牌。
    if (card.area == CardArea::Table) {
        int tableIndex = getTableCardIndex(card.id);

        if (!_tableGraph.removeCard(tableIndex)) {
            return false;
        }
    }

    // 记录移动前后的完整状态，回退时会用这份记录反向移动。
    outRecord.cardId = card.id;
    outRecord.fromArea = card.area;
    outRecord.toArea = CardArea::TopPile;
    outRecord.fromPos = card.position;
    outRecord.toPos = _topPilePosition;
    outRecord.fromZOrder = card.zOrder;
    outRecord.toZOrder = ++_nextTopZOrder;
    outRecord.oldTopCardId = _topCardId;
    outRecord.newTopCardId = card.id;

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

    auto cardIt = _cards.find(lastRecord.cardId);
    if (cardIt == _cards.end()) {
        return false;
    }

    _undoStack.pop_back();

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

    // 如果回退的是桌面牌，需要恢复到压盖图中。
    if (lastRecord.fromArea == CardArea::Table) {
        _tableGraph.restoreCard(getTableCardIndex(lastRecord.cardId));
    }

    return true;
}
