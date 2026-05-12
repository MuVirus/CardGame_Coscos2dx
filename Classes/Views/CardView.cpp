#include "CardView.h"
#include "Config/ImgLocationConfig.h"

CardView* CardView::create(CardSuit suit, CardPoint point, CardZone* zone, CardModel* model) {
	auto pRet = new(std::nothrow) CardView();
	if (pRet && zone && pRet->init(suit, point, zone, model)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

bool CardView::init(CardSuit suit, CardPoint point, CardZone* zone, CardModel* model) {
	_zone = zone;
	_model = model;
	// === 1、创建卡牌元素Sprite
	// 卡片背景
	_cardGeneral = Sprite::create(ImgLocationConfig::getCardGeneral());
	if (_cardGeneral) {
		_cardGeneral->setAnchorPoint(Vec2(0, 0));	// 锚点设置为中心
		this->addChild(_cardGeneral);
		this->setContentSize(_cardGeneral->getContentSize());
	}
	else {
		CCLOG("卡片背景加载失败!");
		return false;
	}
	// 小点数
	_smallNum = Sprite::create(ImgLocationConfig::getSmallNum(point, suit));
	if (_smallNum) {
		_smallNum->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);	// 锚点设置为左上角
		_smallNum->setPosition(_smallNumPos);
		this->addChild(_smallNum);
	}
	else {
		CCLOG("小点数加载失败!");
		return false;
	}
	// 大点数
	_bigNum = Sprite::create(ImgLocationConfig::getBigNum(point, suit));
	if (_bigNum) {
		_bigNum->setAnchorPoint(Vec2::ANCHOR_MIDDLE);	// 锚点设置为0,0
		_bigNum->setPosition(_bigNumPos);
		this->addChild(_bigNum);
	}
	else {
		CCLOG("大点数加载失败!");
		return false;
	}
	// 花色
	_suit = Sprite::create(ImgLocationConfig::getSuit(suit));
	if (_suit) {
		_suit->setAnchorPoint(Vec2::ANCHOR_TOP_RIGHT);	// 锚点设置为右上角
		_suit->setPosition(_suitPos);
		this->addChild(_suit);
	}
	else {
		CCLOG("花色加载失败!");
		return false;
	}

	// === 2、触摸事件监听器
	// 添加触摸事件监听器
	auto listener = EventListenerTouchOneByOne::create();
	listener->setSwallowTouches(true);
	// 触摸开始
	listener->onTouchBegan = [this](Touch* touch, Event* event) {
		Vec2 touchPos = touch->getLocation();
		
		if (this->getBoundingBox().containsPoint(touchPos)) {
			// 点击效果
			this->runAction(ScaleTo::create(0.1f, 1.1f));
			return true;
		}
		return false;
	};
	// 触摸结束
	listener->onTouchEnded = [this](Touch* touch, Event* event) {
		// 恢复缩放
		this->runAction(ScaleTo::create(0.1f, 1.0f));
		Vec2 touchPos = touch->getLocation();
		if (this->getBoundingBox().containsPoint(touchPos)) {
			// 触发回调
			if (_clickCb) {
				_clickCb(this);
			}
		}
	};
	// 注册监视器
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

	return true;
}