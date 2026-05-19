#include "GameController.h"

void GameController::resetDemo() {
    _model.resetDemo();
}

const std::map<std::string, CardData>& GameController::cards() const {
    return _model.cards();
}

const std::string& GameController::topCardId() const {
    return _model.topCardId();
}

GameActionResult GameController::onCardClicked(const std::string& cardId) {
    GameActionResult result;

    const CardData* card = _model.getCard(cardId);
    if (!card) {
        result.message = std::string(u8"找不到卡牌：") + cardId;
        return result;
    }

    bool success = false;

    if (card->area == CardArea::Hand) {
        // 手牌区牌可以直接替换顶部牌。
        success = _model.playHandCard(cardId, result.moveRecord);
    } else if (card->area == CardArea::Table) {
        // 桌面牌需要同时满足“可见”和“点数差 1”。
        success = _model.playTableCard(cardId, result.moveRecord);
    } else {
        result.message = u8"顶部牌不能直接点击";
        return result;
    }

    if (!success) {
        result.message = std::string(u8"无法移动：") + cardId;
        return result;
    }

    result.hasMove = true;
    result.message = std::string(u8"移动卡牌：") + cardId;
    return result;
}

GameActionResult GameController::onUndoClicked() {
    GameActionResult result;

    if (!_model.undo(result.moveRecord)) {
        result.message = u8"没有可回退的记录";
        return result;
    }

    result.hasMove = true;
    result.message = std::string(u8"回退卡牌：") + result.moveRecord.cardId;
    return result;
}
