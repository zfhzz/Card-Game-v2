#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "cocos2d.h"
#include "CardGameModel.h"

#include <map>
#include <string>

class CardView;

// 当前先沿用模板里的 HelloWorld 类名。
// 后面如果项目变大，可以改名为 GameScene。
class HelloWorld : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    virtual bool init();

    CREATE_FUNC(HelloWorld);

private:
    // 初始化桌面区、手牌区背景。
    void initBackground();

    // 初始化当前需求里用来测试的几张牌。
    void initDemoCards();

    // 初始化回退按钮；下一步会接入真实回退逻辑。
    void initUndoButton();

    // 卡牌点击入口。
    void onCardClicked(const std::string& cardId);

    // 回退按钮点击入口。
    void onUndoClicked();

    // 根据逻辑层给出的移动记录播放 MoveTo 动画。
    void runMoveRecord(const CardMoveRecord& record);

    // 显示调试文字。
    void showMessage(const std::string& message);



private:
    CardGameModel _model;
    std::map<std::string, CardView*> _cardViews;

    // 只允许同一时间播放一个移动动画，避免连点导致数据和视图不同步。
    bool _isAnimating = false;

    cocos2d::Label* _debugLabel = nullptr;
};

#endif // __HELLOWORLD_SCENE_H__