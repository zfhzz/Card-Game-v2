#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "cocos2d.h"
#include "GameController.h"

#include <map>
#include <string>

class CardView;

// View / Scene：负责创建界面、连接点击回调和播放动画。
// 规则判断交给 GameController，数据状态交给 CardGameModel。
class HelloWorld : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();

    virtual bool init();

    CREATE_FUNC(HelloWorld);

private:
    void initBackground();
    void initDemoCards();
    void initUndoButton();

    void onCardClicked(const std::string& cardId);
    void onUndoClicked();

    void runMoveRecord(const CardMoveRecord& record);
    void showMessage(const std::string& message);

private:
    GameController _controller;
    std::map<std::string, CardView*> _cardViews;

    // 只允许同一时间播放一个移动动画，避免连点导致数据和视图不同步。
    bool _isAnimating = false;

    cocos2d::Label* _debugLabel = nullptr;
};

#endif // __HELLOWORLD_SCENE_H__
