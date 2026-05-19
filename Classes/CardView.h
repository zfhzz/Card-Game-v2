#pragma once

#include "cocos2d.h"
#include "CardTypes.h"

#include <functional>
#include <string>

// CardView 只负责“如何显示一张牌”和“这张牌被点中了”
// 它不判断规则，不处理回退，也不修改游戏数据
class CardView : public cocos2d::Node {
public:
    // cocos2dx 风格的 create，用 CardData 创建一张牌视图
    static CardView* create(const CardData& data);

    // 初始化卡牌背景、数字、花色、点击监听
    bool init(const CardData& data);

    // 设置点击回调
    // Scene 可以通过这个回调拿到 cardId，再交给逻辑层处理
    void setClickCallback(const std::function<void(const std::string&)>& callback) {
        _clickCallback = callback;
    }

    // 返回卡牌 ID，后续点击时会用它去逻辑层查数据
    const std::string& getCardId() const {
        return _data.id;
    }

    const CardData& getData() const {
        return _data;
    }

private:
    // 初始化触摸监听
    // 点击检测放在 CardView 内部，是因为只有视图最清楚自己的尺寸
    void initTouchListener();

    // 判断触摸点是否落在当前卡牌矩形区域内
    bool containsTouch(cocos2d::Touch* touch) const;

    // 根据花色选择花色图片资源
    std::string getSuitImage(CardSuit suit) const;

    // 根据花色和点数选择左上角小数字资源
    std::string getSmallNumberImage(const CardData& data) const;

    // 根据花色和点数选择中间大数字资源
    std::string getBigNumberImage(const CardData& data) const;

    // 红桃、方块使用红色数字；黑桃、梅花使用黑色数字
    bool isRedSuit(CardSuit suit) const;

private:
    // 保存创建视图时传入的数据
    CardData _data;

    // 点击回调只向外暴露 cardId，避免视图层直接依赖游戏规则
    std::function<void(const std::string&)> _clickCallback;
};