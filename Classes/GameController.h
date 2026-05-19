#pragma once

#include "CardGameModel.h"

#include <map>
#include <string>

// Controller 返回给 Scene 的结果。
// Scene 不需要知道规则细节，只要看是否有动画记录，以及展示哪句提示。
struct GameActionResult {
    bool hasMove = false;
    CardMoveRecord moveRecord;
    std::string message;
};

// 游戏控制器。
// 它负责把“点击事件”转成“对 Model 的规则调用”，再把结果交回 Scene 播动画。
class GameController {
public:
    void resetDemo();

    const std::map<std::string, CardData>& cards() const;

    GameActionResult onCardClicked(const std::string& cardId);
    GameActionResult onUndoClicked();

    const std::string& topCardId() const;

private:
    CardGameModel _model;
};
