#pragma once

#include "cocos2d.h"
#include <string>

// 卡牌花色。
enum class CardSuit {
    Spade,
    Heart,
    Diamond,
    Club
};

// 卡牌当前所在区域。
enum class CardArea {
    Table,      // 桌面牌区
    Hand,       // 手牌区 / 备用牌区
    TopPile     // 手牌区顶部牌
};

// 单张卡牌的数据模型。
// 注意：这里不放 Sprite、Node 等视图对象，保持数据层干净。
struct CardData {
    std::string id;          // 唯一 ID，例如 "D3"、"HA"
    CardSuit suit;           // 花色
    int rank;                // 点数：A=1，2-10，J=11，Q=12，K=13
    CardArea area;           // 当前所在区域
    cocos2d::Vec2 position;  // 当前逻辑位置
    int zOrder;              // 当前显示层级
};

// 一次移动操作记录。
// 正向移动和回退移动都用它来告诉视图层怎么播放 MoveTo。
struct CardMoveRecord {
    std::string cardId;          // 本次被移动的牌

    CardArea fromArea;           // 移动前所在区域
    CardArea toArea;             // 移动后所在区域

    cocos2d::Vec2 fromPos;       // 移动前位置
    cocos2d::Vec2 toPos;         // 移动后位置

    int fromZOrder;              // 移动前层级
    int toZOrder;                // 移动后层级

    std::string oldTopCardId;    // 移动前顶部牌
    std::string newTopCardId;    // 移动后顶部牌
};
