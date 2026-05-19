#include "HelloWorldScene.h"
#include "CardView.h"

USING_NS_CC;

namespace {
const char* kChineseFont = "fonts/NotoSansSC-Regular.ttf";
}

Scene* HelloWorld::createScene() {
    return HelloWorld::create();
}

bool HelloWorld::init() {
    if (!Scene::init()) {
        return false;
    }

    initBackground();
    initDemoCards();
    initUndoButton();

    return true;
}

void HelloWorld::initBackground() {
    auto visibleSize = Director::getInstance()->getVisibleSize();

    // 整体背景色。
    auto bg = LayerColor::create(Color4B(36, 120, 86, 255));
    this->addChild(bg, -10);

    // 主牌区：需求尺寸 1080 x 1500，从 y=580 开始。
    auto tableArea = LayerColor::create(Color4B(42, 136, 96, 255), 1080, 1500);
    tableArea->setAnchorPoint(Vec2::ZERO);
    tableArea->setPosition(Vec2(0, 580));
    this->addChild(tableArea, -9);

    // 手牌区：需求尺寸 1080 x 580，从底部开始。
    auto handArea = LayerColor::create(Color4B(28, 82, 70, 255), 1080, 580);
    handArea->setAnchorPoint(Vec2::ZERO);
    handArea->setPosition(Vec2::ZERO);
    this->addChild(handArea, -8);

    // 分割线，方便测试时确认两个区域的边界。
    auto line = DrawNode::create();
    line->drawLine(Vec2(0, 580), Vec2(visibleSize.width, 580), Color4F::WHITE);
    this->addChild(line, -7);

    auto tableLabel = Label::createWithTTF(u8"桌面牌区", kChineseFont, 36);
    tableLabel->setPosition(Vec2(120, 2020));
    this->addChild(tableLabel, 1);

    auto handLabel = Label::createWithTTF(u8"手牌区", kChineseFont, 36);
    handLabel->setPosition(Vec2(100, 540));
    this->addChild(handLabel, 1);

    // 调试文本：点击卡牌后会更新这里，方便确认触摸事件是否真的触发。
    _debugLabel = Label::createWithTTF(u8"请点击一张牌", kChineseFont, 32);
    _debugLabel->setPosition(Vec2(540, 620));
    this->addChild(_debugLabel, 1000);
}

void HelloWorld::initDemoCards() {
    _controller.resetDemo();
    _cardViews.clear();

    // 根据 Controller 暴露的数据创建视图。
    // Scene 只负责连接“数据”和“显示”，不直接写规则。
    for (const auto& item : _controller.cards()) {
        const CardData& card = item.second;

        auto cardView = CardView::create(card);

        // 把点击事件交给 Scene，再由 Scene 转给 Controller 做流程判断。
        cardView->setClickCallback([this](const std::string& cardId) {
            this->onCardClicked(cardId);
        });

        this->addChild(cardView, card.zOrder);
        _cardViews[card.id] = cardView;
    }
}

void HelloWorld::initUndoButton() {
    auto label = Label::createWithTTF(u8"回退", kChineseFont, 42);

    auto undoItem = MenuItemLabel::create(label, [this](Ref*) {
        this->onUndoClicked();
    });

    undoItem->setPosition(Vec2(900, 180));

    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1000);
}

void HelloWorld::onCardClicked(const std::string& cardId) {
    if (_isAnimating) {
        showMessage(u8"动画播放中，请稍等");
        return;
    }

    // 点击流程交给 Controller。
    // Scene 只负责根据结果展示提示和播放动画。
    GameActionResult result = _controller.onCardClicked(cardId);
    showMessage(result.message);

    if (!result.hasMove) {
        return;
    }

    runMoveRecord(result.moveRecord);
}

void HelloWorld::onUndoClicked() {
    if (_isAnimating) {
        showMessage(u8"动画播放中，请稍等");
        return;
    }

    // 回退流程也交给 Controller。
    GameActionResult result = _controller.onUndoClicked();
    showMessage(result.message);

    if (!result.hasMove) {
        return;
    }

    runMoveRecord(result.moveRecord);
}

void HelloWorld::runMoveRecord(const CardMoveRecord& record) {
    auto it = _cardViews.find(record.cardId);
    if (it == _cardViews.end()) {
        showMessage(std::string(u8"找不到卡牌视图：") + record.cardId);
        return;
    }

    CardView* cardView = it->second;
    _isAnimating = true;

    // 动画过程中临时放到更高层，避免移动时被其他牌挡住。
    int movingZOrder = record.fromZOrder;
    if (record.toZOrder > movingZOrder) {
        movingZOrder = record.toZOrder;
    }
    movingZOrder += 1;

    cardView->setLocalZOrder(movingZOrder);
    cardView->stopAllActions();

    auto moveAction = MoveTo::create(0.25f, record.toPos);

    auto finishAction = CallFunc::create([this, cardView, record]() {
        cardView->setPosition(record.toPos);
        cardView->setLocalZOrder(record.toZOrder);

        _isAnimating = false;

        showMessage(std::string(u8"当前顶部牌：") + record.newTopCardId);
    });

    cardView->runAction(Sequence::create(
        moveAction,
        finishAction,
        nullptr
    ));
}

void HelloWorld::showMessage(const std::string& message) {
    CCLOG("%s", message.c_str());

    if (_debugLabel) {
        _debugLabel->setString(message);
    }
}
