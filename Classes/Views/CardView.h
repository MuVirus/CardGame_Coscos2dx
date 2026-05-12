#ifndef _CARD_VIEW_H_
#define _CARD_VIEW_H_
#include "cocos2d.h"
#include "Models/CardModel.h"
#include "Models/CardZone.h"
#include "Views/ZoneView.h"

USING_NS_CC;

/**
 * @brief 卡牌显示
 */
class CardView : public Node {
public:
	static CardView* create(CardSuit suit, CardPoint point, CardZone* zone, CardModel* model);
	bool init(CardSuit suit, CardPoint point, CardZone* zone, CardModel* model);
	// 设置点击回调
	using clickCallback = std::function<void(CardView*)>;
	void setClickCb(const clickCallback& cb) { _clickCb = cb; }

	CardZone* getZone() { return _zone; }
	void setZone(CardZone* zone) { if (zone) { _zone = zone; } }

	CardModel* getModel() const { return _model; }
	void setModel(CardModel* model) { if (model) { _model = model; } }

private:
	CardModel* _model;
	CardZone* _zone;
	Sprite* _cardGeneral;	// 卡牌背景
	Sprite* _suit;			// 花色
	Sprite* _bigNum;			// 大数字
	Sprite* _smallNum;		// 小数字
	clickCallback _clickCb;
	const Vec2 _suitPos = Vec2(165, 255);		// tip: const之后想办法弄掉
	const Vec2 _bigNumPos = Vec2(90, 110);
	const Vec2 _smallNumPos = Vec2(15, 255);
};

#endif