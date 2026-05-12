#include "BgView.h"

bool BgView::init() {
	if (!Node::init()) {
		return false;
	}

	if (!setBg()) {
		return false;
	}

	return true;
}


bool BgView::setBg() {
	auto visibleSize = Director::getInstance()->getVisibleSize();
	float gap = 30;
	auto rawTopHeight = visibleSize.height * 0.69;
	// 最外层
	Color4B containerColor(128, 128, 128, 255);
	auto containerLayer = LayerColor::create(containerColor, visibleSize.width, visibleSize.height);
	containerLayer->setPosition(Vec2(0, 0));
	addChild(containerLayer);
	// 上层
	Color4B topColor(170, 121, 66, 255);
	auto topLayer = LayerColor::create(topColor, visibleSize.width - 2 * gap, rawTopHeight - gap);
	topLayer->setPosition(Vec2(gap, visibleSize.height - rawTopHeight));
	addChild(topLayer);
	// 下层
	Color4B bottomColor(148, 33, 146, 255);
	auto bottomLayer = LayerColor::create(bottomColor, visibleSize.width - 2 * gap, visibleSize.height - rawTopHeight - gap);
	bottomLayer->setPosition(Vec2(gap, gap));
	addChild(bottomLayer);

	if (containerLayer || topLayer || bottomLayer) {
		return true;
	}
	return false;
}