#include "CardView.h"
#include <new>

USING_NS_CC;

CardView* CardView::create(const CardData& data){
	//声请内存给CardView
	auto view =new (std::nothrow) CardView();		
	
	if (view && view->init(data)) {
	    view->autorelease();
	    return view;
	}
	
	CC_SAFE_DELETE(view);
	return nullptr;
}

bool CardView::init(const CardData& data) {
	if (!Node::init()) {
	    return false;
	}
	_data = data;
	
    // 卡牌底图。所有牌共用同一张白色牌底。
    auto bg = Sprite::create("res/card_general.png");
    if (!bg) {
        return false;
    }
    
    // Node 的尺寸和锚点要与牌底一致
	this->setContentSize(bg->getContentSize());
	this->setAnchorPoint(Vec2(0.5f, 0.5f));
	this->setPosition(data.position);
	this->setLocalZOrder(data.zOrder);
	
	// 背景 Sprite 放在 CardView 内部中心。
	bg->setPosition(Vec2(this->getContentSize().width / 2,
	                this->getContentSize().height / 2));
	this->addChild(bg);
	
    // 左上角小数字
    auto smallNumber = Sprite::create(getSmallNumberImage(data));
    if (smallNumber) {
        smallNumber->setAnchorPoint(Vec2(0.5f, 0.5f));
        smallNumber->setPosition(Vec2(34, 235));
        this->addChild(smallNumber);
    }
    
    // 左上角小花色
	auto smallSuit = Sprite::create(getSuitImage(data.suit));
	if (smallSuit) {
	    smallSuit->setAnchorPoint(Vec2(0.5f, 0.5f));
	    smallSuit->setScale(0.55f);
	    smallSuit->setPosition(Vec2(34, 195));
	    this->addChild(smallSuit);
	}
    
    // 中间大数字
	auto bigNumber = Sprite::create(getBigNumberImage(data));
	if (bigNumber) {
	    bigNumber->setAnchorPoint(Vec2(0.5f, 0.5f));
	    bigNumber->setPosition(Vec2(91, 145));
	    this->addChild(bigNumber);
	}
	
	// 中下方大花色
	auto bigSuit = Sprite::create(getSuitImage(data.suit));
	if (bigSuit) {
	    bigSuit->setAnchorPoint(Vec2(0.5f, 0.5f));
	    bigSuit->setPosition(Vec2(91, 70));
	    this->addChild(bigSuit);
	}
    // 牌面元素创建完成后再注册触摸，确保 contentSize 已经正确设置
    initTouchListener();

	return true;
}


bool CardView::isRedSuit(CardSuit suit) const {
    return suit == CardSuit::Heart || suit == CardSuit::Diamond;
}

std::string CardView::getSuitImage(CardSuit suit) const {
    switch (suit) {
    case CardSuit::Spade:
        return "res/suits/spade.png";
    case CardSuit::Heart:
        return "res/suits/heart.png";
    case CardSuit::Diamond:
        return "res/suits/diamond.png";
    case CardSuit::Club:
        return "res/suits/club.png";
    }

    return "res/suits/spade.png";
}

std::string CardView::getSmallNumberImage(const CardData& data) const {
    std::string color = isRedSuit(data.suit) ? "red" : "black";
    std::string rank;

    if (data.rank == 1) rank = "A";
    else if (data.rank == 11) rank = "J";
    else if (data.rank == 12) rank = "Q";
    else if (data.rank == 13) rank = "K";
    else rank = std::to_string(data.rank);

    return "res/number/small_" + color + "_" + rank + ".png";
}

std::string CardView::getBigNumberImage(const CardData& data) const {
    std::string color = isRedSuit(data.suit) ? "red" : "black";
    std::string rank;

    if (data.rank == 1) rank = "A";
    else if (data.rank == 11) rank = "J";
    else if (data.rank == 12) rank = "Q";
    else if (data.rank == 13) rank = "K";
    else rank = std::to_string(data.rank);

    return "res/number/big_" + color + "_" + rank + ".png";
}

void CardView::initTouchListener() {
    auto listener = EventListenerTouchOneByOne::create();

    // 吞掉本次触摸，避免点到重叠牌时多张牌同时响应
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event*) {
        return containsTouch(touch);
    };

    listener->onTouchEnded = [this](Touch* touch, Event*) {
        // 手指抬起时仍在牌内，才认为是一次有效点击
        // 这样可以避免按下后拖出去也触发点击
        if (!containsTouch(touch)) {
            return;
        }

        if (_clickCallback) {
            _clickCallback(_data.id);
        }
    };

    // 使用 scene graph priority，卡牌被移除时监听也会自动移除。
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

bool CardView::containsTouch(Touch* touch) const {
    // 把世界坐标转换到 CardView 自己的局部坐标。
    Vec2 localPos = this->convertToNodeSpace(touch->getLocation());

    // CardView 的 contentSize 和牌底图一致，所以用这个矩形做点击范围。
    Rect cardRect(0, 0, this->getContentSize().width, this->getContentSize().height);

    return cardRect.containsPoint(localPos);
}