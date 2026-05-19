#include "HelloWorldScene.h"
#include "CardView.h"

USING_NS_CC;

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

    // 整体背景色
    auto bg = LayerColor::create(Color4B(36, 120, 86, 255));
    this->addChild(bg, -10);

    // 主牌区：需求尺寸 1080 x 1500，从 y=580 开始
    auto tableArea = LayerColor::create(Color4B(42, 136, 96, 255), 1080, 1500);
    tableArea->setAnchorPoint(Vec2::ZERO);
    tableArea->setPosition(Vec2(0, 580));
    this->addChild(tableArea, -9);

    // 手牌区：需求尺寸 1080 x 580，从底部开始
    auto handArea = LayerColor::create(Color4B(28, 82, 70, 255), 1080, 580);
    handArea->setAnchorPoint(Vec2::ZERO);
    handArea->setPosition(Vec2::ZERO);
    this->addChild(handArea, -8);

    // 分割线，方便测试时确认两个区域的边界
    auto line = DrawNode::create();
    line->drawLine(Vec2(0, 580), Vec2(visibleSize.width, 580), Color4F::WHITE);
    this->addChild(line, -7);

    // 测试标签，只用于当前开发阶段确认区域
    auto tableLabel = Label::createWithTTF(u8"桌面牌区", "fonts/NotoSansSC-Regular.ttf", 36);
    tableLabel->setPosition(Vec2(120, 2020));
    this->addChild(tableLabel, 1);

    auto handLabel = Label::createWithTTF(u8"手牌区", "fonts/NotoSansSC-Regular.ttf", 36);
    handLabel->setPosition(Vec2(100, 540));
    this->addChild(handLabel, 1);

    // 调试文本：点击卡牌后会更新这里，方便确认触摸事件是否真的触发
    _debugLabel = Label::createWithTTF(u8"请点击一张牌", "fonts/NotoSansSC-Regular.ttf", 32);
    _debugLabel->setPosition(Vec2(540, 620));
    this->addChild(_debugLabel, 1000);
}

void HelloWorld::initDemoCards() {
    
    _model.resetDemo();
    _cardViews.clear();

    // 根据 Model 里的数据创建视图。
    // Scene 只负责连接“数据”和“显示”，不直接写规则。
    for (const auto& item : _model.cards()) {
        const CardData& card = item.second;

        auto cardView = CardView::create(card);

        // 把点击事件交给 Scene，再由 Scene 转给 Model 做规则判断。
        cardView->setClickCallback([this](const std::string& cardId) {
            this->onCardClicked(cardId);
            });

        this->addChild(cardView, card.zOrder);
        _cardViews[card.id] = cardView;
    }
}

void HelloWorld::initUndoButton() {
    auto label = Label::createWithTTF(u8"回退", "fonts/NotoSansSC-Regular.ttf", 42);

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
        showMessage("动画播放中，请稍等");
        return;
    }
    const CardData* card = _model.getCard(cardId);
    if (!card) {
        showMessage("找不到卡牌：" + cardId);
        return;
    }
    CardMoveRecord record;
    bool success = false;
       
    if (card->area == CardArea::Hand) {
        // 手牌区牌可以直接翻到顶部牌位置
        success = _model.playHandCard(cardId, record);
    }
    else if (card->area == CardArea::Table) {
        // 桌面牌必须和当前顶部牌点数差 1
        success = _model.playTableCard(cardId, record);
    }
    else {
        showMessage("顶部牌不能直接点击");
        return;
    }

    if (!success) {
        showMessage("无法匹配：" + cardId);
        return;
    }

    showMessage("移动卡牌：" + cardId);
    runMoveRecord(record);
}
   
void HelloWorld::onUndoClicked() {
    if (_isAnimating) {
        showMessage("动画播放中，请稍等");
        return;
    }
    
    CardMoveRecord record;

    if (!_model.undo(record)) {
        showMessage("没有可回退的记录");
        return;
    }

    showMessage("回退卡牌：" + record.cardId);
    runMoveRecord(record);
}

void HelloWorld::runMoveRecord(const CardMoveRecord& record) {
    auto it = _cardViews.find(record.cardId);
    if (it == _cardViews.end()) {
        showMessage("找不到卡牌视图：" + record.cardId);
        return;
    }

    auto cardView = it->second;
    _isAnimating = true;
    // 动画过程中临时放到最上层，避免回退时被其他顶部牌挡住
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

        showMessage("当前顶部牌：" + record.newTopCardId);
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

