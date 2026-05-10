#ifndef _CARD_VIEW_H_
#define _CARD_VIEW_H_
#include "cocos2d.h"
#include "Models/CardModel.h"

USING_NS_CC;

/**
 * @brief 卡牌显示
 */
class CardView : public Node {
public:
	static CardView* create(CardSuit suit, CardPoint point);
	bool init(CardSuit suit, CardPoint point);
private:
	Sprite* _cardGeneral;	// 卡牌背景
	Sprite* _suit;			// 花色
	Sprite* _bigNum;			// 大数字
	Sprite* _smallNum;		// 小数字
	const Vec2 _suitPos = Vec2(70, 120);		// tip: const之后想办法弄掉
	const Vec2 _bigNumPos = Vec2(0, -30);
	const Vec2 _smallNumPos = Vec2(-70, 120);
};

#endif