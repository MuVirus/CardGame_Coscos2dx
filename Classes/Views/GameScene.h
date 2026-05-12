#ifndef _GAME_SCENE_H_
#define _GAME_SCENE_H_

#include "cocos2d.h"
#include "ZoneView.h"
#include "Models/GameModel.h"
#include "Controllers/GameController.h"
#include "Controllers/CardController.h"

class GameScene : public cocos2d::Scene {
public:
	static cocos2d::Scene* createScene();

	virtual bool init();

	CREATE_FUNC(GameScene);
private:
	void generateUndoLabel();
	void generateCardView(GameModel& model);
private:
	GameModel model;
	// 回退Label
	Label* undoLabel;
	// 卡牌视图 --- 不同区域的卡牌视图数组
	std::vector<CardView*> tableCards;
	std::vector<CardView*> handCards;
	std::vector<CardView*> topCards;
	// Controller
	CardController* _cardController;
	GameController* _gameController;
};

#endif