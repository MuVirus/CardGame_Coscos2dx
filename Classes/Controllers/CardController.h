#ifndef _CARD_CONTROLLER_H_
#define _CARD_CONTROLLER_H_

#include <functional>
#include "cocos2d.h"
#include "Models/CardZone.h"
#include "Views/CardView.h"
USING_NS_CC;

class GameController;

class CardController {
public:
	friend class GameController;
public:
	/**
	 * @brief 初始化
	 * @param scene 
	 */
	void init(Scene* scene) { _scene = scene; }
	/**
	 * @brief 处理卡牌点击
	 * @param cardView 
	 * @param fromzone 是哪个区域的，用于区域策略
	 */
	void onCardClicked(CardView* cardView, ZoneType fromzone);
	/**
	 * @brief 设置游戏控制器
	 * @param gameCtrl 
	 */
	void setGameController(GameController* gameCtrl) { _gameCtrl = gameCtrl; }
	/**
	 * @brief 将卡牌视图移动到指定位置
	 * @param card 
	 * @param targetPos 
	 * @param duration 
	 */
	void moveCardTo(CardView* card, const Vec2& targetPos, float duration = 0.3f);
private:
	Scene* _scene;
	GameController* _gameCtrl;
};

#endif